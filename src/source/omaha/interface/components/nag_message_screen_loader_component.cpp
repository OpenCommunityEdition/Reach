/* ---------- headers */

#include "omaha\interface\components\nag_message_screen_loader_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_nag_message.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\networking\logic\network_user_messaging.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\nag_message_screen_loader_component.cpp"

/* ---------- prototypes */

extern e_controller_index user_interface_controller_get_new_user_controller_index(void);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_nag_message_screen_loader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_object_component>::get()),
    0x00100161,
    9,
    &cui_component_create<c_nag_message_screen_loader_component>,
    &cui_component_clone<c_nag_message_screen_loader_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_nag_message_screen_loader_component>::g_instance(NULL, 0);

static bool g_global_nag_message_shown_this_session;

/* ---------- private helpers */

static void initialize_nag_message_parameters_from_blf_data(
    s_nag_message const * in_message_data,
    s_cui_nag_message_parameters * out_screen_parameters,
    bool is_global)
{
    assert_tag_debug_untracked_jul_11_2011(492, in_message_data);
    assert_tag_debug_untracked_jul_11_2011(493, out_screen_parameters);

    cui_nag_message_parameters_set_defaults(out_screen_parameters);

    unsigned long header_character_count = (in_message_data->header_byte_count / 2 + 1) < NUMBEROF(out_screen_parameters->header)
        ? (in_message_data->header_byte_count / 2 + 1)
        : NUMBEROF(out_screen_parameters->header);
    ustrnzcpy(out_screen_parameters->header, in_message_data->header, header_character_count);

    unsigned long subheader_characters = (in_message_data->subheader_byte_count / 2 + 1) < NUMBEROF(out_screen_parameters->subheader)
        ? (in_message_data->subheader_byte_count / 2 + 1)
        : NUMBEROF(out_screen_parameters->subheader);
    ustrnzcpy(out_screen_parameters->subheader, in_message_data->subheader, subheader_characters);

    unsigned long option_a_character_count = (in_message_data->option_a_byte_count / 2 + 1) < NUMBEROF(out_screen_parameters->option_a)
        ? (in_message_data->option_a_byte_count / 2 + 1)
        : NUMBEROF(out_screen_parameters->option_a);
    ustrnzcpy(out_screen_parameters->option_a, in_message_data->option_a, option_a_character_count);

    unsigned long option_b_character_count = (in_message_data->option_b_byte_count / 2 + 1) < NUMBEROF(out_screen_parameters->option_b)
        ? (in_message_data->option_b_byte_count / 2 + 1)
        : NUMBEROF(out_screen_parameters->option_b);
    ustrnzcpy(out_screen_parameters->option_b, in_message_data->option_b, option_b_character_count);

    unsigned long message_characters = (in_message_data->message_byte_count / 2 + 1) < NUMBEROF(out_screen_parameters->message)
        ? (in_message_data->message_byte_count / 2 + 1)
        : NUMBEROF(out_screen_parameters->message);
    ustrnzcpy(out_screen_parameters->message, in_message_data->message, message_characters);

    out_screen_parameters->unknown_980 = in_message_data->message_id;
    out_screen_parameters->unknown_984 = in_message_data->message_type;
    out_screen_parameters->unknown_988 = in_message_data->offer_id;
    out_screen_parameters->unknown_990 = is_global;
}

static void update_downloader(
    c_http_blf_simple_downloader<s_nag_message> * downloader,
    s_nag_message const ** out_message,
    bool * out_done,
    bool * out_succeeded,
    bool * out_not_found)
{
    switch (downloader->get_download_status())
    {
    case _http_download_status_none:
    case _http_download_status_pending:
        downloader->update();
        *out_done = false;
        break;

    case _http_download_status_failed_file_not_found:
        *out_not_found = true;
        *out_done = true;
        *out_succeeded = false;
        break;

    case _http_download_status_succeeded:
        if (downloader->get_data(out_message, NULL) == _http_download_status_succeeded && *out_message != NULL)
        {
            *out_done = true;
            *out_succeeded = true;
        }
        else
        {
            *out_done = true;
            *out_succeeded = false;
        }
        break;
    }
}

/* ---------- public code */

c_nag_message_screen_loader_component::c_nag_message_screen_loader_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_nag_message_screen_loader_component>::get(),
        c_cui_class_property_table<c_nag_message_screen_loader_component>::get_instance()),
    m_global_state(_state_start_download),
    m_per_user_state(_state_start_download),
    m_global_downloader(),
    m_per_user_downloader(),
    m_global_message(NULL),
    m_per_user_message(NULL),
    m_per_user_controller_index(first_controller()),
    m_screen_reference()
{
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        m_user_info[controller_index].xuid = 0;
        m_user_info[controller_index].last_per_user_message_id = NONE;
        m_user_info[controller_index].last_global_message_id = NONE;
        m_user_info[controller_index].viewed_per_user_message = false;
        m_user_info[controller_index].viewed_global_message = false;
    }
}

