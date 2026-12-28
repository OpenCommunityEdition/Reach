/* ---------- headers */

#include "interfacelib\saved_search_save_custom_search_event_handler_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_browser_remote_search_data.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_saved_search_save_custom_search_component_type_name = 0x00100125,
    k_saved_search_save_custom_search_component_category = 13,
    k_saved_search_save_custom_search_dialog_name = 0x00060032,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_saved_search_save_custom_search_event_handler_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 1, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_custom_search_event_handler_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_save_custom_search_event_handler_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_save_custom_search_event_handler_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_save_custom_search_event_handler_component::set_driving_controller_index>
    },
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_custom_search_event_handler_component,
            c_screen_pipe_component *,
            &c_saved_search_save_custom_search_event_handler_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_saved_search_save_custom_search_event_handler_component,
            c_screen_pipe_component *,
            &c_saved_search_save_custom_search_event_handler_component::set_pipe_component>
    },
    {
        { 0x000E01FF, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_custom_search_event_handler_component,
            bool,
            &c_saved_search_save_custom_search_event_handler_component::is_enabled>,
        0
    },
    {
        { 0x000E01D6, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_custom_search_event_handler_component,
            wchar_t const *,
            &c_saved_search_save_custom_search_event_handler_component::get_default_text>,
        0
    },
    {
        { 0x000E01DE, _cui_property_type_const_wchar_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_custom_search_event_handler_component,
            wchar_t const *,
            &c_saved_search_save_custom_search_event_handler_component::get_desired_name>,
        cui_set_scalar_property_by_value<
            c_saved_search_save_custom_search_event_handler_component,
            wchar_t const *,
            &c_saved_search_save_custom_search_event_handler_component::set_desired_name>
    }
};

s_cui_component_description const c_cui_class_component_description<c_saved_search_save_custom_search_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_saved_search_save_custom_search_component_type_name,
    k_saved_search_save_custom_search_component_category,
    &cui_component_create<c_saved_search_save_custom_search_event_handler_component>,
    &cui_component_clone<c_saved_search_save_custom_search_event_handler_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_saved_search_save_custom_search_event_handler_component>::g_instance(
    c_cui_class_property_table<c_dialog_event_handler_component>::get_instance(),
    g_saved_search_save_custom_search_event_handler_component_properties,
    sizeof(g_saved_search_save_custom_search_event_handler_component_properties) / sizeof(g_saved_search_save_custom_search_event_handler_component_properties[0]));

/* ---------- public code */

c_static_wchar_string<256> generate_default_save_search_name(
    e_controller_index controller_index,
    s_online_file_search_query const * query,
    c_cui_component const * component,
    c_cui_update_context * update_context)
{
    c_static_wchar_string<256> result;
    {
        c_static_wchar_string<256> temp;

    if (strlen(query->gamertag) > 0)
    {
        result.print(L"%hs", query->gamertag);
        if (update_context->evaluate_string(component, 0x00020219, temp.get_buffer(), 256))
        {
            result.append(temp.get_string());
        }
    }
    else if (strlen(query->tag_set.tags[0].value) > 0)
    {
        result.print(L"%hs", query->tag_set.tags[0].value);
        if (update_context->evaluate_string(component, 0x0002021B, temp.get_buffer(), 256))
        {
            result.append(temp.get_string());
        }
    }

    if (!result.is_empty())
    {
        long string_id = 0x000201CD;
        switch (query->file_type)
        {
        case _content_item_type_screenshot:
            string_id = 0x000201C7;
            break;
        case _content_item_type_film:
            string_id = 0x000201C4;
            break;
        case _content_item_type_map_variant:
            string_id = 0x000201C5;
            break;
        case _content_item_type_game_variant:
            string_id = 0x000201C6;
            break;
        }
        if (update_context->evaluate_string(component, string_id, temp.get_buffer(), 256))
        {
            result.append(temp.get_string());
        }
    }
    else
    {
        long string_id = 0x00020221;
        switch (query->file_type)
        {
        case _content_item_type_screenshot:
            string_id = 0x0002021D;
            break;
        case _content_item_type_film:
            string_id = 0x0002021E;
            break;
        case _content_item_type_map_variant:
            string_id = 0x0002021F;
            break;
        case _content_item_type_game_variant:
            string_id = 0x00020220;
            break;
        }
        if (update_context->evaluate_string(component, string_id, temp.get_buffer(), 256))
        {
            result.print(temp.get_string());
        }
    }

    if (VALID_CONTROLLER(controller_index))
    {
        c_player_profile_interface const * player_profile;
        long suffix_id;
        {
            long duplicate_count;
            s_online_file_search_query const * saved_query;
            {
                c_controller_interface * controller = controller_get(controller_index);
                player_profile = 0;
                duplicate_count = 0;
                if (controller->in_use())
                {
                    player_profile = controller->get_player_profile_interface();
                    for (long i = 0; i < player_profile->get_saved_search_count(); i++)
                    {
                        saved_query = player_profile->get_saved_search_query(i);
                        if (*query == *saved_query)
                        {
                            duplicate_count++;
                        }
                    }
                }
            }

            switch (duplicate_count)
            {
            default:
                suffix_id = 0x00020222;
                break;
            case 1:
                suffix_id = 0x00020223;
                break;
            case 2:
                suffix_id = 0x00020224;
                break;
            case 3:
                suffix_id = 0x00020225;
                break;
            case 4:
            case 5:
                suffix_id = 0x00020226;
                break;
            }
            if (update_context->evaluate_string(component, suffix_id, temp.get_buffer(), 256))
            {
                result.append(temp.get_string());
            }
        }
    }
    else
    {
        generate_event(
            _event_warning,
            "ui:c_saved_search_save_custom_search_event_handler_component: supplied controller is invalid, can't check for duplicate searches",
            controller_index);
    }

    }

    return result;
}

bool s_online_file_search_query::operator==(s_online_file_search_query const & other) const
{
    bool equal =
        other.file_type == file_type &&
        other.game_engine_type == game_engine_type &&
        other.age == age &&
        other.sort_criteria == sort_criteria &&
        other.map_id == map_id &&
        other.filter_by_author == filter_by_author &&
        other.megalo_category_index == megalo_category_index;
    if (equal)
    {
        equal = csstrnicmp(other.gamertag, gamertag, sizeof(gamertag)) == 0;
    }
    if (equal)
    {
        equal = csstrnicmp(other.tag_set.tags[0].value, tag_set.tags[0].value, sizeof(tag_set.tags[0].value)) == 0;
    }
    return equal;
}

void save_search_to_profile(
    e_controller_index controller_index,
    s_online_file_search_query const * query,
    unsigned __int64 share_id,
    c_static_wchar_string<256> * desired_name,
    c_cui_component const * component,
    c_cui_update_context * update_context)
{
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
            if (player_profile != 0)
            {
                player_profile->add_saved_search(
                    system_seconds_since_1970(),
                    desired_name->get_string(),
                    share_id,
                    query);
            }
        }
    }
}

