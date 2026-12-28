/* ---------- headers */

#include "interfacelib\networking_active_roster_reader_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_networking_active_roster_reader_component_type_name = 0x001000CC,
    k_networking_active_roster_reader_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_network_active_roster_incoming_join_state_enum_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
};

static c_cui_long_property_enum_table g_network_active_roster_incoming_join_state_enum_table(
    g_network_active_roster_incoming_join_state_enum_entries,
    sizeof(g_network_active_roster_incoming_join_state_enum_entries) / sizeof(g_network_active_roster_incoming_join_state_enum_entries[0]));

static c_cui_long_property_enum_table::s_entry const g_network_active_roster_incoming_join_failure_type_enum_entries[] =
{
    { 0, -1 },
    { 4, -1 },
};

static c_cui_long_property_enum_table g_network_active_roster_incoming_join_failure_type_enum_table(
    g_network_active_roster_incoming_join_failure_type_enum_entries,
    sizeof(g_network_active_roster_incoming_join_failure_type_enum_entries) / sizeof(g_network_active_roster_incoming_join_failure_type_enum_entries[0]));

static c_cui_long_property_enum_table::s_entry const g_network_active_roster_outgoing_join_state_enum_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
};

static c_cui_long_property_enum_table g_network_active_roster_outgoing_join_state_enum_table(
    g_network_active_roster_outgoing_join_state_enum_entries,
    sizeof(g_network_active_roster_outgoing_join_state_enum_entries) / sizeof(g_network_active_roster_outgoing_join_state_enum_entries[0]));

static c_cui_long_property_enum_table::s_entry const g_network_active_roster_outgoing_join_failure_type_enum_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
};

static c_cui_long_property_enum_table g_network_active_roster_outgoing_join_failure_type_enum_table(
    g_network_active_roster_outgoing_join_failure_type_enum_entries,
    sizeof(g_network_active_roster_outgoing_join_failure_type_enum_entries) / sizeof(g_network_active_roster_outgoing_join_failure_type_enum_entries[0]));

static s_cui_object_property_table_entry g_networking_active_roster_reader_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 2, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_networking_active_roster_reader_component,
            c_networking_active_roster_reader_component::t_controller_index_enum,
            &c_networking_active_roster_reader_component::get_controller_index>,
        0
    },
    {
        { 0x000E0440, _cui_property_type_long, 2, &g_network_active_roster_mode_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_networking_active_roster_reader_component,
            c_networking_active_roster_reader_component::t_roster_mode_enum,
            &c_networking_active_roster_reader_component::get_roster_mode>,
        0
    },
    {
        { 0x000E02DF, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_networking_active_roster_reader_component,
            bool,
            &c_networking_active_roster_reader_component::is_incoming_join_in_progress>,
        0
    },
    {
        { 0x000E02E0, _cui_property_type_long, 2, &g_network_active_roster_incoming_join_state_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<
            c_networking_active_roster_reader_component,
            c_networking_active_roster_reader_component::t_incoming_join_state_enum,
            &c_networking_active_roster_reader_component::get_incoming_join_state>,
        0
    },
    {
        { 0x000E02E1, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<
            c_networking_active_roster_reader_component,
            long,
            &c_networking_active_roster_reader_component::get_incoming_join_wait_seconds>,
        0
    },
    {
        { 0x000E02DE, _cui_property_type_long, 2, &g_network_active_roster_incoming_join_failure_type_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<
            c_networking_active_roster_reader_component,
            c_networking_active_roster_reader_component::t_incoming_join_failure_type_enum,
            &c_networking_active_roster_reader_component::get_incoming_join_failure_type>,
        0
    },
    {
        { 0x000E0478, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_networking_active_roster_reader_component,
            bool,
            &c_networking_active_roster_reader_component::is_outgoing_join_in_progress>,
        0
    },
    {
        { 0x000E0479, _cui_property_type_long, 2, &g_network_active_roster_outgoing_join_state_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<
            c_networking_active_roster_reader_component,
            c_networking_active_roster_reader_component::t_outgoing_join_state_enum,
            &c_networking_active_roster_reader_component::get_outgoing_join_state>,
        0
    },
    {
        { 0x000E0477, _cui_property_type_long, 2, &g_network_active_roster_outgoing_join_failure_type_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<
            c_networking_active_roster_reader_component,
            c_networking_active_roster_reader_component::t_outgoing_join_failure_type_enum,
            &c_networking_active_roster_reader_component::get_outgoing_join_failure_type>,
        0
    },
};

s_cui_component_description const c_cui_class_component_description<c_networking_active_roster_reader_component>::g_instance =
{
    0,
    k_networking_active_roster_reader_component_type_name,
    k_networking_active_roster_reader_component_category,
    &cui_component_create<c_networking_active_roster_reader_component>,
    &cui_component_clone<c_networking_active_roster_reader_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_networking_active_roster_reader_component>::g_instance(
    g_networking_active_roster_reader_component_properties,
    sizeof(g_networking_active_roster_reader_component_properties) / sizeof(g_networking_active_roster_reader_component_properties[0]));

/* ---------- public code */

c_networking_active_roster_reader_component::c_networking_active_roster_reader_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_networking_active_roster_reader_component>::get(),
        c_cui_class_property_table<c_networking_active_roster_reader_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_roster_mode(_network_active_roster_mode_none),
    m_incoming_join_data(),
    m_outgoing_join_data()
{
}

c_networking_active_roster_reader_component::c_networking_active_roster_reader_component(c_networking_active_roster_reader_component const & other) :
    c_cui_object_component(other),
    m_controller_index(other.m_controller_index),
    m_roster_mode(other.m_roster_mode),
    m_incoming_join_data(other.m_incoming_join_data),
    m_incoming_join_in_progress(other.m_incoming_join_in_progress),
    m_outgoing_join_data(other.m_outgoing_join_data),
    m_outgoing_join_in_progress(other.m_outgoing_join_in_progress)
{
}

/* ---------- private code */

void c_networking_active_roster_reader_component::do_update(c_cui_update_context * update_context)
{
    if (!network_active_roster_get_mode(&m_controller_index, &m_roster_mode))
    {
        m_controller_index = k_no_controller;
        m_roster_mode = _network_active_roster_mode_none;
    }
    m_incoming_join_in_progress = network_active_roster_incoming_join_in_progress(&m_incoming_join_data);
    e_network_active_roster_outgoing_join_update_type update_type;
    m_outgoing_join_in_progress = network_active_roster_outgoing_join_in_progress(&m_outgoing_join_data, &update_type);
}
