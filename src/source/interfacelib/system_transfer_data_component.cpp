/* ---------- headers */

#include "omaha\interface\components\system_transfer_data_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\online\files\online_file_transfer_manager.h"
#include "omaha\networking\online\files\online_file_transfer_tracker.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template c_cui_component * cui_component_create<c_system_transfer_data_component>(void);
template c_cui_component * cui_component_clone<c_system_transfer_data_component>(c_cui_component const *);

template bool cui_get_scalar_property_by_return_value<
    c_system_transfer_data_component,
    long,
    &c_system_transfer_data_component::get_count>(void const *, long, s_cui_property_value *);

template bool cui_try_get_scalar_property_by_out_pointer<
    c_system_transfer_data_component,
    c_system_transfer_data_component::t_transfer_type_enum,
    &c_system_transfer_data_component::get_type>(void const *, long, s_cui_property_value *);

template bool cui_try_get_scalar_property_by_out_pointer<
    c_system_transfer_data_component,
    c_system_transfer_data_component::t_transfer_status_enum,
    &c_system_transfer_data_component::get_status>(void const *, long, s_cui_property_value *);

template bool cui_try_get_scalar_property_by_out_pointer<
    c_system_transfer_data_component,
    long,
    &c_system_transfer_data_component::get_progress>(void const *, long, s_cui_property_value *);

static s_cui_object_property_table_entry g_system_transfer_data_component_properties[] =
{
    {
        { 0x000E018D, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_system_transfer_data_component,
            long,
            &c_system_transfer_data_component::get_count>,
        0
    },
    {
        { 0x000E065D, _cui_property_type_long, 2, &g_online_file_transfer_type_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<
            c_system_transfer_data_component,
            c_system_transfer_data_component::t_transfer_type_enum,
            &c_system_transfer_data_component::get_type>,
        0
    },
    {
        { 0x000E0609, _cui_property_type_long, 2, &g_online_file_transfer_status_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<
            c_system_transfer_data_component,
            c_system_transfer_data_component::t_transfer_status_enum,
            &c_system_transfer_data_component::get_status>,
        0
    },
    {
        { 0x000E051E, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<
            c_system_transfer_data_component,
            long,
            &c_system_transfer_data_component::get_progress>,
        0
    }
};

c_cui_object_property_table c_cui_class_property_table<c_system_transfer_data_component>::g_instance(
    g_system_transfer_data_component_properties,
    sizeof(g_system_transfer_data_component_properties) / sizeof(g_system_transfer_data_component_properties[0]));

/* ---------- public code */

c_system_transfer_data_component::c_system_transfer_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_system_transfer_data_component>::get(),
        c_cui_class_property_table<c_system_transfer_data_component>::get_instance()),
    m_count(0),
    m_transfer()
{
}

c_system_transfer_data_component::c_system_transfer_data_component(c_system_transfer_data_component const & other) :
    c_cui_object_component(other),
    m_count(other.m_count),
    m_transfer(other.m_transfer)
{
}

/* ---------- private code */

void c_system_transfer_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    c_online_file_transfer_tracker * tracker = online_file_transfer_tracker_get();
    c_online_file_transfer const * transfer = online_file_transfer_manager_get_transfer();

    m_count = tracker ? tracker->get_system_transfer_count() : 0;
    if (transfer && transfer->is_valid())
    {
        m_transfer = *transfer;
    }
}
