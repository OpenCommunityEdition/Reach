/* ---------- headers */

#include "interfacelib\cui_bool_property.h"
#include "interfacelib\binary_switch_component.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

enum
{
    k_binary_switch_component_type_name = 0x00100011,
    k_binary_switch_component_category = 13,
    k_binary_switch_property_initial_value = 0x000E02F4,
    k_binary_switch_property_value = 0x000E0677
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_binary_switch_component_properties[] =
{
    {
        { k_binary_switch_property_initial_value, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_binary_switch_component, bool, &c_binary_switch_component::get_initial_value>,
        cui_set_scalar_property_by_value<c_binary_switch_component, bool, &c_binary_switch_component::set_initial_value>
    },
    {
        { k_binary_switch_property_value, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_binary_switch_component, bool, &c_binary_switch_component::get_value>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_binary_switch_component>::g_instance =
{
    NULL,
    k_binary_switch_component_type_name,
    k_binary_switch_component_category,
    cui_component_create<c_binary_switch_component>,
    cui_component_clone<c_binary_switch_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_binary_switch_component>::g_instance(
    g_binary_switch_component_properties,
    sizeof(g_binary_switch_component_properties) / sizeof(g_binary_switch_component_properties[0]));

/* ---------- public code */

c_binary_switch_component::c_binary_switch_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_binary_switch_component>::get(),
        c_cui_class_property_table<c_binary_switch_component>::get_instance()),
    m_initial_value_set(false),
    m_initial_value(false),
    m_value(false)
{
}

c_binary_switch_component::c_binary_switch_component(c_binary_switch_component const & other) :
    c_cui_object_component(other),
    m_initial_value_set(other.m_initial_value_set),
    m_initial_value(other.m_initial_value),
    m_value(other.m_value)
{
}

bool c_binary_switch_component::get_initial_value(void) const
{
    return m_initial_value;
}

void c_binary_switch_component::set_initial_value(bool initial_value)
{
    if (!m_initial_value_set)
    {
        m_initial_value_set = true;
        m_initial_value = initial_value;
        m_value = initial_value;
    }
}

bool c_binary_switch_component::get_value(void) const
{
    return m_value;
}

/* ---------- private code */

void c_binary_switch_component::do_initialize(c_cui_update_context * update_context)
{
    c_cui_component::do_initialize(update_context);
}