void c_nag_message_screen_loader_component::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        update_player_info(update_context);
        update_global_nag_message(update_context);
        update_per_user_nag_message(update_context);
        update_player_profiles(update_context);
    }
}

void c_nag_message_screen_loader_component::update_player_info(c_cui_update_context * update_context)
{
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            unsigned __int64 player_xuid = controller->get_player_xuid();
            if (player_xuid != m_user_info[controller_index].xuid)
            {
                m_user_info[controller_index].xuid = player_xuid;
                m_user_info[controller_index].last_per_user_message_id = NONE;
                m_user_info[controller_index].last_global_message_id = NONE;
                m_user_info[controller_index].viewed_per_user_message = false;
                m_user_info[controller_index].viewed_global_message = false;
            }
        }
    }
}

void c_nag_message_screen_loader_component::update_global_nag_message(c_cui_update_context * update_context)
{
    switch (m_global_state)
    {
    case _state_start_download:
        {
            c_downloader_url url;
            online_url_make_global_nag_message(&url);
            m_global_downloader.set_url(&url);
            m_global_state = _state_downloading;
        }
        break;

    case _state_downloading:
        {
            bool done = false;
            bool succeeded = false;
            bool not_found = false;
            update_downloader(&m_global_downloader, &m_global_message, &done, &succeeded, &not_found);
            if (not_found)
            {
                m_global_state = _state_done;
            }
            else if (done)
            {
                m_global_state = succeeded ? _state_waiting_to_show : _state_start_download;
            }
        }
        break;

    case _state_waiting_to_show:
        if (m_per_user_state != _state_showing)
        {
            bool should_show = false;
            for (e_controller_index controller_index = first_controller();
                controller_index != k_no_controller;
                controller_index = next_controller(controller_index))
            {
                if (m_user_info[controller_index].xuid != 0)
                {
                    c_controller_interface * controller = controller_get(controller_index);
                    if (controller->in_use() && controller->player_profile_interface_has_valid_contents())
                    {
                        c_player_profile_interface const * profile = controller->get_player_profile_interface();
                        if (profile != NULL)
                        {
                            long last_message_id = profile->get_last_global_nag_message_id();
                            long view_count = profile->get_last_global_nag_message_view_count();
                            generate_event(
                                _event_status,
                                "ui:global_nag: Profile Last message ID %d, Nag Message ID %d, Profile current view count %d, Nag desired view count %d",
                                last_message_id,
                                m_global_message->message_id,
                                view_count,
                                m_global_message->desired_view_count);
                            if (last_message_id != m_global_message->message_id ||
                                (!g_global_nag_message_shown_this_session && view_count < m_global_message->desired_view_count))
                            {
                                should_show = true;
                                break;
                            }
                        }
                    }
                }
            }

            if (should_show)
            {
                c_cui_screen_manager * screen_manager = cui_screen_manager_get();
                if (screen_manager->get_active_in_category(_console_window, static_cast<e_cui_screen_category>(16)) != NULL ||
                    screen_manager->get_active_in_category(_console_window, static_cast<e_cui_screen_category>(0)) != NULL ||
                    screen_manager->get_active_in_category(_console_window, static_cast<e_cui_screen_category>(2)) != NULL ||
                    screen_manager->get_active_in_category(_console_window, static_cast<e_cui_screen_category>(3)) != NULL)
                {
                    should_show = false;
                }
                else
                {
                    e_controller_index new_user_controller = user_interface_controller_get_new_user_controller_index();
                    if (VALID_CONTROLLER(new_user_controller))
                    {
                        should_show = false;
                    }
                }
            }

            if (should_show && g_cui_nag_messages_enabled)
            {
                s_cui_nag_message_parameters parameters;
                initialize_nag_message_parameters_from_blf_data(m_global_message, &parameters, true);
                cui_nag_message_reference_create(&m_screen_reference, update_context, k_any_controller, &parameters);
                m_global_state = _state_showing;
                for (e_controller_index controller_index = first_controller();
                    controller_index != k_no_controller;
                    controller_index = next_controller(controller_index))
                {
                    if (controller_get(controller_index)->in_use())
                    {
                        m_user_info[controller_index].last_global_message_id = m_global_message->message_id;
                        m_user_info[controller_index].viewed_global_message = true;
                        g_global_nag_message_shown_this_session = true;
                    }
                }
            }
        }
        break;

    case _state_showing:
        if (!m_screen_reference.is_valid())
        {
            m_global_state = _state_done;
        }
        break;
    }
}

