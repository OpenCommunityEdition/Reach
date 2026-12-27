/* ---------- headers */

#include "omaha\interface\components\row_subdata_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\row_subdata_component.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_row_subdata_component_properties[] =
{
    {
        { 0x000E0111, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_object_component_get_property<c_row_subdata_component, &c_row_subdata_component::get_component>,
        cui_object_component_set_property<c_row_subdata_component, &c_row_subdata_component::set_component>,
    },
    {
        { 0x000E0526, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_object_component_get_property<c_row_subdata_component, &c_row_subdata_component::get_property_name>,
        cui_object_component_set_property<c_row_subdata_component, &c_row_subdata_component::set_property_name>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_row_subdata_component>::g_instance =
{
    NULL,
    0x00100119,
    0x0000000D,
    &c_row_subdata_component::create,
    &c_row_subdata_component::clone,
    &c_row_subdata_component::destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_row_subdata_component>::g_instance(
    g_row_subdata_component_properties,
    sizeof(g_row_subdata_component_properties) / sizeof(g_row_subdata_component_properties[0]));

/* ---------- public code */

c_cui_component * c_row_subdata_component::create(void)
{
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 58, _ui_allocation_marker) c_row_subdata_component();
}

c_cui_component * c_row_subdata_component::clone(c_cui_component const * component)
{
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 64, _ui_allocation_marker) c_row_subdata_component(
        *static_cast<c_row_subdata_component const *>(component));
}

void c_row_subdata_component::destroy(c_cui_component * component)
{
    ui_track_delete(component);
}

c_row_subdata_component::c_row_subdata_component(void)
    : c_cui_object_component(
        c_cui_class_component_description<c_row_subdata_component>::get(),
        c_cui_class_property_table<c_row_subdata_component>::get_instance()),
      m_component(NULL),
      m_property_name(NONE)
{
}

c_row_subdata_component::c_row_subdata_component(c_row_subdata_component const & other)
    : c_cui_object_component(other),
      m_component(other.m_component),
      m_property_name(other.m_property_name)
{
}

bool c_row_subdata_component::get_component(long element_index, s_cui_property_value * out_value) const
{
    cui_property_value_set_component_ptr(out_value, get_component());
    return true;
}

c_cui_component * c_row_subdata_component::get_component(void) const
{
    return m_component;
}

bool c_row_subdata_component::set_component(long element_index, s_cui_property_value const * value)
{
    set_component(cui_property_value_get_component_ptr(value));
    return true;
}

void c_row_subdata_component::set_component(c_cui_component * component)
{
    m_component = component;
}

bool c_row_subdata_component::get_property_name(long element_index, s_cui_property_value * out_value) const
{
    cui_property_value_set_string_id(out_value, get_property_name());
    return true;
}

long c_row_subdata_component::get_property_name(void) const
{
    return m_property_name;
}

bool c_row_subdata_component::set_property_name(long element_index, s_cui_property_value const * value)
{
    set_property_name(cui_property_value_get_string_id(value));
    return true;
}

void c_row_subdata_component::set_property_name(long property_name)
{
    m_property_name = property_name;
}

long c_row_subdata_component::do_get_property_count(void) const
{
    long count = c_cui_object_component::do_get_property_count();
    c_cui_component * row_subdata = get_row_subdata();
    long row_property_count = row_subdata != NULL ? row_subdata->get_property_count() : 0;
    return count + row_property_count;
}

long c_row_subdata_component::do_get_property_index(long name) const
{
    long index = c_cui_object_component::do_get_property_index(name);
    c_cui_component * row_subdata = get_row_subdata();
    if (index == NONE && row_subdata != NULL)
    {
        index = c_cui_object_component::do_get_property_count() + row_subdata->get_property_index(name);
    }
    return index;
}

bool c_row_subdata_component::do_get_property_description(long index, s_cui_property_description * out_description) const
{
    bool result = false;
    long base_count = c_cui_object_component::do_get_property_count();
    if (index < base_count)
    {
        result = c_cui_object_component::do_get_property_description(index, out_description);
    }
    else
    {
        c_cui_component * row_subdata = get_row_subdata();
        if (row_subdata != NULL)
        {
            result = row_subdata->get_property_description(index - base_count, out_description);
        }
    }
    return result;
}

long c_row_subdata_component::do_get_property_element_count(long index) const
{
    long result = 0;
    long base_count = c_cui_object_component::do_get_property_count();
    if (index < base_count)
    {
        result = c_cui_object_component::do_get_property_element_count(index);
    }
    else
    {
        c_cui_component * row_subdata = get_row_subdata();
        if (row_subdata != NULL)
        {
            result = row_subdata->get_property_element_count(index - base_count);
        }
    }
    return result;
}

bool c_row_subdata_component::do_get_property(long index, long element_index, s_cui_property_value * out_value) const
{
    bool result = false;
    long base_count = c_cui_object_component::do_get_property_count();
    if (index < base_count)
    {
        result = c_cui_object_component::do_get_property(index, element_index, out_value);
    }
    else
    {
        c_cui_component * row_subdata = get_row_subdata();
        if (row_subdata != NULL)
        {
            result = row_subdata->get_property_element(index - base_count, element_index, out_value);
        }
    }
    return result;
}

bool c_row_subdata_component::do_set_property(long index, long element_index, s_cui_property_value const * value)
{
    bool result = false;
    long base_count = c_cui_object_component::do_get_property_count();
    if (index < base_count)
    {
        result = c_cui_object_component::do_set_property(index, element_index, value);
    }
    return result;
}

/* ---------- private code */

c_cui_component * c_row_subdata_component::get_row_subdata(void) const
{
    c_cui_component * result = NULL;
    if (m_component != NULL)
    {
        long property_index = m_component->get_property_index(m_property_name);
        if (property_index != NONE)
        {
            s_cui_property_value value;
            long element_index = cui_component_get_bound_element(this);
            if (m_component->get_property_element(property_index, element_index, &value) &&
                value.type == _cui_property_type_component_ptr)
            {
                result = cui_property_value_get_component_ptr(&value);
            }
        }
    }
    return result;
}
