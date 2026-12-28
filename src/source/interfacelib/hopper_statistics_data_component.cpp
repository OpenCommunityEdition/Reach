/* ---------- headers */

#include "interfacelib\hopper_statistics_data_component.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\networking\session\network_session_parameters.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_hopper_statistics_data_component_properties[] =
{
    {
        { 0x000E02CD, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_statistics_data_component, unsigned short, &c_hopper_statistics_data_component::get_hopper_id>,
        0,
    },
    {
        { 0x000E064A, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_hopper_statistics_data_component, long, &c_hopper_statistics_data_component::get_total_population>,
        0,
    },
    {
        { 0x000E02D1, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_hopper_statistics_data_component, long, &c_hopper_statistics_data_component::get_hopper_population>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_hopper_statistics_data_component>::g_instance(
    g_hopper_statistics_data_component_properties,
    NUMBEROF(g_hopper_statistics_data_component_properties));

s_cui_component_description const c_cui_class_component_description<c_hopper_statistics_data_component>::g_instance =
{
    0,
    0x00100095,
    9,
    &cui_component_create<c_hopper_statistics_data_component>,
    &cui_component_clone<c_hopper_statistics_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_hopper_statistics_data_component::c_hopper_statistics_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_hopper_statistics_data_component>::get(),
        c_cui_class_property_table<c_hopper_statistics_data_component>::get_instance()),
    m_hopper_id(0xFFFF)
{
    // Retail passes 4 bytes here (matches sizeof(&m_hopper_statistics) / sizeof(long) on 32-bit PPC).
    memset(&m_hopper_statistics, 0, sizeof(&m_hopper_statistics));
}

unsigned short c_hopper_statistics_data_component::get_hopper_id(void) const
{
    return m_hopper_id;
}

bool c_hopper_statistics_data_component::get_total_population(long * total_population) const
{
    bool valid = false;
    if (m_hopper_id != 0xFFFF)
    {
        *total_population = m_hopper_statistics.total_population;
        valid = true;
    }
    return valid;
}

bool c_hopper_statistics_data_component::get_hopper_population(long * hopper_population) const
{
    bool valid = false;
    if (m_hopper_id != 0xFFFF)
    {
        *hopper_population = m_hopper_statistics.hopper_population;
        valid = true;
    }
    return valid;
}

/* ---------- private code */

void c_hopper_statistics_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        unsigned short hopper_id = user_interface_matchmaking_get_hopper();
        if (hopper_id != 0xFFFF)
        {
            if (user_interface_squad_get_current_hopper_statistics(&m_hopper_statistics))
            {
                m_hopper_id = hopper_id;
            }
        }
    }
}
