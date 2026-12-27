/* ---------- headers */

#include "interfacelib\gate_component.h"
#include "interfacelib\cui_bool_property.h"
#include "interfacelib\cui_property_description.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

enum
{
    k_gate_component_type_name = 0x0010008F,
    k_gate_component_category = 13,
    k_gate_property_component = 0x000E0111,
    k_gate_property_open = 0x000E046F,
};

enum e_gate_property_flags
{
    _gate_property_flag_input = 0,
    _gate_property_flag_output = 1,
};

/* ---------- definitions */

struct s_gate_property_description_layout
{
    long name;
    e_cui_property_type type;
    unsigned long flags;
    void * enum_table;
};

/* ---------- prototypes */

extern bool cui_property_value_get(s_cui_property_value const * property_value, c_cui_component ** out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, c_cui_component * value);

/* ---------- globals */

static s_cui_object_property_table_entry g_gate_component_properties[] =
{
    {
        { k_gate_property_component, _cui_property_type_component_ptr, (1 << _gate_property_flag_input), NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_gate_component, c_cui_component *, &c_gate_component::get_component>,
        cui_set_scalar_property_by_value<c_gate_component, c_cui_component *, &c_gate_component::set_component>
    },
    {
        { k_gate_property_open, _cui_property_type_bool, (1 << _gate_property_flag_input) | (1 << _gate_property_flag_output), NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_gate_component, bool, &c_gate_component::is_open>,
        cui_set_scalar_property_by_value<c_gate_component, bool, &c_gate_component::set_open>
    }
};

s_cui_component_description const c_cui_class_component_description<c_gate_component>::g_instance =
{
    NULL,
    k_gate_component_type_name,
    k_gate_component_category,
    cui_component_create<c_gate_component>,
    cui_component_clone<c_gate_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_gate_component>::g_instance(
    g_gate_component_properties,
    sizeof(g_gate_component_properties) / sizeof(g_gate_component_properties[0]));

/* ---------- public code */

c_gate_component::c_gate_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_gate_component>::get(),
        c_cui_class_property_table<c_gate_component>::get_instance()),
    m_component(NULL),
    m_open(false)
{
}

/* ---------- private code */

c_gate_component::c_gate_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table),
    m_component(NULL),
    m_open(false)
{
}

long c_gate_component::do_get_property_count(void) const
{
    long child_property_count;
    if (m_component != NULL)
    {
        child_property_count = m_component->get_property_count();
    }
    else
    {
        child_property_count = 0;
    }
    return c_cui_object_component::do_get_property_count() + child_property_count;
}

long c_gate_component::do_get_property_index(long name) const
{
    long index = c_cui_object_component::do_get_property_index(name);
    if (index == NONE && m_component != NULL)
    {
        index = m_component->get_property_index(name);
        if (index != NONE)
        {
            index += c_cui_object_component::do_get_property_count();
        }
    }
    return index;
}

bool c_gate_component::do_get_property_description(
    long index,
    s_cui_property_description * description) const
{
    long base_property_count = c_cui_object_component::do_get_property_count();
    bool success = false;
    if (index < base_property_count)
    {
        success = c_cui_object_component::do_get_property_description(index, description);
    }
    else if (m_component != NULL && m_component->get_property_description(index - base_property_count, description))
    {
        reinterpret_cast<s_gate_property_description_layout *>(description)->flags &= ~(1u << _gate_property_flag_input);
        success = true;
    }
    return success;
}

long c_gate_component::do_get_property_element_count(long index) const
{
    long base_property_count = c_cui_object_component::do_get_property_count();
    long element_count = 0;
    if (index < base_property_count)
    {
        element_count = c_cui_object_component::do_get_property_element_count(index);
    }
    else if (m_component != NULL)
    {
        element_count = m_component->get_property_element_count(index - base_property_count);
    }
    return element_count;
}

bool c_gate_component::do_get_property(
    long index,
    long element_index,
    s_cui_property_value * value) const
{
    long base_property_count = c_cui_object_component::do_get_property_count();
    bool success = false;
    if (index < base_property_count)
    {
        success = c_cui_object_component::do_get_property(index, element_index, value);
    }
    else if (m_component != NULL && m_open)
    {
        success = m_component->get_property_element(index - base_property_count, element_index, value);
    }
    return success;
}

bool c_gate_component::do_set_property(
    long index,
    long element_index,
    s_cui_property_value const * value)
{
    long base_property_count = c_cui_object_component::do_get_property_count();
    bool success = false;
    if (index < base_property_count)
    {
        success = c_cui_object_component::do_set_property(index, element_index, value);
    }
    return success;
}
