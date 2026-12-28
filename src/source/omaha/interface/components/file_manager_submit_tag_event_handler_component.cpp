/* ---------- headers */

#include "omaha\interface\components\file_manager_submit_tag_event_handler_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\language.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\file_browser_file_details_data.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_manager_listing_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_string_verification.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

enum
{
    k_file_manager_submit_tag_event_handler_component_type_name = 0x00100063,
    k_file_manager_submit_tag_event_handler_component_category = 13,
    k_file_share_submit_tag_in_progress_title = 0x000200EE,
    k_file_share_submit_tag_in_progress_message = 0x000200EF,
    k_file_share_tag_failed_verification_error = 0x00040059,
    k_file_share_tag_invalid_length_error = 0x0004005A,
    k_file_share_tag_verification_task_failed_error = 0x000400C8,
    k_file_share_submit_tag_requires_live_error = 0x000400CC,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_file_manager_submit_tag_event_handler_component_properties[] =
{
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_submit_tag_event_handler_component, c_screen_pipe_component *, &c_file_manager_submit_tag_event_handler_component::get_pipe_component>,
        cui_set_scalar_property_by_value<c_file_manager_submit_tag_event_handler_component, c_screen_pipe_component *, &c_file_manager_submit_tag_event_handler_component::set_pipe_component>,
    },
    {
        { 0x000E0215, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_submit_tag_event_handler_component, c_cui_component *, &c_file_manager_submit_tag_event_handler_component::get_file_manager_component>,
        cui_set_scalar_property_by_value<c_file_manager_submit_tag_event_handler_component, c_cui_component *, &c_file_manager_submit_tag_event_handler_component::set_file_manager_component>,
    },
    {
        { 0x000E0214, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_submit_tag_event_handler_component, long, &c_file_manager_submit_tag_event_handler_component::get_file_index>,
        cui_set_scalar_property_by_value<c_file_manager_submit_tag_event_handler_component, long, &c_file_manager_submit_tag_event_handler_component::set_file_index>,
    },
    {
        { 0x000E0456, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_submit_tag_event_handler_component, wchar_t const *, &c_file_manager_submit_tag_event_handler_component::get_name>,
        cui_set_scalar_property_by_value<c_file_manager_submit_tag_event_handler_component, wchar_t const *, &c_file_manager_submit_tag_event_handler_component::set_name>,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_submit_tag_event_handler_component, bool, &c_file_manager_submit_tag_event_handler_component::is_busy>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_file_manager_submit_tag_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_file_manager_submit_tag_event_handler_component_type_name,
    k_file_manager_submit_tag_event_handler_component_category,
    cui_component_create<c_file_manager_submit_tag_event_handler_component>,
    cui_component_clone<c_file_manager_submit_tag_event_handler_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_file_manager_submit_tag_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_file_manager_submit_tag_event_handler_component_properties,
    sizeof(g_file_manager_submit_tag_event_handler_component_properties) / sizeof(g_file_manager_submit_tag_event_handler_component_properties[0]));

/* ---------- public code */

c_file_manager_submit_tag_event_handler_component::c_file_manager_submit_tag_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_file_manager_submit_tag_event_handler_component>::get(),
        c_cui_class_property_table<c_file_manager_submit_tag_event_handler_component>::get_instance()),
    m_pipe_component(NULL),
    m_file_manager_component(NULL),
    m_file_index(-1),
    m_controller_index(k_no_controller),
    m_owner_xuid(0),
    m_share_id(0),
    m_server_file_id(0),
    m_tag_name(),
    m_in_progress_reference(),
    m_verify_strings_task(),
    m_verifying_tag(false)
{
}

c_file_manager_submit_tag_event_handler_component::c_file_manager_submit_tag_event_handler_component(
    c_file_manager_submit_tag_event_handler_component const & other) :
    c_event_handler_component(other),
    m_pipe_component(other.m_pipe_component),
    m_file_manager_component(other.m_file_manager_component),
    m_file_index(other.m_file_index),
    m_controller_index(other.m_controller_index),
    m_owner_xuid(other.m_owner_xuid),
    m_share_id(other.m_share_id),
    m_server_file_id(other.m_server_file_id),
    m_tag_name(other.m_tag_name),
    m_in_progress_reference(other.m_in_progress_reference),
    m_verify_strings_task(other.m_verify_strings_task),
    m_verifying_tag(other.m_verifying_tag)
{
}

c_file_manager_submit_tag_event_handler_component::~c_file_manager_submit_tag_event_handler_component(void)
{
    if (m_verify_strings_task.busy())
    {
        overlapped_task_block_until_finished(&m_verify_strings_task);
    }
}

c_screen_pipe_component * c_file_manager_submit_tag_event_handler_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_file_manager_submit_tag_event_handler_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

c_cui_component * c_file_manager_submit_tag_event_handler_component::get_file_manager_component(void) const
{
    return m_file_manager_component;
}

void c_file_manager_submit_tag_event_handler_component::set_file_manager_component(c_cui_component * component)
{
    if (get_mode() == _cui_component_mode_running)
    {
        m_file_manager_component = cui_dynamic_cast<c_file_manager_listing_component *>(component);
    }
}

long c_file_manager_submit_tag_event_handler_component::get_file_index(void) const
{
    return m_file_index;
}

void c_file_manager_submit_tag_event_handler_component::set_file_index(long file_index)
{
    m_file_index = file_index;
}

wchar_t const * c_file_manager_submit_tag_event_handler_component::get_name(void) const
{
    return m_tag_name.get_string();
}

void c_file_manager_submit_tag_event_handler_component::set_name(wchar_t const * name)
{
    m_tag_name.set(name != NULL ? name : L"");
}

bool c_file_manager_submit_tag_event_handler_component::is_busy(void) const
{
    bool busy = false;
    if (get_mode() == _cui_component_mode_running)
    {
        c_file_browser_pipe const * file_pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
        c_file_browser_file_details_data const * details_data = file_pipe != NULL ? file_pipe->get_file_details_data() : NULL;
        if (details_data != NULL)
        {
            busy = details_data->is_file_details_tag_uploader_busy();
        }
    }
    return busy;
}

/* ---------- private code */

void c_file_manager_submit_tag_event_handler_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    if (!m_verify_strings_task.busy() && m_verifying_tag)
    {
        m_in_progress_reference.destroy();

        if (m_verify_strings_task.get_task_state() == _overlapped_task_state_succeeded)
        {
            char tag_ascii[k_file_manager_submit_tag_max_length];
            wchar_string_to_ascii_string(m_tag_name.get_string(), tag_ascii, k_file_manager_submit_tag_max_length, NULL);

            if (m_verify_strings_task.string_passed_verification(0) ||
                user_interface_verify_string(m_tag_name.get_string()))
            {
                c_file_browser_pipe * file_pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
                c_file_browser_file_details_data * details_data = file_pipe != NULL ? file_pipe->get_file_details_data() : NULL;
                if (details_data != NULL)
                {
                    details_data->submit_file_details_tag(m_owner_xuid, m_share_id, m_server_file_id, tag_ascii);
                }
            }
            else
            {
                user_interface_error_manager_get()->post_error(
                    k_file_share_tag_failed_verification_error,
                    m_controller_index,
                    false);
                generate_event(
                    _event_warning,
                    "cui:file_manager_submit_tag_event_handler_component: tag \"%s\" failed string verification",
                    tag_ascii);
            }
        }
        else
        {
            user_interface_error_manager_get()->post_error(
                k_file_share_tag_verification_task_failed_error,
                m_controller_index,
                false);
            generate_event(
                _event_error,
                "cui:file_manager_submit_tag_event_handler_component: string verification task failed");
        }

        m_verifying_tag = false;
    }
}

void c_file_manager_submit_tag_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);

