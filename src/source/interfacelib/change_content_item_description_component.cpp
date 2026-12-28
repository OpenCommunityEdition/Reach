/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include <xtl.h>

#include "omaha\interface\components\change_content_item_description_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_change_content_item_description_component_type_name = 0x0010001F,
    k_change_content_item_description_component_category = 9,

    k_change_content_item_description_property_content_item_full_data = 0x000E0128,
    k_change_content_item_description_property_item_index = 0x000E034B,
    k_change_content_item_description_property_display_description = 0x000E01EA,
    k_change_content_item_description_property_result_event_component = 0x000E0545,

    k_change_content_item_description_in_progress_title = 0x00020102,
    k_change_content_item_description_in_progress_message = 0x00020103,

    k_change_content_item_description_error_temp_or_guest_profile = 0x000400A5,
    k_change_content_item_description_error_success = 0x000400D6,
    k_change_content_item_description_error_failure = 0x000400D7,

    k_change_content_item_description_event_success = 0x0008009F,
    k_change_content_item_description_event_failure = 0x000800A0,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_change_content_item_description_component_properties[] =
{
    {
        { k_change_content_item_description_property_content_item_full_data, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_content_item_description_component, c_content_item_full_data_component *, &c_change_content_item_description_component::get_content_item_full_data>,
        cui_set_scalar_property_by_value<c_change_content_item_description_component, c_content_item_full_data_component *, &c_change_content_item_description_component::set_content_item_full_data>
    },
    {
        { k_change_content_item_description_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_content_item_description_component, long, &c_change_content_item_description_component::get_item_index>,
        cui_set_scalar_property_by_value<c_change_content_item_description_component, long, &c_change_content_item_description_component::set_item_index>
    },
    {
        { k_change_content_item_description_property_display_description, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_content_item_description_component, wchar_t const *, &c_change_content_item_description_component::get_display_description>,
        cui_set_scalar_property_by_value<c_change_content_item_description_component, wchar_t const *, &c_change_content_item_description_component::set_display_description>
    },
    {
        { k_change_content_item_description_property_result_event_component, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_change_content_item_description_component, c_input_event_component *, &c_change_content_item_description_component::get_result_event_component>,
        NULL
    },
};

s_cui_component_description const c_cui_class_component_description<c_change_content_item_description_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_change_content_item_description_component_type_name,
    k_change_content_item_description_component_category,
    cui_component_create<c_change_content_item_description_component>,
    cui_component_clone<c_change_content_item_description_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_change_content_item_description_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_change_content_item_description_component_properties,
    sizeof(g_change_content_item_description_component_properties) / sizeof(g_change_content_item_description_component_properties[0]));

/* ---------- public code */

c_change_content_item_description_component::c_change_content_item_description_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_change_content_item_description_component>::get(),
        c_cui_class_property_table<c_change_content_item_description_component>::get_instance()),
    m_content_item_full_data(NULL),
    m_item_index(-1),
    m_display_description(),
    m_result_event_component(),
    m_platform_handle(),
    m_cancel(),
    m_open_close_task_data(),
    m_async_task(),
    m_in_progress_reference()
{
}

c_change_content_item_description_component::c_change_content_item_description_component(
    c_change_content_item_description_component const & other) :
    c_event_handler_component(other),
    m_content_item_full_data(other.m_content_item_full_data),
    m_item_index(other.m_item_index),
    m_display_description(other.m_display_description),
    m_result_event_component(),
    m_platform_handle(),
    m_cancel(),
    m_open_close_task_data(),
    m_async_task(),
    m_in_progress_reference()
{
}

c_change_content_item_description_component::~c_change_content_item_description_component(void)
{
    if (m_async_task.is_busy())
    {
        m_cancel.set(1);
        m_async_task.yield_until_done();
    }
}

/* ---------- private code */

void c_change_content_item_description_component::do_update(c_cui_update_context * update_context)
{
    m_result_event_component.set_event_name(-1);
    c_event_handler_component::do_update(update_context);

    long error_name;
    if (m_async_task.is_complete())
    {
        bool const succeeded = m_async_task.get_result() != _async_pending_bool_false;
        error_name = -1;
        if (succeeded)
        {
            user_interface_content_broadcast_metadata_change(
                m_result_event_component.get_controller_index(),
                m_platform_handle,
                m_metadata);
            error_name = k_change_content_item_description_error_success;
        }
        else
        {
            error_name = k_change_content_item_description_error_failure;
        }

        if (error_name != -1)
        {
            user_interface_error_manager_get()->post_error(
                error_name,
                m_result_event_component.get_controller_index(),
                false);
        }

        m_result_event_component.set_event_name(
            succeeded ? k_change_content_item_description_event_success : k_change_content_item_description_event_failure);
        m_in_progress_reference.destroy();
        m_async_task.reset();
        m_open_close_task_data.destruct();
    }
}

void c_change_content_item_description_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (m_content_item_full_data == NULL)
    {
        generate_event(_event_error, "cui:change_content_item_description_component: invalid event");
    }
    else if (m_item_index < 0 || m_item_index >= m_content_item_full_data->get_item_count())
    {
        generate_event(
            _event_error,
            "cui:change_content_item_description_component: item index %d out of range (%d)",
            m_item_index,
            m_content_item_full_data->get_item_count());
    }
    else if (input_event == NULL)
    {
        generate_event(_event_error, "cui:change_content_item_description_component: invalid event");
    }
    else if (m_async_task.is_valid())
    {
        generate_event(_event_error, "cui:change_content_item_description_component: existing task already in progress");
    }
    else
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface * controller = controller_get(controller_index);
        c_content_item_full_data_component::s_item const * item = m_content_item_full_data->get_item(m_item_index);
        if (controller->is_unsigned_in_user() || controller->is_guest())
        {
            user_interface_error_manager_get()->post_error(
                k_change_content_item_description_error_temp_or_guest_profile,
                controller_index,
                false);
            generate_event(_event_error, "cui:save_autosave_queue_item_component: Temp and guest profiles cannot save data.");
        }
        else if (content_get_controller_state(controller_index) != _content_controller_state_ready)
        {
            user_interface_offer_opportunity_to_select_storage_device(controller_index, -1, -1);
        }
        else if (item == NULL || !item->metadata_valid)
        {
            generate_event(
                _event_error,
                "cui:change_content_item_description_component: item %d not available (yet?)",
                m_item_index);
        }
        else
        {
            m_platform_handle = item->platform_handle;
            m_metadata = item->metadata;
            if (!m_display_description.is_equal(m_metadata.display.description))
            {
                content_item_metadata_set_display_description(&m_metadata, m_display_description.get_string());
                content_item_metadata_create_or_modify(&m_metadata, false, controller_index);
            }

            m_open_close_task_data.construct(
                controller_index,
                &m_platform_handle,
                c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count>(),
                c_saved_game_file_update_metadata_in_content_item_async(&m_metadata));
            if (t_open_close_task::submit(m_open_close_task_data.get(), &m_cancel, &m_async_task))
            {
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    controller_index,
                    k_change_content_item_description_in_progress_title,
                    k_change_content_item_description_in_progress_message);
                m_result_event_component.set_input_event(input_event->get_input_event());
                m_result_event_component.set_event_name(-1);
            }
            else
            {
                m_open_close_task_data.destruct();
                generate_event(_event_error, "cui:change_content_item_description_component: failed to submit task");
            }
        }
    }
}
