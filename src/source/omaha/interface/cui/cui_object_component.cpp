/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "interfacelib\cui_property_description.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

enum
{
    k_cui_object_component_this_property_name = 0x000E0597,
    k_cui_object_component_this_property_index = 0,
    k_cui_object_component_builtin_property_count = 1,
};

enum e_cui_property_flags
{
    _cui_property_flag_input = 0,
    _cui_property_flag_output = 1,
    _cui_property_flag_has_default = 2,
    _cui_property_flag_read_only = 3,
    _cui_property_flag_array = 4,
};

/* ---------- definitions */

struct s_cui_object_property_description_layout
{
    long name;
    e_cui_property_type type;
    unsigned long flags;
    void * enum_table;
};

struct s_cui_object_property_table_entry_layout
{
    s_cui_object_property_description_layout description;
    long (*get_element_count_func)(void const *);
    bool (*get_func)(void const *, long, s_cui_property_value *);
    bool (*set_func)(void *, long, s_cui_property_value const *);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void cui_property_value_set_component_ptr(s_cui_property_value * property_value, c_cui_component * component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_component_ptr_property.h", 57);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = component;
}

c_cui_object_component::c_cui_object_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table)
    : c_cui_component(description)
    , m_property_table(property_table)
{
    assert_decomp(m_property_table, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_object_component.cpp", 21);
    m_property_table->initialize();
}

/* ---------- private code */

c_cui_object_component::c_cui_object_component(c_cui_object_component const & other)
    : c_cui_component(other)
    , m_property_table(other.m_property_table)
{
}

long c_cui_object_component::do_get_property_count(void) const
{
    return m_property_table->get_entry_count() + k_cui_object_component_builtin_property_count;
}

long c_cui_object_component::do_get_property_index(long name) const
{
    long index = NONE;
    switch (name)
    {
    case k_cui_object_component_this_property_name:
        index = k_cui_object_component_this_property_index;
        break;
    default:
        m_property_table->find_entry(name, &index);
        if (index != NONE)
        {
            index += k_cui_object_component_builtin_property_count;
        }
        break;
    }
    return index;
}

bool c_cui_object_component::do_get_property_description(
    long index,
    s_cui_property_description * description) const
{
    bool success = false;
    if (index < k_cui_object_component_builtin_property_count)
    {
        switch (index)
        {
        case k_cui_object_component_this_property_index:
            reinterpret_cast<s_cui_object_property_description_layout *>(description)->name = k_cui_object_component_this_property_name;
            reinterpret_cast<s_cui_object_property_description_layout *>(description)->type = _cui_property_type_component_ptr;
            reinterpret_cast<s_cui_object_property_description_layout *>(description)->flags = (1 << _cui_property_flag_output);
            break;
        }
        success = true;
    }
    else
    {
        s_cui_object_property_table_entry_layout const * property_table_entry =
            reinterpret_cast<s_cui_object_property_table_entry_layout const *>(
                m_property_table->get_entry(index - k_cui_object_component_builtin_property_count));
        if (property_table_entry != 0)
        {
            *reinterpret_cast<s_cui_object_property_description_layout *>(description) = property_table_entry->description;
            reinterpret_cast<s_cui_object_property_description_layout *>(description)->flags |= (property_table_entry->get_element_count_func != 0) ? (1 << _cui_property_flag_array) : 0;
            success = true;
        }
    }
    return success;
}

long c_cui_object_component::do_get_property_element_count(long index) const
{
    long element_count = NONE;
    if (index < k_cui_object_component_builtin_property_count)
    {
        element_count = 1;
    }
    else
    {
        s_cui_object_property_table_entry_layout const * property_table_entry =
            reinterpret_cast<s_cui_object_property_table_entry_layout const *>(
                m_property_table->get_entry(index - k_cui_object_component_builtin_property_count));
        if (property_table_entry != 0)
        {
            if (property_table_entry->get_element_count_func != 0)
            {
                element_count = property_table_entry->get_element_count_func(this);
            }
            else
            {
                element_count = 1;
            }
        }
    }
    return element_count;
}

bool c_cui_object_component::do_get_property(
    long index,
    long element_index,
    s_cui_property_value * value) const
{
    bool success = false;
    if (index < k_cui_object_component_builtin_property_count)
    {
        if (element_index == 0)
        {
            switch (index)
            {
            case k_cui_object_component_this_property_index:
                cui_property_value_set_component_ptr(value, const_cast<c_cui_object_component *>(this));
                break;
            }
            success = true;
        }
    }
    else
    {
        s_cui_object_property_table_entry_layout const * property_table_entry =
            reinterpret_cast<s_cui_object_property_table_entry_layout const *>(
                m_property_table->get_entry(index - k_cui_object_component_builtin_property_count));
        if (property_table_entry != 0)
        {
            assert_decomp(property_table_entry->get_func, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_object_component.cpp", 167);
            if (property_table_entry->get_element_count_func == 0 && element_index != 0)
            {
                success = false;
            }
            else
            {
                success = property_table_entry->get_func(this, element_index, value);
            }
        }
    }
    return success;
}

bool c_cui_object_component::do_set_property(
    long index,
    long element_index,
    s_cui_property_value const * value)
{
    bool success = false;
    if (index < k_cui_object_component_builtin_property_count)
    {
        success = false;
    }
    else
    {
        s_cui_object_property_table_entry_layout const * property_table_entry =
            reinterpret_cast<s_cui_object_property_table_entry_layout const *>(
                m_property_table->get_entry(index - k_cui_object_component_builtin_property_count));
        if (property_table_entry != 0 && property_table_entry->set_func != 0)
        {
            if (property_table_entry->get_element_count_func == 0 && element_index != 0)
            {
                success = false;
            }
            else
            {
                success = property_table_entry->set_func(this, element_index, value);
            }
        }
    }
    return success;
}