    if (m_pipe_component == NULL)
    {
        generate_event(_event_warning, "cui:submit_tag_event_handler_component: missing or wrong component for file browser pipe component");
    }

    if (m_file_manager_component == NULL)
    {
        generate_event(_event_warning, "cui:submit_tag_event_handler_component: missing or wrong component for listing component");
    }

    if (input_event != NULL && m_file_manager_component != NULL)
    {
        m_controller_index = input_event->get_controller_index();
        c_controller_interface const * controller = controller_get(m_controller_index);
        bool signed_in_to_live = online_is_connected_to_live() && controller->is_signed_in_to_live();
        if (!signed_in_to_live)
        {
            user_interface_error_manager_get()->post_error(
                k_file_share_submit_tag_requires_live_error,
                m_controller_index,
                false);
            generate_event(_event_warning, "cui:submit_tag_event_handler_component: missing or wrong component for listing component");
        }
        else
        {
            c_file_browser_pipe * file_pipe;
            c_file_browser_file_details_data * details_data;
            m_tag_name.trim();
            if (static_cast<unsigned long>(m_tag_name.length()) >= k_file_manager_submit_tag_min_length &&
                static_cast<unsigned long>(m_tag_name.length()) <= (k_file_manager_submit_tag_max_length - 1))
            {
                long absolute_index = m_file_manager_component->relative_index_to_absolute_index(m_file_index);
                file_pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
                details_data = file_pipe != NULL ? file_pipe->get_file_details_data() : NULL;
                if (details_data != NULL)
                {
                    if (m_file_manager_component != NULL)
                    {
                        unsigned __int64 const * server_file_id_ptr =
                            m_file_manager_component->is_valid_absolute_index(absolute_index)
                                ? reinterpret_cast<unsigned __int64 const *>(m_file_manager_component->get_item_metadata(absolute_index))
                                : NULL;
                        if (server_file_id_ptr != NULL)
                        {
                            m_owner_xuid = m_file_manager_component->get_owner_id();
                            m_share_id = m_file_manager_component->get_share_id();
                            m_server_file_id = *server_file_id_ptr;
                        }
                    }

                    if (m_server_file_id != 0 && !m_verify_strings_task.busy())
                    {
                        {
                            c_cui_in_progress_parameters in_progress_parameters(
                                k_file_share_submit_tag_in_progress_title,
                                k_file_share_submit_tag_in_progress_message);
                            cui_in_progress_reference_create(
                                &m_in_progress_reference,
                                update_context,
                                m_controller_index,
                                &in_progress_parameters);
                        }

                        wchar_t const * tag_string = m_tag_name.get_string();
                        m_verify_strings_task.reset();
                        m_verify_strings_task.initialize(get_current_language(), &tag_string, 1);
                        overlapped_task_start_internal(
                            &m_verify_strings_task,
                            "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_manager_submit_tag_event_handler_component.cpp",
                            304);
                        m_verifying_tag = true;
                    }
                    else
                    {
                        generate_event(_event_warning, "cui:submit_tag_event_handler_component: server file id is invalid?");
                    }
                }
                else
                {
                    generate_event(_event_warning, "cui:file_manager_submit_tag_event_handler_component: can't get file browser pipe component");
                }
            }
            else
            {
                user_interface_error_manager_get()->post_error(
                    k_file_share_tag_invalid_length_error,
                    m_controller_index,
                    false);
                generate_event(
                    _event_warning,
                    "cui:file_manager_submit_tag_event_handler_component: tag \"%S\" is invalid",
                    m_tag_name.get_string());
            }
        }
    }
}
