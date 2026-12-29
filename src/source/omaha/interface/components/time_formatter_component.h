#pragma once
#ifndef __TIME_FORMATTER_COMPONENT_H__
#define __TIME_FORMATTER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_time_formatter_component :
    public c_cui_object_component
{
public:
    enum e_time_format
    {
        _time_format_days_hours_minutes_seconds = 0,
        _time_format_hours_minutes_seconds = 1,
        _time_format_minutes_seconds = 2,
        _time_format_seconds = 3,
        _time_format_date = 4,
        _time_format_days_hours_minutes_seconds_short = 5,
        _time_format_date_and_time = 6,
        k_time_format_count = 7
    };

    typedef c_enum<e_time_format, unsigned char, _time_format_days_hours_minutes_seconds, k_time_format_count> t_format_enum;

    c_time_formatter_component(void);
    c_time_formatter_component(c_time_formatter_component const & other);

    t_format_enum get_format(void) const;
    void set_format(t_format_enum format);
    wchar_t const * get_time_string(void) const;
    unsigned __int64 get_time(void) const;
    void set_time(unsigned __int64 time);

protected:
    void format_time(void);

private:
    unsigned __int64 m_time;
    e_time_format m_format;
    c_static_wchar_string<1024> m_time_string;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TIME_FORMATTER_COMPONENT_H__

