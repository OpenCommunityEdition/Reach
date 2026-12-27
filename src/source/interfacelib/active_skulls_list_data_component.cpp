/* ---------- headers */

#include "interfacelib\active_skulls_list_data_component.h"

#include "omaha\game\game.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_cui_component_type_active_skulls_list_data = 0x00100005,
    k_cui_component_category_data = 9,
    k_cui_property_active_skulls_count = 0x000E000A,
    k_cui_property_active_skulls_index = 0x000E0009,
    k_cui_property_flag_read_only = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_active_skulls_list_data_properties[] =
{
    {
        { k_cui_property_active_skulls_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_active_skulls_list_data_component,
            long,
            &c_active_skulls_list_data_component::get_active_skulls_count>,
        NULL,
    },
    {
        { k_cui_property_active_skulls_index, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<
            c_active_skulls_list_data_component,
            &c_active_skulls_list_data_component::get_active_skulls_count>,
        cui_get_array_property_element_by_return_value<
            c_active_skulls_list_data_component,
            long,
            &c_active_skulls_list_data_component::get_active_skulls_count,
            &c_active_skulls_list_data_component::get_active_skulls_index>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_active_skulls_list_data_component>::g_instance(
    g_active_skulls_list_data_properties,
    sizeof(g_active_skulls_list_data_properties) / sizeof(g_active_skulls_list_data_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_active_skulls_list_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_active_skulls_list_data,
    k_cui_component_category_data,
    &cui_component_create<c_active_skulls_list_data_component>,
    &cui_component_clone<c_active_skulls_list_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_active_skulls_list_data_component::c_active_skulls_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_active_skulls_list_data_component>::get(),
        c_cui_class_property_table<c_active_skulls_list_data_component>::get_instance()),
    m_active_skulls()
{
}

c_active_skulls_list_data_component::c_active_skulls_list_data_component(
    c_active_skulls_list_data_component const & other) :
    c_cui_object_component(other),
    m_active_skulls(other.m_active_skulls)
{
}

long c_active_skulls_list_data_component::get_active_skulls_count(void) const
{
    return m_active_skulls.count();
}

long c_active_skulls_list_data_component::get_active_skulls_index(long index) const
{
    return m_active_skulls[index];
}

void c_active_skulls_list_data_component::do_update(c_cui_update_context * context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_flags<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls = game_get_active_skulls();
        m_active_skulls.clear();

        for (long skull_index = 0; skull_index < k_game_skulls_count; skull_index++)
        {
            if (active_skulls.test(static_cast<e_game_skulls>(skull_index)))
            {
                long & skull_element = m_active_skulls.add_element();
                skull_element = skull_index;
            }
        }
    }
}

/* ---------- private code */
