/* ---------- headers */

#include <new>

#include "omaha\interface\components\delete_content_item_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_delete_content_item_component_type_name = 0x00100038,
    k_delete_content_item_component_category = 9,
    k_delete_content_item_confirm_dialog_name = 0x00060064,
    k_delete_content_item_in_progress_title = 0x000200F0,
    k_delete_content_item_in_progress_message = 0x000200F1,
    k_delete_content_item_succeeded_error = 0x000400B4,
    k_delete_content_item_failed_error = 0x000400B5,
    k_delete_content_item_property_content_item_data = 0x000E0126,
    k_delete_content_item_property_item_index = 0x000E034B,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_delete_content_item_component_properties[] =
{
    {
        { k_delete_content_item_property_content_item_data, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_delete_content_item_component, c_content_item_data_component_base *, &c_delete_content_item_component::get_content_item_data>,
        cui_set_scalar_property_by_value<c_delete_content_item_component, c_content_item_data_component_base *, &c_delete_content_item_component::set_content_item_data>,
    },
    {
        { k_delete_content_item_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_delete_content_item_component, long, &c_delete_content_item_component::get_item_index>,
        cui_set_scalar_property_by_value<c_delete_content_item_component, long, &c_delete_content_item_component::set_item_index>,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_delete_content_item_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_delete_content_item_component_type_name,
    k_delete_content_item_component_category,
    cui_component_create<c_delete_content_item_component>,
    cui_component_clone<c_delete_content_item_component>,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_delete_content_item_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_delete_content_item_component_properties,
    NUMBEROF(g_delete_content_item_component_properties));

/* ---------- public code */

c_delete_content_item_component::c_delete_content_item_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_delete_content_item_component>::get(),
        c_cui_class_property_table<c_delete_content_item_component>::get_instance()),
    m_content_item_data(NULL),
    m_item_index(-1),
    m_enumeration_result(),
    m_dialog_reference(),
    m_delete_task_ptr(),
    m_in_progress_reference()
{
}

c_delete_content_item_component::c_delete_content_item_component(c_delete_content_item_component const & other) :
    c_event_handler_component(other),
    m_content_item_data(other.m_content_item_data),
    m_item_index(other.m_item_index),
    m_enumeration_result(),
    m_dialog_reference(),
    m_delete_task_ptr(),
    m_in_progress_reference()
{
}

c_content_item_data_component_base * c_delete_content_item_component::get_content_item_data(void) const
{
    return m_content_item_data;
}

void c_delete_content_item_component::set_content_item_data(c_content_item_data_component_base * content_item_data)
{
    m_content_item_data = content_item_data;
}

long c_delete_content_item_component::get_item_index(void) const
{
    return m_item_index;
}

void c_delete_content_item_component::set_item_index(long item_index)
{
    m_item_index = item_index;
}

/* ---------- private code */

void c_delete_content_item_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    s_cui_dialog_result dialog_result;
    if (m_dialog_reference.get_result(&dialog_result) && dialog_result.selection_index == 0)
    {
        assert_decomp(
            !m_delete_task_ptr,
            "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\delete_content_item_component.cpp",
            95);

        m_delete_task_ptr = ui_content_task_make<c_content_delete_item_task>();
        if (m_delete_task_ptr)
        {
            e_controller_index controller_index = dialog_result.selection_event.get_controller_index();
            m_delete_task_ptr->initialize(&m_enumeration_result.platform_handle);
            if (ui_content_task_submit(controller_index, m_delete_task_ptr))
            {
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    controller_index,
                    k_delete_content_item_in_progress_title,
                    k_delete_content_item_in_progress_message);
            }
            else
            {
                user_interface_error_manager_get()->post_error(
                    k_delete_content_item_failed_error,
                    controller_index,
                    true);
                m_delete_task_ptr.reset();
                generate_event(
                    _event_warning,
                    "cui:delete_content_item_component: failed to submit delete task");
            }
        }
    }

    if (m_delete_task_ptr && m_delete_task_ptr->is_complete())
    {
        long error_name = -1;
        if (m_delete_task_ptr->is_complete_and_succeeded())
        {
            user_interface_content_broadcast_deletion_change(
                m_delete_task_ptr->get_controller_index(),
                m_enumeration_result);
            error_name = k_delete_content_item_succeeded_error;
        }
        else
        {
            error_name = k_delete_content_item_failed_error;
            generate_event(
                _event_warning,
                "cui:delete_content_item_component: failed to delete content item");
        }

        user_interface_error_manager_get()->post_error(
            error_name,
            m_delete_task_ptr->get_controller_index(),
            false);
        m_delete_task_ptr.reset();
        m_in_progress_reference.destroy();
    }
}

void c_delete_content_item_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (input_event != NULL && !m_dialog_reference.is_valid() && !m_delete_task_ptr && m_content_item_data != NULL)
    {
        if (m_content_item_data->get_content_enumeration_result(m_item_index, &m_enumeration_result))
        {
            cui_dialog_reference_create(
                &m_dialog_reference,
                update_context,
                input_event->get_controller_index(),
                k_delete_content_item_confirm_dialog_name);
        }
    }
}