c_saved_search_save_custom_search_event_handler_component::c_saved_search_save_custom_search_event_handler_component(void) :
    c_dialog_event_handler_component(
        k_saved_search_save_custom_search_dialog_name,
        c_cui_class_component_description<c_saved_search_save_custom_search_event_handler_component>::get(),
        c_cui_class_property_table<c_saved_search_save_custom_search_event_handler_component>::get_instance()),
    m_pipe_component(0),
    m_driving_controller_index(k_no_controller),
    m_default_text(),
    m_desired_name()
{
}

c_saved_search_save_custom_search_event_handler_component::c_saved_search_save_custom_search_event_handler_component(
    c_saved_search_save_custom_search_event_handler_component const & other) :
    c_dialog_event_handler_component(other),
    m_pipe_component(other.m_pipe_component),
    m_driving_controller_index(other.m_driving_controller_index),
    m_default_text(other.m_default_text),
    m_desired_name(other.m_desired_name)
{
}

c_screen_pipe_component * c_saved_search_save_custom_search_event_handler_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_saved_search_save_custom_search_event_handler_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

bool c_saved_search_save_custom_search_event_handler_component::is_enabled(void) const
{
    bool enabled = false;
    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        c_controller_interface * controller = controller_get(m_driving_controller_index);
        if (controller->in_use())
        {
            c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
            s_online_file_search_query const * query = pipe != 0 ? pipe->get_custom_search_entry() : 0;
            if (query != 0)
            {
                enabled = true;
                if (enabled)
                {
                    c_file_browser_remote_search_data * remote_search_data = pipe != 0 ? pipe->get_remote_search_data() : 0;
                    if (remote_search_data != 0)
                    {
                        s_online_file_summary_listing_entry const * summary_listing;
                        e_file_browser_result result = remote_search_data->get_search_summary_listing_entry(
                            controller->get_player_xuid(),
                            query,
                            &summary_listing);
                        switch (result)
                        {
                        case _file_browser_result_success:
                        case _file_browser_result_success_cached:
                            break;
                        default:
                            enabled = false;
                            break;
                        }
                    }
                }
            }
        }
    }
    return enabled;
}

