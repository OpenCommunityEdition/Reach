/* ---------- headers */

#include "interfacelib\bump_active_transfer_priority_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\active_transfer_data_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\math\integer_math.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\online\files\online_file_transfer_tracker.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_bump_active_transfer_priority_component_type_name = 0x00100015,
    k_bump_active_transfer_priority_component_category = 9
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_bump_active_transfer_priority_component_properties[] =
{
    {
        { 0x000E000B, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_bump_active_transfer_priority_component, c_active_transfer_data_component *, &c_bump_active_transfer_priority_component::get_data>,
        cui_set_scalar_property_by_value<c_bump_active_transfer_priority_component, c_active_transfer_data_component *, &c_bump_active_transfer_priority_component::set_data>
    },
    {
        { 0x000E034B, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_bump_active_transfer_priority_component, long, &c_bump_active_transfer_priority_component::get_item_index>,
        cui_set_scalar_property_by_value<c_bump_active_transfer_priority_component, long, &c_bump_active_transfer_priority_component::set_item_index>
    }
};

s_cui_component_description const c_cui_class_component_description<c_bump_active_transfer_priority_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_bump_active_transfer_priority_component_type_name,
    k_bump_active_transfer_priority_component_category,
    cui_component_create<c_bump_active_transfer_priority_component>,
    cui_component_clone<c_bump_active_transfer_priority_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_bump_active_transfer_priority_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_bump_active_transfer_priority_component_properties,
    sizeof(g_bump_active_transfer_priority_component_properties) / sizeof(g_bump_active_transfer_priority_component_properties[0]));

/* ---------- public code */

c_bump_active_transfer_priority_component::c_bump_active_transfer_priority_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_bump_active_transfer_priority_component>::get(),
        c_cui_class_property_table<c_bump_active_transfer_priority_component>::get_instance()),
    m_data(NULL),
    m_item_index(-1),
    m_priority(0)
{
}

c_bump_active_transfer_priority_component::c_bump_active_transfer_priority_component(
    c_bump_active_transfer_priority_component const & other) :
    c_event_handler_component(other),
    m_data(other.m_data),
    m_item_index(other.m_item_index),
    m_priority(other.m_priority)
{
}

/* ---------- private code */

void c_bump_active_transfer_priority_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (m_data != NULL && m_item_index >= 0 && m_item_index < m_data->get_item_count())
    {
        c_online_file_transfer transfer = m_data->get_item(m_item_index);
        if (transfer.is_valid())
        {
            c_online_file_transfer_tracker * tracker = online_file_transfer_tracker_get();
            if (tracker != NULL)
            {
                m_priority = int_max(m_priority, tracker->get_max_priority()) + 1;
                transfer.set_priority(m_priority);
                tracker->enqueue_update(transfer);
                generate_event(_event_message, "cui:bump_active_transfer_priority: bumping transer priority to %d", m_priority);
            }
            else
            {
                generate_event(_event_error, "cui:bump_active_transfer_priority: tracker unavailable; could not bump priority");
            }
        }
        else
        {
            generate_event(_event_warning, "cui:bump_active_transfer_priority: transfer invalid; ignoring");
        }
    }
}
