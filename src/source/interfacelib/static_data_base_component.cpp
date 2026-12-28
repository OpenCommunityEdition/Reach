/* ---------- headers */

#include "omaha\interface\components\static_data_local_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\cui_property_description.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_binding_context.h"
#include "omaha\interface\cui\cui_load.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\text\static_wchar_string.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

typedef c_enum_no_init<e_cui_property_type, short, 0, k_cui_property_type_count, s_default_enum_string_resolver> t_static_data_column_type_enum;

/* ---------- prototypes */

void cui_property_value_set_const_wchar_ptr(s_cui_property_value * property_value, wchar_t const * value);

/* ---------- globals */

template bool cui_get_scalar_property_by_return_value<
    c_static_data_base_component,
    c_cui_string_id,
    &c_static_data_base_component::get_static_data_table_name>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_static_data_base_component,
    c_cui_string_id,
    &c_static_data_base_component::set_static_data_table_name>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_static_data_base_component_properties[] =
{
    {
        { 0x000E05DF, _cui_property_type_string_id, 5, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_static_data_base_component,
            c_cui_string_id,
            &c_static_data_base_component::get_static_data_table_name>,
        cui_set_scalar_property_by_value<
            c_static_data_base_component,
            c_cui_string_id,
            &c_static_data_base_component::set_static_data_table_name>
    }
};

c_cui_object_property_table c_cui_class_property_table<c_static_data_base_component>::g_instance(
    g_static_data_base_component_properties,
    sizeof(g_static_data_base_component_properties) / sizeof(g_static_data_base_component_properties[0]));

/* ---------- public code */

c_static_data_base_component::c_static_data_base_component(c_static_data_base_component const & other) :
    c_cui_object_component(other),
    m_table_name(other.m_table_name),
    m_table(other.m_table)
{
}

c_static_data_base_component::c_static_data_base_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table),
    m_table_name(0),
    m_table(0)
{
}

void c_static_data_base_component::set_static_data_table(s_cui_static_data const * table)
{
    m_table = table;
}

void c_static_data_base_component::set_static_data_table_name(c_cui_string_id table_name)
{
    m_table_name = table_name;
}

long c_static_data_base_component::do_get_property_count(void) const
{
    long base_count = c_cui_object_component::do_get_property_count();
    long table_count = m_table ? m_table->columns.count : 0;
    return base_count + table_count;
}

long c_static_data_base_component::do_get_property_index(long property_id) const
{
    long index = c_cui_object_component::do_get_property_index(property_id);
    if (index == NONE && m_table)
    {
        for (long i = 0; i < m_table->columns.count; ++i)
        {
            s_cui_static_data_column_definition const * column = static_cast<s_cui_static_data_column_definition const *>(
                tag_block_get_element_with_size(&m_table->columns, i, sizeof(s_cui_static_data_column_definition)));
            if (column->name == property_id)
            {
                index = c_cui_object_component::do_get_property_count() + i;
                break;
            }
        }
    }
    return index;
}

bool c_static_data_base_component::do_get_property_description(long property_index, s_cui_property_description * description) const
{
    bool result = false;
    long base_count = c_cui_object_component::do_get_property_count();
    if (property_index < base_count)
    {
        result = c_cui_object_component::do_get_property_description(property_index, description);
    }
    else if (m_table)
    {
        long column_index = property_index - base_count;
        if (column_index >= 0 && column_index < m_table->columns.count)
        {
            s_cui_static_data_column_definition const * column = static_cast<s_cui_static_data_column_definition const *>(
                tag_block_get_element_with_size(&m_table->columns, column_index, sizeof(s_cui_static_data_column_definition)));
            memset(description, 0, sizeof(*description));
            description->name = column->name;
            description->type = *reinterpret_cast<t_static_data_column_type_enum const *>(&column->type);
            description->flags = (m_table->rows.count > 1 ? 16 : 0) | 2;
            result = true;
        }
    }
    return result;
}

long c_static_data_base_component::do_get_property_element_count(long property_index) const
{
    long result = 0;
    {
        long base_count = c_cui_object_component::do_get_property_count();
        if (property_index < base_count)
        {
            result = c_cui_object_component::do_get_property_element_count(property_index);
        }
        else if (m_table)
        {
            long column_index = property_index - base_count;
            if (column_index >= 0 && column_index < m_table->columns.count)
            {
                result = m_table->rows.count;
            }
        }
        return result;
    }
}

