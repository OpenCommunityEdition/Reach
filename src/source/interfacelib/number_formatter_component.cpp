/* ---------- headers */

#include "interfacelib\number_formatter_component.h"

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_number_formatter_component_type_name = 0x001000D6,
    k_number_formatter_component_category = 9,

    k_property_digit_count = 0x000E01E6,
    k_property_leading_zeroes = 0x000E03A9,
    k_property_decimal_count = 0x000E01D0,
    k_property_number_string = 0x000E0468,
    k_property_number = 0x000E0469,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_number_formatter_component_properties[] =
{
    {
        { k_property_digit_count, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_formatter_component, long, &c_number_formatter_component::get_digit_count>,
        cui_set_scalar_property_by_value<c_number_formatter_component, long, &c_number_formatter_component::set_digit_count>,
    },
    {
        { k_property_leading_zeroes, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_formatter_component, bool, &c_number_formatter_component::get_leading_zeroes>,
        cui_set_scalar_property_by_value<c_number_formatter_component, bool, &c_number_formatter_component::set_leading_zeroes>,
    },
    {
        { k_property_decimal_count, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_formatter_component, long, &c_number_formatter_component::get_decimal_count>,
        cui_set_scalar_property_by_value<c_number_formatter_component, long, &c_number_formatter_component::set_decimal_count>,
    },
    {
        { k_property_number_string, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_formatter_component, wchar_t const *, &c_number_formatter_component::get_number_string>,
        NULL,
    },
    {
        { k_property_number, _cui_property_type_real, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_formatter_component, float, &c_number_formatter_component::get_number>,
        cui_set_scalar_property_by_value<c_number_formatter_component, float, &c_number_formatter_component::set_number>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_number_formatter_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_object_component>::get()),
    k_number_formatter_component_type_name,
    k_number_formatter_component_category,
    cui_component_create<c_number_formatter_component>,
    cui_component_clone<c_number_formatter_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_number_formatter_component>::g_instance(
    g_number_formatter_component_properties,
    sizeof(g_number_formatter_component_properties) / sizeof(g_number_formatter_component_properties[0]));

/* ---------- public code */

c_number_formatter_component::c_number_formatter_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_number_formatter_component>::get(),
        c_cui_class_property_table<c_number_formatter_component>::get_instance()),
    m_number(-1.0f),
    m_leading_zeroes(false),
    m_digit_count(-1),
    m_decimal_count(-1),
    m_number_string()
{
}

c_number_formatter_component::c_number_formatter_component(c_number_formatter_component const & other) :
    c_cui_object_component(other),
    m_number(other.m_number),
    m_leading_zeroes(other.m_leading_zeroes),
    m_digit_count(other.m_digit_count),
    m_decimal_count(other.m_decimal_count),
    m_number_string(other.m_number_string)
{
}

void c_number_formatter_component::set_number(float number)
{
    m_number = number;
    format_number();
}

wchar_t const * c_number_formatter_component::get_number_string(void) const
{
    return m_number_string.get_string();
}

/* ---------- private code */

void c_number_formatter_component::format_number(void)
{
    if (m_decimal_count >= 0)
    {
        long decimal_places = 0;
        float scaled = m_number;
        if (m_decimal_count > 0)
        {
            do
            {
                scaled *= 10.0f;
                decimal_places++;
            }
            while (decimal_places < m_decimal_count && static_cast<float>(static_cast<long>(scaled)) != scaled);
        }

        if (m_digit_count >= 0)
        {
            if (m_leading_zeroes)
            {
                m_number_string.print(L"%0*.*f", m_digit_count, decimal_places, m_number);
            }
            else
            {
                m_number_string.print(L"%*.*f", m_digit_count, decimal_places, m_number);
            }
        }
        else if (m_leading_zeroes)
        {
            m_number_string.print(L"%0.*f", decimal_places, m_number);
        }
        else
        {
            m_number_string.print(L"%.*f", decimal_places, m_number);
        }
    }
    else
    {
        if (m_digit_count >= 0)
        {
            if (m_leading_zeroes)
            {
                m_number_string.print(L"%0*f", m_digit_count, m_number);
            }
            else
            {
                m_number_string.print(L"%*f", m_digit_count, m_number);
            }
        }
        else if (m_leading_zeroes)
        {
            m_number_string.print(L"%0f", m_number);
        }
        else
        {
            m_number_string.print(L"%f", m_number);
        }
    }
}
