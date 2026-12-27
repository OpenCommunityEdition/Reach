/* ---------- headers */

#include "interfacelib\data_size_formatter_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\math\integer_math.h"

/* ---------- constants */

enum
{
    k_data_size_formatter_component_type_name = 0x00100035,
    k_data_size_formatter_component_category = 9,
    k_data_size_formatter_property_data_size = 0x000E01CC,
    k_data_size_formatter_property_data_size_format = 0x000E01CD,
    k_data_size_formatter_property_data_size_string = 0x000E01CE,
    k_string_id_gigabytes = 0x0002002F,
    k_string_id_megabytes = 0x00020030,
    k_string_id_kilobytes = 0x00020031,
    k_string_id_bytes = 0x00020032
};

enum
{
    k_bytes_per_kilobyte = 1024,
    k_bytes_per_megabyte = 1024 * 1024,
    k_bytes_per_gigabyte = 1024 * 1024 * 1024
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_data_size_format_enum_entries[c_data_size_formatter_component::k_data_size_format_count] =
{
    { c_data_size_formatter_component::_data_size_format_auto, -1 },
    { c_data_size_formatter_component::_data_size_format_bytes, -1 },
    { c_data_size_formatter_component::_data_size_format_kilobytes, -1 },
    { c_data_size_formatter_component::_data_size_format_megabytes, -1 },
    { c_data_size_formatter_component::_data_size_format_gigabytes, -1 }
};

c_cui_long_property_enum_table g_data_size_format_enum_table(
    g_data_size_format_enum_entries,
    c_data_size_formatter_component::k_data_size_format_count);

static s_cui_object_property_table_entry g_data_size_formatter_component_properties[] =
{
    {
        {
            k_data_size_formatter_property_data_size_format,
            _cui_property_type_long,
            3,
            &g_data_size_format_enum_table
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_data_size_formatter_component,
            c_data_size_formatter_component::t_data_size_format,
            &c_data_size_formatter_component::get_data_size_format>,
        cui_set_scalar_property_by_value<
            c_data_size_formatter_component,
            c_data_size_formatter_component::t_data_size_format,
            &c_data_size_formatter_component::set_data_size_format>
    },
    {
        {
            k_data_size_formatter_property_data_size_string,
            _cui_property_type_const_wchar_ptr,
            2,
            0
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_data_size_formatter_component,
            wchar_t const *,
            &c_data_size_formatter_component::get_data_size_string>,
        0
    },
    {
        {
            k_data_size_formatter_property_data_size,
            _cui_property_type_long,
            3,
            0
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_data_size_formatter_component,
            long,
            &c_data_size_formatter_component::get_data_size>,
        cui_set_scalar_property_by_value<
            c_data_size_formatter_component,
            long,
            &c_data_size_formatter_component::set_data_size>
    }
};

s_cui_component_description const c_cui_class_component_description<c_data_size_formatter_component>::g_instance =
{
    0,
    k_data_size_formatter_component_type_name,
    k_data_size_formatter_component_category,
    cui_component_create<c_data_size_formatter_component>,
    cui_component_clone<c_data_size_formatter_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_data_size_formatter_component>::g_instance(
    g_data_size_formatter_component_properties,
    sizeof(g_data_size_formatter_component_properties) / sizeof(g_data_size_formatter_component_properties[0]));

/* ---------- public code */

c_data_size_formatter_component::c_data_size_formatter_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_data_size_formatter_component>::get(),
        c_cui_class_property_table<c_data_size_formatter_component>::get_instance()),
    m_data_size(-1),
    m_data_size_format(_data_size_format_auto),
    m_data_size_string()
{
}

c_data_size_formatter_component::c_data_size_formatter_component(c_data_size_formatter_component const & other) :
    c_cui_object_component(other),
    m_data_size(other.m_data_size),
    m_data_size_format(other.m_data_size_format),
    m_data_size_string(other.m_data_size_string)
{
}

/* ---------- private code */

void c_data_size_formatter_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        format_number(update_context, m_data_size_format, m_data_size);
    }
}

void c_data_size_formatter_component::format_number(
    c_cui_update_context * update_context,
    e_data_size_format format,
    long data_size)
{
    float value = 0.0f;
    c_static_wchar_string<256> unit_string;
    long unit_string_id = k_string_id_bytes;

    switch (format)
    {
    case _data_size_format_auto:
        if (int_abs(data_size) < k_bytes_per_kilobyte)
        {
            format = _data_size_format_bytes;
        }
        else if (int_abs(data_size) < k_bytes_per_megabyte)
        {
            format = _data_size_format_kilobytes;
        }
        else if (int_abs(data_size) < k_bytes_per_gigabyte)
        {
            format = _data_size_format_megabytes;
        }
        else
        {
            format = _data_size_format_gigabytes;
        }
        break;
    }

    switch (format)
    {
    case _data_size_format_bytes:
        value = static_cast<float>(data_size);
        unit_string_id = k_string_id_bytes;
        break;
    case _data_size_format_kilobytes:
        value = static_cast<float>(data_size) / 1024.0f;
        unit_string_id = k_string_id_kilobytes;
        break;
    case _data_size_format_megabytes:
        value = static_cast<float>(data_size) / 1048576.0f;
        unit_string_id = k_string_id_megabytes;
        break;
    case _data_size_format_gigabytes:
        value = static_cast<float>(data_size) / 1073741824.0f;
        unit_string_id = k_string_id_gigabytes;
        break;
    }

    if (value == static_cast<float>(static_cast<long>(value)))
    {
        m_data_size_string.print(L"%d", static_cast<long>(value));
    }
    else if (int_abs(value) >= 0.1f)
    {
        m_data_size_string.print(L"%.1f", value);
    }
    else if (int_abs(value) >= 0.001f)
    {
        m_data_size_string.print(L"%.3f", value);
    }
    else
    {
        m_data_size_string.print(L"%f", value);
    }

    if (update_context->evaluate_string(this, unit_string_id, unit_string.get_buffer(), 256))
    {
        m_data_size_string.append(unit_string.get_string());
    }
}