void c_saved_search_save_custom_search_event_handler_component::set_desired_name(wchar_t const * desired_name)
{
    if (desired_name != 0)
    {
        m_desired_name.set(desired_name);
    }
}

/* ---------- private code */

void c_saved_search_save_custom_search_event_handler_component::do_update(c_cui_update_context * update_context)
{
    c_dialog_event_handler_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        s_online_file_search_query const * pipe_query;
        {
            c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
            pipe_query = pipe != 0 ? pipe->get_custom_search_entry() : 0;
            if (pipe_query != 0)
            {
                s_online_file_search_query query = *pipe_query;
                if (!query.filter_by_author)
                {
                    pipe->set_custom_search_default_values(c_file_browser_pipe::_custom_search_defaults_0, &query);
                    query.filter_by_author = false;
                    strcpy_s(query.gamertag, sizeof(query.gamertag), pipe_query->gamertag);
                }
                m_default_text = generate_default_save_search_name(m_driving_controller_index, &query, this, update_context);
            }
        }
    }
}

void c_saved_search_save_custom_search_event_handler_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
    if (get_mode() == _cui_component_mode_running && dialog_result->selection_index == 0)
    {
        s_online_file_search_query const * query;
        {
            c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
            query = pipe != 0 ? pipe->get_custom_search_entry() : 0;
        }
        if (query != 0)
        {
            save(update_context, dialog_result->selection_event.get_controller_index(), query);
        }
    }
}

void c_saved_search_save_custom_search_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        s_online_file_search_query const * query;
        {
            c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
            query = pipe != 0 ? pipe->get_custom_search_entry() : 0;
        }
        if (is_enabled() && query != 0 && input_event != 0)
        {
            bool storage_full = false;
            if (VALID_CONTROLLER(input_event->get_controller_index()))
            {
                c_controller_interface * controller = controller_get(input_event->get_controller_index());
                if (controller->in_use())
                {
                    c_player_profile_interface const * player_profile = controller->get_player_profile_interface();
                    if (player_profile != 0)
                    {
                        storage_full = player_profile->is_saved_search_storage_full();
                    }
                    if (storage_full)
                    {
                        c_dialog_event_handler_component::do_handle_event(update_context, event);
                    }
                    else
                    {
                        save(update_context, input_event->get_controller_index(), query);
                    }
                }
            }
        }
    }
}

void c_saved_search_save_custom_search_event_handler_component::save(
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_online_file_search_query const * query)
{
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
            c_file_browser_remote_search_data * remote_search_data = pipe != 0 ? pipe->get_remote_search_data() : 0;
            if (remote_search_data != 0)
            {
                s_online_file_summary_listing_entry const * summary_listing;
                e_file_browser_result result = remote_search_data->get_search_summary_listing_entry(
                    controller->get_player_xuid(),
                    query,
                    &summary_listing);
                switch (result)
                {
                case _file_browser_result_success:
                case _file_browser_result_success_cached:
                    save_search_to_profile(controller_index, query, summary_listing->share_id, &m_desired_name, this, update_context);
                    break;
                }
            }
        }
    }
}