void c_nag_message_screen_loader_component::update_per_user_nag_message(c_cui_update_context * update_context)
{
    switch (m_per_user_state)
    {
    case _state_start_download:
        {
            long message_index = network_user_messaging_get_per_user_nag_message_index(m_per_user_controller_index);
            if (message_index != NONE && m_user_info[m_per_user_controller_index].last_per_user_message_id == NONE)
            {
                c_downloader_url url;
                online_url_make_user_nag_message(&url, message_index);
                m_per_user_downloader.set_url(&url);
                m_per_user_state = _state_downloading;
            }
            else
            {
                advance_controller_index();
            }
        }
        break;

    case _state_downloading:
        {
            bool done = false;
            bool succeeded = false;
            bool not_found = false;
            update_downloader(&m_per_user_downloader, &m_per_user_message, &done, &succeeded, &not_found);
            if (done)
            {
                if (succeeded)
                {
                    m_per_user_state = _state_waiting_to_show;
                    m_user_info[m_per_user_controller_index].last_per_user_message_id = m_per_user_message->message_id;
                }
                else
                {
                    m_per_user_state = _state_start_download;
                    advance_controller_index();
                }
            }
        }
        break;

    case _state_waiting_to_show:
        if (m_global_state != _state_showing)
        {
            bool show_nag_message = false;
            bool waiting_for_profile = false;
            c_controller_interface * controller = controller_get(m_per_user_controller_index);
            if (controller->in_use())
            {
                c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
                if (profile != NULL)
                {
                    long last_message_id = profile->get_last_per_user_nag_message_id();
                    long view_count = profile->get_last_per_user_nag_message_view_count();
                    show_nag_message = (last_message_id != m_per_user_message->message_id) ||
                        (!controller->get_user_nag_message_viewed() && view_count < m_per_user_message->desired_view_count);
                }
                else
                {
                    waiting_for_profile = true;
                }
            }

            if (show_nag_message)
            {
                c_cui_screen_manager * screen_manager = cui_screen_manager_get();
                if (screen_manager->get_active_in_category(_console_window, static_cast<e_cui_screen_category>(16)) != NULL ||
                    screen_manager->get_active_in_category(_console_window, static_cast<e_cui_screen_category>(0)) != NULL ||
                    screen_manager->get_active_in_category(_console_window, static_cast<e_cui_screen_category>(2)) != NULL ||
                    screen_manager->get_active_in_category(_console_window, static_cast<e_cui_screen_category>(3)) != NULL)
                {
                    show_nag_message = false;
                }
                else
                {
                    e_controller_index new_user_controller = user_interface_controller_get_new_user_controller_index();
                    if (VALID_CONTROLLER(new_user_controller))
                    {
                        show_nag_message = false;
                    }
                }
            }

            if (!show_nag_message)
            {
                if (!waiting_for_profile)
                {
                    advance_controller_index();
                    m_per_user_state = _state_start_download;
                }
            }
            else if (g_cui_nag_messages_enabled)
            {
                s_cui_nag_message_parameters parameters;
                initialize_nag_message_parameters_from_blf_data(m_per_user_message, &parameters, false);
                cui_nag_message_reference_create(&m_screen_reference, update_context, m_per_user_controller_index, &parameters);
                m_per_user_state = _state_showing;
                m_user_info[m_per_user_controller_index].viewed_per_user_message = true;
                controller->set_user_nag_message_viewed(true);
            }
        }
        break;

    case _state_showing:
        if (!m_screen_reference.is_valid())
        {
            m_per_user_state = _state_start_download;
        }
        break;
    }
}

void c_nag_message_screen_loader_component::update_player_profiles(c_cui_update_context * update_context)
{
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (m_user_info[controller_index].viewed_per_user_message || m_user_info[controller_index].viewed_global_message)
        {
            c_controller_interface * controller = controller_get(controller_index);
            if (controller->in_use() && controller->player_profile_interface_has_valid_contents())
            {
                c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
                if (profile != NULL)
                {
                    if (m_user_info[controller_index].viewed_per_user_message)
                    {
                        profile->set_viewed_per_user_nag_message(m_user_info[controller_index].last_per_user_message_id);
                        m_user_info[controller_index].viewed_per_user_message = false;
                    }
                    if (m_user_info[controller_index].viewed_global_message)
                    {
                        profile->set_viewed_global_nag_message(m_user_info[controller_index].last_global_message_id);
                        m_user_info[controller_index].viewed_global_message = false;
                    }
                }
            }
        }
    }
}

void c_nag_message_screen_loader_component::advance_controller_index(void)
{
    m_per_user_controller_index = next_controller(m_per_user_controller_index);
    if (m_per_user_controller_index == k_no_controller)
    {
        m_per_user_controller_index = first_controller();
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
