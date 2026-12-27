/* ---------- headers */

#include "interfacelib\decision_maker_component.h"

#include "interfacelib\cui_bool_property.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_decision_maker_component_type_name = 0x00100037,
    k_decision_maker_component_category = 13,
    k_decision_maker_property_property_type = 0x000E052E,
    k_decision_maker_property_if = 0x000E02D9,
    k_decision_maker_property_then = 0x000E0637,
    k_decision_maker_property_else = 0x000E01F7,
    k_decision_maker_property_result = 0x000E0544
};

enum e_decision_maker_dynamic_property
{
    _decision_maker_dynamic_property_then = 0,
    _decision_maker_dynamic_property_else,
    _decision_maker_dynamic_property_result,
    k_decision_maker_dynamic_property_count
};

enum e_cui_property_flags
{
    _cui_property_flag_input = 0,
    _cui_property_flag_output = 1
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long const c_decision_maker_component::k_dynamic_property_count = k_decision_maker_dynamic_property_count;

static s_cui_object_property_table_entry g_decision_maker_component_properties[] =
{
    {
        {
            k_decision_maker_property_property_type,
            _cui_property_type_long,
            (1 << _cui_property_flag_input) | (1 << _cui_property_flag_output),
            &g_property_type_enum_table
        },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_decision_maker_component,
            c_enum<e_cui_property_type, short, -1, k_cui_property_type_count>,
            &c_decision_maker_component::get_property_type>,
        cui_set_scalar_property_by_value<
            c_decision_maker_component,
            c_enum<e_cui_property_type, short, -1, k_cui_property_type_count>,
            &c_decision_maker_component::set_property_type>
    },
    {
        {
            k_decision_maker_property_if,
            _cui_property_type_bool,
            (1 << _cui_property_flag_input) | (1 << _cui_property_flag_output),
            NULL
        },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_decision_maker_component,
            bool,
            &c_decision_maker_component::get_if>,
        cui_set_scalar_property_by_value<
            c_decision_maker_component,
            bool,
            &c_decision_maker_component::set_if>
    }
};

s_cui_component_description const c_cui_class_component_description<c_decision_maker_component>::g_instance =
{
    NULL,
    k_decision_maker_component_type_name,
    k_decision_maker_component_category,
    cui_component_create<c_decision_maker_component>,
    cui_component_clone<c_decision_maker_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_decision_maker_component>::g_instance(
    g_decision_maker_component_properties,
    sizeof(g_decision_maker_component_properties) / sizeof(g_decision_maker_component_properties[0]));

/* ---------- public code */

c_decision_maker_component::c_decision_maker_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_decision_maker_component>::get(),
        c_cui_class_property_table<c_decision_maker_component>::get_instance()),
    m_property_type(static_cast<e_cui_property_type>(NONE)),
    m_if(false)
{
    memset(&m_then_value, 0, sizeof(m_then_value));
    m_then_value.type = static_cast<e_cui_property_type>(NONE);
    memset(&m_else_value, 0, sizeof(m_else_value));
    m_else_value.type = static_cast<e_cui_property_type>(NONE);
}

c_decision_maker_component::c_decision_maker_component(c_decision_maker_component const & other) :
    c_cui_object_component(other),
    m_property_type(other.m_property_type),
    m_if(other.m_if),
    m_then_value(other.m_then_value),
    m_else_value(other.m_else_value)
{
}

c_enum<e_cui_property_type, short, -1, k_cui_property_type_count> c_decision_maker_component::get_property_type(void) const
{
    return m_property_type;
}

void c_decision_maker_component::set_property_type(c_enum<e_cui_property_type, short, -1, k_cui_property_type_count> property_type)
{
    if (property_type != m_property_type)
    {
        if (property_type == _cui_property_type_tag_reference)
        {
            cui_tag_reference_initialize(&m_then_value.tag_reference_value);
            cui_tag_reference_initialize(&m_else_value.tag_reference_value);
        }
        else
        {
            memset(&m_then_value, 0, sizeof(m_then_value));
            memset(&m_else_value, 0, sizeof(m_else_value));
        }

        m_then_value.type = property_type;
        m_else_value.type = property_type;
        m_property_type = property_type;
    }
}

bool c_decision_maker_component::get_if(void) const
{
    return m_if;
}

void c_decision_maker_component::set_if(bool value)
{
    m_if = value;
}

/* ---------- private code */

long c_decision_maker_component::do_get_property_count(void) const
{
    long base_count = c_cui_object_component::do_get_property_count();
    return (m_property_type >= 0 && m_property_type < k_cui_property_type_count)
        ? base_count + k_dynamic_property_count
        : base_count;
}

long c_decision_maker_component::do_get_property_index(long name) const
{
    long index = c_cui_object_component::do_get_property_index(name);
    if (index == NONE && m_property_type >= 0 && m_property_type < k_cui_property_type_count)
    {
        long base_count = c_cui_object_component::do_get_property_count();
        switch (name)
        {
        case k_decision_maker_property_then:
            index = base_count + _decision_maker_dynamic_property_then;
            break;
        case k_decision_maker_property_else:
            index = base_count + _decision_maker_dynamic_property_else;
            break;
        case k_decision_maker_property_result:
            index = base_count + _decision_maker_dynamic_property_result;
            break;
        }
    }
    return index;
}

bool c_decision_maker_component::do_get_property_description(
    long index,
    s_cui_property_description * description) const
{
    long base_property_count = c_cui_object_component::do_get_property_count();
    bool success = false;
    if (index < base_property_count)
    {
        success = c_cui_object_component::do_get_property_description(index, description);
    }
    else if (m_property_type >= 0 && m_property_type < k_cui_property_type_count)
    {
        long dynamic_index = index - base_property_count;
        if (dynamic_index >= 0 && dynamic_index < k_dynamic_property_count)
        {
            memset(description, 0, sizeof(s_cui_object_property_table_entry::s_description));
            reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description)->type = m_property_type;
            switch (dynamic_index)
            {
            case _decision_maker_dynamic_property_then:
                reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description)->name = k_decision_maker_property_then;
                reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description)->flags = (1 << _cui_property_flag_input) | (1 << _cui_property_flag_output);
                break;
            case _decision_maker_dynamic_property_else:
                reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description)->name = k_decision_maker_property_else;
                reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description)->flags = (1 << _cui_property_flag_input) | (1 << _cui_property_flag_output);
                break;
            case _decision_maker_dynamic_property_result:
                reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description)->name = k_decision_maker_property_result;
                reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description)->flags = (1 << _cui_property_flag_output);
                break;
            }
            success = true;
        }
    }
    return success;
}

