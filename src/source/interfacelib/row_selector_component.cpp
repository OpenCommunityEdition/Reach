/* ---------- headers */

#include "interfacelib\row_selector_component.h"

#include "interfacelib\cui_property_description.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_row_selector_component_type_name = 0x00100118,
    k_row_selector_component_category = 9,
    k_row_selector_property_row_index = 0x000E0550,
    k_row_selector_property_component = 0x000E0111,
};

enum e_row_selector_property_flags
{
    _row_selector_property_flag_input = 0,
    _row_selector_property_flag_array = 4,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_row_selector_component_properties[] =
{
    {
        { k_row_selector_property_row_index, _cui_property_type_long, (1 << _row_selector_property_flag_input), NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_row_selector_component, long, &c_row_selector_component::get_row_index>,
        cui_set_scalar_property_by_value<c_row_selector_component, long, &c_row_selector_component::set_row_index>,
    },
    {
        { k_row_selector_property_component, _cui_property_type_component_ptr, (1 << _row_selector_property_flag_input), NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_row_selector_component, c_cui_component *, &c_row_selector_component::get_component>,
        cui_set_scalar_property_by_value<c_row_selector_component, c_cui_component *, &c_row_selector_component::set_component>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_row_selector_component>::g_instance =
{
    NULL,
    k_row_selector_component_type_name,
    k_row_selector_component_category,
    &cui_component_create<c_row_selector_component>,
    &cui_component_clone<c_row_selector_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_row_selector_component>::g_instance(
    g_row_selector_component_properties,
    sizeof(g_row_selector_component_properties) / sizeof(g_row_selector_component_properties[0]));

/* ---------- public code */

c_row_selector_component::c_row_selector_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_row_selector_component>::get(),
        c_cui_class_property_table<c_row_selector_component>::get_instance()),
    m_row_index(0),
    m_component(NULL)
{
}

c_row_selector_component::c_row_selector_component(c_row_selector_component const & other) :
    c_cui_object_component(other),
    m_row_index(other.m_row_index),
    m_component(other.m_component)
{
}

long c_row_selector_component::get_row_index(void) const
{
    return m_row_index;
}

void c_row_selector_component::set_row_index(long row_index)
{
    m_row_index = row_index;
}

c_cui_component * c_row_selector_component::get_component(void) const
{
    return m_component;
}

void c_row_selector_component::set_component(c_cui_component * component)
{
    m_component = component;
}

/* ---------- private code */

long c_row_selector_component::do_get_property_count(void) const
{
    long base_count = c_cui_object_component::do_get_property_count();
    long component_count = (m_component != NULL) ? m_component->get_property_count() : 0;
    return base_count + component_count;
}

long c_row_selector_component::do_get_property_index(long property_id) const
{
    long property_index = c_cui_object_component::do_get_property_index(property_id);
    if (property_index == NONE && m_component != NULL)
    {
        property_index = m_component->get_property_index(property_id);
        if (property_index != NONE)
        {
            property_index += c_cui_object_component::do_get_property_count();
        }
    }
    return property_index;
}

bool c_row_selector_component::do_get_property_description(
    long property_index,
    s_cui_property_description * description) const
{
    bool success = false;
    long base_count = c_cui_object_component::do_get_property_count();
    if (property_index < base_count)
    {
        success = c_cui_object_component::do_get_property_description(property_index, description);
    }
    else if (m_component != NULL &&
        m_component->get_property_description(property_index - base_count, description))
    {
        reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description)->flags &= ~(1 << _row_selector_property_flag_input);
        reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description)->flags &= ~(1 << _row_selector_property_flag_array);
        success = true;
    }
    return success;
}

long c_row_selector_component::do_get_property_element_count(long property_index) const
{
    long base_count;
    long element_count = 0;
    base_count = c_cui_object_component::do_get_property_count();
    if (property_index < base_count)
    {
        element_count = c_cui_object_component::do_get_property_element_count(property_index);
    }
    else if (m_component != NULL)
    {
        long component_element_count = m_component->get_property_element_count(property_index - base_count);
        element_count = (m_row_index >= 0 && m_row_index < component_element_count) ? 1 : 0;
    }
    return element_count;
}

bool c_row_selector_component::do_get_property(
    long property_index,
    long element_index,
    s_cui_property_value * value) const
{
    bool success = false;
    long base_count = c_cui_object_component::do_get_property_count();
    if (property_index < base_count)
    {
        success = c_cui_object_component::do_get_property(property_index, element_index, value);
    }
    else if (m_component != NULL)
    {
        long component_element_count = m_component->get_property_element_count(property_index - base_count);
        if (m_row_index >= 0 && m_row_index < component_element_count)
        {
            success = m_component->get_property_element(property_index - base_count, m_row_index, value);
        }
    }
    return success;
}

bool c_row_selector_component::do_set_property(
    long property_index,
    long element_index,
    s_cui_property_value const * value)
{
    bool success = false;
    long base_count = c_cui_object_component::do_get_property_count();
    if (property_index < base_count)
    {
        success = c_cui_object_component::do_set_property(property_index, element_index, value);
    }
    return success;
}
