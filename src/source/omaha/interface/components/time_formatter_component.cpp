/* ---------- headers */

#include "omaha\interface\components\time_formatter_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <time.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\time_formatter_component.cpp"

/* ---------- constants */

enum
{
    k_time_formatter_component_type_name = 0x00100162,
    k_time_formatter_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_time_format_enum_entries[] =
{
    { c_time_formatter_component::_time_format_days_hours_minutes_seconds, -1 },
    { c_time_formatter_component::_time_format_hours_minutes_seconds, -1 },
    { c_time_formatter_component::_time_format_minutes_seconds, -1 },
    { c_time_formatter_component::_time_format_seconds, -1 },
    { c_time_formatter_component::_time_format_date, -1 },
    { c_time_formatter_component::_time_format_days_hours_minutes_seconds_short, -1 },
    { c_time_formatter_component::_time_format_date_and_time, -1 },
};

static c_cui_long_property_enum_table g_time_format_enum_table(
    g_time_format_enum_entries,
    sizeof(g_time_format_enum_entries) / sizeof(g_time_format_enum_entries[0]));

static s_cui_object_property_table_entry g_time_formatter_component_properties[] =
{
    {
        { 0x000E0638, _cui_property_type_long, 3, &g_time_format_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_time_formatter_component,
            c_time_formatter_component::t_format_enum,
            &c_time_formatter_component::get_format>,
        cui_set_scalar_property_by_value<
            c_time_formatter_component,
            c_time_formatter_component::t_format_enum,
            &c_time_formatter_component::set_format>
    },
    {
        { 0x000E0639, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_time_formatter_component,
            wchar_t const *,
            &c_time_formatter_component::get_time_string>,
        0
    },
    {
        { 0x000E063A, _cui_property_type_qword, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_time_formatter_component,
            unsigned __int64,
            &c_time_formatter_component::get_time>,
        cui_set_scalar_property_by_value<
            c_time_formatter_component,
            unsigned __int64,
            &c_time_formatter_component::set_time>
    },
};

s_cui_component_description const c_cui_class_component_description<c_time_formatter_component>::g_instance =
{
    0,
    k_time_formatter_component_type_name,
    k_time_formatter_component_category,
    &cui_component_create<c_time_formatter_component>,
    &cui_component_clone<c_time_formatter_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_time_formatter_component>::g_instance(
    g_time_formatter_component_properties,
    sizeof(g_time_formatter_component_properties) / sizeof(g_time_formatter_component_properties[0]));

/* ---------- public code */

c_time_formatter_component::c_time_formatter_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_time_formatter_component>::get(),
        c_cui_class_property_table<c_time_formatter_component>::get_instance()),
    m_time(static_cast<unsigned __int64>(-1)),
    m_format(_time_format_days_hours_minutes_seconds)
{
}

c_time_formatter_component::c_time_formatter_component(c_time_formatter_component const & other) :
    c_cui_object_component(other),
    m_time(other.m_time),
    m_format(other.m_format),
    m_time_string(other.m_time_string)
{
}

c_time_formatter_component::t_format_enum c_time_formatter_component::get_format(void) const
{
    return t_format_enum(m_format);
}

void c_time_formatter_component::set_format(t_format_enum format)
{
    m_format = format;
    format_time();
}

wchar_t const * c_time_formatter_component::get_time_string(void) const
{
    return m_time_string.get_string();
}

unsigned __int64 c_time_formatter_component::get_time(void) const
{
    return m_time;
}

void c_time_formatter_component::set_time(unsigned __int64 time)
{
    m_time = time;
    format_time();
}

void c_time_formatter_component::format_time(void)
{
    if (get_mode() == _cui_component_mode_running)
    {
        e_user_interface_timespan_format timespan_format = _user_interface_timespan_format_days_hours_minutes_seconds;
        bool show_unused_components = true;
        switch (m_format)
        {
        case _time_format_days_hours_minutes_seconds:
            timespan_format = _user_interface_timespan_format_days_hours_minutes_seconds;
            break;
        case _time_format_hours_minutes_seconds:
        case _time_format_date_and_time:
            timespan_format = _user_interface_timespan_format_hours_minutes_seconds;
            break;
        case _time_format_minutes_seconds:
            timespan_format = _user_interface_timespan_format_minutes_seconds;
            break;
        case _time_format_seconds:
            timespan_format = _user_interface_timespan_format_seconds;
            break;
        case _time_format_days_hours_minutes_seconds_short:
            timespan_format = _user_interface_timespan_format_days_hours_minutes_seconds;
            show_unused_components = false;
            break;
        }

        switch (m_format)
        {
        case _time_format_days_hours_minutes_seconds:
        case _time_format_hours_minutes_seconds:
        case _time_format_minutes_seconds:
        case _time_format_seconds:
        case _time_format_days_hours_minutes_seconds_short:
            user_interface_get_timespan_string(
                static_cast<long>(m_time),
                timespan_format,
                show_unused_components,
                &m_time_string);
            break;
        case _time_format_date:
            user_interface_get_date_string(m_time, &m_time_string);
            break;
        case _time_format_date_and_time:
            {
                user_interface_get_date_string(m_time, &m_time_string);
                tm local_time;
                if (localtime_s(&local_time, reinterpret_cast<__time64_t const *>(&m_time)) == 0)
                {
                    m_time_string.append_print(
                        L" %02d:%02d:%02d",
                        local_time.tm_hour,
                        local_time.tm_min,
                        local_time.tm_sec);
                }
            }
            break;
        default:
#line 212 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\time_formatter_component.cpp"
            unreachable();
            break;
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
