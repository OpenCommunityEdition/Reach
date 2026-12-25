#pragma once
#ifndef __EVENT_LOG_INTERFACE_H__
#define __EVENT_LOG_INTERFACE_H__

/* ---------- headers */

/* ---------- constants */

enum e_event_log_index
{
    k_event_log_invalid = -1,
    _event_log_index_invalid = -1,
    _event_log_index_first = 0,
    k_maximum_event_logs = 32,
};

enum e_event_log_flags
{
    _event_log_append_bit = 0,
    _event_log_use_root_directory_bit = 1,
    _event_log_requires_subfolder_bit = 2,
    _event_log_requires_no_subfolder_bit = 3,
    _event_log_trim_bit = 4,
    k_event_log_flags_count = 5,
};

/* ---------- definitions */

/* ---------- prototypes */

inline e_event_log_index & operator++(e_event_log_index & value)
{
    value = static_cast<e_event_log_index>(value + 1);
    return value;
}

/* ---------- globals */

/* ---------- public code */

#endif // __EVENT_LOG_INTERFACE_H__

