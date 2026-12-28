/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include <xtl.h>

#include "interfacelib\rename_content_item_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_extensions.h"

/* ---------- constants */

enum
{
    k_rename_content_item_component_type_name = 0x00100113,
    k_rename_content_item_component_category = 9,

    k_rename_content_item_property_content_item_data = 0x000E0126,
    k_rename_content_item_property_item_index = 0x000E034B,
    k_rename_content_item_property_display_name = 0x000E01EC,

    k_rename_content_item_in_progress_title = 0x00020118,
    k_rename_content_item_in_progress_message = 0x00020119,

    k_rename_content_item_error_success = 0x000400B6,
    k_rename_content_item_error_failure = 0x000400B7,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long const c_rename_content_item_component::k_default_timeout_second_count = 30;

static s_cui_object_property_table_entry g_rename_content_item_component_properties[] =
{
    {
        { k_rename_content_item_property_content_item_data, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_rename_content_item_component, c_content_item_data_component_base *, &c_rename_content_item_component::get_content_item_data>,
        cui_set_scalar_property_by_value<c_rename_content_item_component, c_content_item_data_component_base *, &c_rename_content_item_component::set_content_item_data>
    },
    {
        { k_rename_content_item_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_rename_content_item_component, long, &c_rename_content_item_component::get_item_index>,
        cui_set_scalar_property_by_value<c_rename_content_item_component, long, &c_rename_content_item_component::set_item_index>
    },
    {
        { k_rename_content_item_property_display_name, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_rename_content_item_component, wchar_t const *, &c_rename_content_item_component::get_display_name>,
        cui_set_scalar_property_by_value<c_rename_content_item_component, wchar_t const *, &c_rename_content_item_component::set_display_name>
    },
};

s_cui_component_description const c_cui_class_component_description<c_rename_content_item_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_rename_content_item_component_type_name,
    k_rename_content_item_component_category,
    cui_component_create<c_rename_content_item_component>,
    cui_component_clone<c_rename_content_item_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_rename_content_item_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_rename_content_item_component_properties,
    sizeof(g_rename_content_item_component_properties) / sizeof(g_rename_content_item_component_properties[0]));

/* ---------- public code */

c_rename_content_item_component::c_rename_content_item_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_rename_content_item_component>::get(),
        c_cui_class_property_table<c_rename_content_item_component>::get_instance()),
    m_content_item_data(NULL),
    m_item_index(NONE),
    m_display_name(),
    m_rename_task(),
    m_in_progress_reference()
{
}

c_rename_content_item_component::c_rename_content_item_component(
    c_rename_content_item_component const & other) :
    c_event_handler_component(other),
    m_content_item_data(other.m_content_item_data),
    m_item_index(other.m_item_index),
    m_display_name(other.m_display_name),
    m_rename_task(),
    m_in_progress_reference()
{
}

c_content_item_data_component_base * c_rename_content_item_component::get_content_item_data(void) const
{
    return m_content_item_data;
}

void c_rename_content_item_component::set_content_item_data(c_content_item_data_component_base * content_item_data)
{
    m_content_item_data = content_item_data;
}

long c_rename_content_item_component::get_item_index(void) const
{
    return m_item_index;
}

void c_rename_content_item_component::set_item_index(long item_index)
{
    m_item_index = item_index;
}

wchar_t const * c_rename_content_item_component::get_display_name(void) const
{
    return m_display_name.get_string();
}

void c_rename_content_item_component::set_display_name(wchar_t const * display_name)
{
    if (display_name != NULL)
    {
        m_display_name.set(display_name);
    }
    else
    {
        m_display_name.clear();
    }
}

/* ---------- private code */

void c_rename_content_item_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    if (m_rename_task && m_rename_task->is_complete())
    {
        long error_name = NONE;
        if (m_rename_task->is_complete_and_succeeded())
        {
            error_name = k_rename_content_item_error_success;
        }
        else
        {
            error_name = k_rename_content_item_error_failure;
            generate_event(_event_warning, "cui:rename_content_item_component: failed to rename content item");
        }

        user_interface_error_manager_get()->post_error(
            error_name,
            m_rename_task->get_controller_index(),
            false);
        m_rename_task.reset();
        m_in_progress_reference.destroy();
    }
}

void c_rename_content_item_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    s_content_enumeration_result enumeration_result;
    if (input_event != NULL &&
        !m_rename_task &&
        m_content_item_data != NULL &&
        m_content_item_data->get_content_enumeration_result(m_item_index, &enumeration_result) &&
        !m_display_name.is_empty())
    {
        e_controller_index controller_index = input_event->get_controller_index();
        m_rename_task = ui_content_task_make<c_content_rename_item_task>();
        if (m_rename_task)
        {
            m_rename_task->initialize(
                k_default_timeout_second_count,
                &enumeration_result.platform_handle,
                &m_display_name,
                NULL,
                0,
                NONE);
            if (m_rename_task->submit(controller_index))
            {
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    controller_index,
                    k_rename_content_item_in_progress_title,
                    k_rename_content_item_in_progress_message);
            }
            else
            {
                user_interface_error_manager_get()->post_error(
                    k_rename_content_item_error_failure,
                    controller_index,
                    true);
                m_rename_task.reset();
                generate_event(_event_warning, "cui:rename_content_item_component: failed to submit rename task");
            }
        }
    }
}
