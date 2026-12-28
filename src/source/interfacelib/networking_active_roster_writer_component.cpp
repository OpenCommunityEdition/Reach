/* ---------- headers */

#include "interfacelib\networking_active_roster_writer_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_networking_active_roster_writer_component_type_name = 0x001000CD,
    k_networking_active_roster_writer_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_networking_active_roster_writer_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 1, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_networking_active_roster_writer_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_networking_active_roster_writer_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_networking_active_roster_writer_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_networking_active_roster_writer_component::set_controller_index>
    },
    {
        { 0x000E0440, _cui_property_type_long, 1, &g_network_active_roster_mode_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_networking_active_roster_writer_component,
            c_enum<e_network_active_roster_mode, char, _network_active_roster_mode_none, k_network_active_roster_mode_count>,
            &c_networking_active_roster_writer_component::get_roster_mode>,
        cui_set_scalar_property_by_value<
            c_networking_active_roster_writer_component,
            c_enum<e_network_active_roster_mode, char, _network_active_roster_mode_none, k_network_active_roster_mode_count>,
            &c_networking_active_roster_writer_component::set_roster_mode>
    },
};

s_cui_component_description const c_cui_class_component_description<c_networking_active_roster_writer_component>::g_instance =
{
    0,
    k_networking_active_roster_writer_component_type_name,
    k_networking_active_roster_writer_component_category,
    &cui_component_create<c_networking_active_roster_writer_component>,
    &cui_component_clone<c_networking_active_roster_writer_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_networking_active_roster_writer_component>::g_instance(
    g_networking_active_roster_writer_component_properties,
    sizeof(g_networking_active_roster_writer_component_properties) / sizeof(g_networking_active_roster_writer_component_properties[0]));

/* ---------- public code */

c_networking_active_roster_writer_component::c_networking_active_roster_writer_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_networking_active_roster_writer_component>::get(),
        c_cui_class_property_table<c_networking_active_roster_writer_component>::get_instance()),
    m_active_controller_index(k_no_controller),
    m_controller_index(k_no_controller),
    m_active_roster_mode(_network_active_roster_mode_none),
    m_roster_mode(_network_active_roster_mode_none)
{
    network_active_roster_get_mode(&m_controller_index, &m_roster_mode);
    m_active_controller_index = m_controller_index;
    m_active_roster_mode = m_roster_mode;
}

c_networking_active_roster_writer_component::c_networking_active_roster_writer_component(c_networking_active_roster_writer_component const & other) :
    c_cui_object_component(other),
    m_active_controller_index(other.m_active_controller_index),
    m_controller_index(other.m_controller_index),
    m_active_roster_mode(other.m_active_roster_mode),
    m_roster_mode(other.m_roster_mode)
{
}

/* ---------- private code */

void c_networking_active_roster_writer_component::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running &&
        (m_controller_index != m_active_controller_index || m_roster_mode != m_active_roster_mode) &&
        network_active_roster_set_mode(m_controller_index, m_roster_mode))
    {
        m_active_controller_index = m_controller_index;
        m_active_roster_mode = m_roster_mode;
    }
}
