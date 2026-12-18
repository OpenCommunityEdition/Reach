#pragma once
#ifndef __EVENT_BUFFER_H__
#define __EVENT_BUFFER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

/* ---------- definitions */

struct s_event_buffer_entry
{
    char const * text;
    long text_size;
};

class c_event_buffer
{
public:
    void reset(void);
    void add_event(char const * text);
    void verify(void) const;
    long get_event_history(struct s_event_buffer_entry const ** out_events) const;

private:
    void get_empty_space(long size_required, long deleted_entries, long * out_write_offset, long * out_end_offset) const;
    void make_entries(long entries_needed);
    void make_space(long size_required);
    void delete_entries(long delete_entry_count);

    long m_entry_count;
    s_static_array<s_event_buffer_entry, 128> m_entries;
    s_static_array<char, 65536> m_data;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EVENT_BUFFER_H__

