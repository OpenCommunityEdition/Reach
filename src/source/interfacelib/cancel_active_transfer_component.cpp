/* ---------- headers */

#include "interfacelib\cancel_active_transfer_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\active_transfer_data_component.h"
#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\online\files\online_file_transfer_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cancel_active_transfer_component_type_name = 0x0010001B,
    k_cancel_active_transfer_component_category = 9,
    k_cancel_active_transfer_property_data = 0x000E000B,
    k_cancel_active_transfer_property_item_index = 0x000E034B,
    k_cancel_active_transfer_dialog_name = 0x00060065,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_cancel_active_transfer_component_properties[] =
{
    {
        { k_cancel_active_transfer_property_data, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_cancel_active_transfer_component, c_active_transfer_data_component *, &c_cancel_active_transfer_component::get_data>,
        cui_set_scalar_property_by_value<c_cancel_active_transfer_component, c_active_transfer_data_component *, &c_cancel_active_transfer_component::set_data>,
    },
    {
        { k_cancel_active_transfer_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_cancel_active_transfer_component, long, &c_cancel_active_transfer_component::get_item_index>,
        cui_set_scalar_property_by_value<c_cancel_active_transfer_component, long, &c_cancel_active_transfer_component::set_item_index>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_cancel_active_transfer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cancel_active_transfer_component_type_name,
    k_cancel_active_transfer_component_category,
    &cui_component_create<c_cancel_active_transfer_component>,
    &cui_component_clone<c_cancel_active_transfer_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_cancel_active_transfer_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_cancel_active_transfer_component_properties,
    sizeof(g_cancel_active_transfer_component_properties) / sizeof(g_cancel_active_transfer_component_properties[0]));

/* ---------- public code */

c_cancel_active_transfer_component::c_cancel_active_transfer_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_cancel_active_transfer_component>::get(),
        c_cui_class_property_table<c_cancel_active_transfer_component>::get_instance()),
    m_data(NULL),
    m_item_index(-1),
    m_transfer(),
    m_dialog_reference()
{
}

c_cancel_active_transfer_component::c_cancel_active_transfer_component(c_cancel_active_transfer_component const & other) :
    c_event_handler_component(other),
    m_data(other.m_data),
    m_item_index(other.m_item_index),
    m_transfer(other.m_transfer),
    m_dialog_reference(other.m_dialog_reference)
{
}

/* ---------- private code */

void c_cancel_active_transfer_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);
    s_cui_dialog_result dialog_result;
    if (m_dialog_reference.get_result(&dialog_result) && dialog_result.selection_index == 0)
    {
        online_file_transfer_manager_delete_transfer(&m_transfer);
    }
}

void c_cancel_active_transfer_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (input_event != NULL &&
        !m_dialog_reference.is_valid() &&
        m_data != NULL &&
        m_item_index >= 0 &&
        m_item_index < m_data->get_item_count())
    {
        m_transfer = m_data->get_item(m_item_index);
        if (m_transfer.is_valid())
        {
            cui_dialog_reference_create(
                &m_dialog_reference,
                update_context,
                input_event->get_controller_index(),
                k_cancel_active_transfer_dialog_name);
        }
        else
        {
            generate_event(_event_warning, "cui:cancel_active_transfer_component: transfer invalid; ignoring");
        }
    }
}