long c_decision_maker_component::do_get_property_element_count(long index) const
{
    long base_property_count = c_cui_object_component::do_get_property_count();
    long element_count = 0;
    if (index < base_property_count)
    {
        element_count = c_cui_object_component::do_get_property_element_count(index);
    }
    else if (m_property_type >= 0 && m_property_type < k_cui_property_type_count)
    {
        long dynamic_index = index - base_property_count;
        if (dynamic_index >= 0 && dynamic_index < k_dynamic_property_count)
        {
            element_count = 1;
        }
    }
    return element_count;
}

bool c_decision_maker_component::do_get_property(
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
    else if (m_property_type >= 0 && m_property_type < k_cui_property_type_count)
    {
        long dynamic_index = index - base_property_count;
        if (dynamic_index >= 0 && dynamic_index < k_dynamic_property_count && element_index == 0)
        {
            switch (dynamic_index)
            {
            case _decision_maker_dynamic_property_then:
                *value = m_then_value;
                break;
            case _decision_maker_dynamic_property_else:
                *value = m_else_value;
                break;
            case _decision_maker_dynamic_property_result:
                {
                    s_cui_property_value const * selected_value = m_if ? &m_then_value : &m_else_value;
                    *value = *selected_value;
                }
                break;
            }
            success = true;
        }
    }
    return success;
}

bool c_decision_maker_component::do_set_property(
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
    else if (value->type == m_property_type)
    {
        long dynamic_index = index - base_property_count;
        if (dynamic_index >= 0 && dynamic_index < k_dynamic_property_count && element_index == 0)
        {
            switch (dynamic_index)
            {
            case _decision_maker_dynamic_property_then:
                m_then_value = *value;
                break;
            case _decision_maker_dynamic_property_else:
                m_else_value = *value;
                break;
            }
            success = true;
        }
    }
    return success;
}
