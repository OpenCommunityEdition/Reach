#pragma once
#ifndef __EVENT_CONTEXT_H__
#define __EVENT_CONTEXT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

enum e_event_context_query_destination_type
{
    _event_context_query_destination_console = 0,
    _event_context_query_destination_log,
    _event_context_query_destination_remote_log,
    _event_context_query_destination_unknown3,
    k_event_context_query_destination_type_count,
};

class c_event_thread_context
{
public:
    void push(char const * type, char const * description, bool display_to_console);
    void pop(void);
    bool describe(e_event_context_query_destination_type type, s_static_string<256> * out_description) const;

private:
    static long const k_stack_maximum_depth = 32;

    struct s_stack_entry
    {
        char const * type;
        char const * description;
        bool display_to_console;
    };

    long m_stack_depth;
    s_static_array<s_stack_entry, k_stack_maximum_depth> m_stack;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EVENT_CONTEXT_H__