bool c_static_data_base_component::do_get_property(long property_index, long element_index, s_cui_property_value * value) const
{
    bool result = false;
    long base_count = c_cui_object_component::do_get_property_count();
    if (property_index < base_count)
    {
        result = c_cui_object_component::do_get_property(property_index, element_index, value);
    }
    else if (m_table)
    {
        long column_index = property_index - base_count;
        if (column_index >= 0 && column_index < m_table->columns.count)
        {
            s_cui_static_data_column_definition const * column = static_cast<s_cui_static_data_column_definition const *>(
                tag_block_get_element_with_size(&m_table->columns, column_index, sizeof(s_cui_static_data_column_definition)));
            if (element_index >= 0 && element_index < m_table->rows.count)
            {
                s_cui_properties_definition const * row = static_cast<s_cui_properties_definition const *>(
                    tag_block_get_element_with_size(&m_table->rows, element_index, sizeof(s_cui_properties_definition)));
                switch (*reinterpret_cast<t_static_data_column_type_enum const *>(&column->type))
                {
                case _cui_property_type_bool:
                    result = get_property_value_from_row_for_long_or_bool(row, column, value);
                    break;
                case _cui_property_type_long:
                    result = get_property_value_from_row_for_long_or_bool(row, column, value);
                    break;
                case _cui_property_type_real:
                    result = get_property_value_from_row_for_real(row, column, value);
                    break;
                case _cui_property_type_string_id:
                    result = get_property_value_from_row_for_string_id(row, column, value);
                    break;
                case _cui_property_type_tag_reference:
                    result = get_property_value_from_row_for_tag_reference(row, column, value);
                    break;
                case _cui_property_type_const_wchar_ptr:
                    result = get_property_value_from_row_for_string(row, column, value);
                    break;
                case _cui_property_type_argb_color:
                    result = get_property_value_from_row_for_argb_color(row, column, value);
                    break;
                case _cui_property_type_component_ptr:
                    result = get_property_value_from_row_for_component_ptr(row, column, value);
                    break;
                }
            }
        }
    }
    return result;
}

bool c_static_data_base_component::do_set_property(long property_index, long element_index, s_cui_property_value const * value)
{
    long base_count;
    {
        bool result = false;
        base_count = c_cui_object_component::do_get_property_count();
        if (property_index < base_count)
        {
            result = c_cui_object_component::do_set_property(property_index, element_index, value);
        }
        return result;
    }
}

/* ---------- private code */

bool c_static_data_base_component::get_property_value_from_row_for_long_or_bool(
    s_cui_properties_definition const * row,
    s_cui_static_data_column_definition const * column,
    s_cui_property_value * out_value)
{
    bool found = false;
    for (long i = 0; i < row->long_properties.count; ++i)
    {
        s_cui_property_value_long_definition const * property = static_cast<s_cui_property_value_long_definition const *>(
            tag_block_get_element_with_size(&row->long_properties, i, sizeof(s_cui_property_value_long_definition)));
        if (property->name == column->name)
        {
            if (*reinterpret_cast<t_static_data_column_type_enum const *>(&column->type) == _cui_property_type_bool)
            {
                cui_property_value_set_bool(out_value, property->value != 0);
            }
            else
            {
                cui_property_value_set_long(out_value, property->value);
            }
            found = true;
        }
    }
    return found;
}

bool c_static_data_base_component::get_property_value_from_row_for_real(
    s_cui_properties_definition const * row,
    s_cui_static_data_column_definition const * column,
    s_cui_property_value * out_value)
{
    bool found = false;
    for (long i = 0; i < row->real_properties.count; ++i)
    {
        s_cui_property_value_real_definition const * property = static_cast<s_cui_property_value_real_definition const *>(
            tag_block_get_element_with_size(&row->real_properties, i, sizeof(s_cui_property_value_real_definition)));
        if (property->name == column->name)
        {
            cui_property_value_set_real(out_value, property->value);
            found = true;
        }
    }
    return found;
}

bool c_static_data_base_component::get_property_value_from_row_for_string_id(
    s_cui_properties_definition const * row,
    s_cui_static_data_column_definition const * column,
    s_cui_property_value * out_value)
{
    bool found = false;
    for (long i = 0; i < row->string_id_properties.count; ++i)
    {
        s_cui_property_value_string_id_definition const * property = static_cast<s_cui_property_value_string_id_definition const *>(
            tag_block_get_element_with_size(&row->string_id_properties, i, sizeof(s_cui_property_value_string_id_definition)));
        if (property->name == column->name)
        {
            cui_property_value_set_string_id(out_value, property->value);
            found = true;
        }
    }
    return found;
}

bool c_static_data_base_component::get_property_value_from_row_for_tag_reference(
    s_cui_properties_definition const * row,
    s_cui_static_data_column_definition const * column,
    s_cui_property_value * out_value)
{
    bool found = false;
    for (long i = 0; i < row->tag_reference_properties.count; ++i)
    {
        s_cui_property_value_tag_reference_definition const * property = static_cast<s_cui_property_value_tag_reference_definition const *>(
            tag_block_get_element_with_size(&row->tag_reference_properties, i, sizeof(s_cui_property_value_tag_reference_definition)));
        if (property->name == column->name)
        {
            cui_property_value_set_tag_reference(out_value, &property->value);
            found = true;
        }
    }
    return found;
}

bool c_static_data_base_component::get_property_value_from_row_for_string(
    s_cui_properties_definition const * row,
    s_cui_static_data_column_definition const * column,
    s_cui_property_value * out_value)
{
    bool found = false;
    for (long i = 0; i < row->string_properties.count; ++i)
    {
        s_cui_property_value_text_definition const * property = static_cast<s_cui_property_value_text_definition const *>(
            tag_block_get_element_with_size(&row->string_properties, i, sizeof(s_cui_property_value_text_definition)));
        if (property->name == column->name)
        {
            c_static_wchar_string<256> wide_string;
            wide_string.set_char(property->value);
            cui_property_value_set_const_wchar_ptr(out_value, wide_string.get_string());
            found = true;
        }
    }
    return found;
}

bool c_static_data_base_component::get_property_value_from_row_for_argb_color(
    s_cui_properties_definition const * row,
    s_cui_static_data_column_definition const * column,
    s_cui_property_value * out_value)
{
    bool found = false;
    for (long i = 0; i < row->argb_color_properties.count; ++i)
    {
        s_cui_property_value_argb_color_definition const * property = static_cast<s_cui_property_value_argb_color_definition const *>(
            tag_block_get_element_with_size(&row->argb_color_properties, i, sizeof(s_cui_property_value_argb_color_definition)));
        if (property->name == column->name)
        {
            cui_property_value_set_argb_color(out_value, &property->value);
            found = true;
        }
    }
    return found;
}

bool c_static_data_base_component::get_property_value_from_row_for_component_ptr(
    s_cui_properties_definition const * row,
    s_cui_static_data_column_definition const * column,
    s_cui_property_value * out_value) const
{
    bool found = false;
    for (long i = 0; i < row->string_id_properties.count; ++i)
    {
        s_cui_property_value_string_id_definition const * property = static_cast<s_cui_property_value_string_id_definition const *>(
            tag_block_get_element_with_size(&row->string_id_properties, i, sizeof(s_cui_property_value_string_id_definition)));
        if (property->name == column->name)
        {
            c_cui_component * component = 0;
            if (get_mode() == _cui_component_mode_inactive)
            {
                component = cui_component_get_first_descendant(cui_component_get_root(this), property->value);
            }
            else
            {
                c_cui_binding_context * binding_context = cui_component_get_binding_context(this);
                if (binding_context)
                {
                    component = binding_context->find_component_by_name(property->value);
                }
            }
            cui_property_value_set_component_ptr(out_value, component);
            found = true;
        }
    }
    return found;
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_const_wchar_ptr_property.h"

void cui_property_value_set_const_wchar_ptr(s_cui_property_value * property_value, wchar_t const * value)
{
    assert_tag_debug_untracked_jul_11_2011(58, property_value);
    property_value->type = _cui_property_type_const_wchar_ptr;
    *reinterpret_cast<wchar_t const **>(property_value->storage) = value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
