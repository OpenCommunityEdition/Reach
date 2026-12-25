#pragma once
#ifndef __OUTPUT_HANDLER_H__
#define __OUTPUT_HANDLER_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_stack.h"

/* ---------- constants */

enum e_event_level;

enum e_output_user_choice
{
    _output_user_choice_none = 0,
    _output_user_choice_ok,
    _output_user_choice_cancel,
    _output_user_choice_yes,
    _output_user_choice_no,
    k_output_user_choice_count
};

enum e_output_user_query
{
    _output_user_query_ok = 0,
    _output_user_query_ok_cancel,
    _output_user_query_yes_no,
    _output_user_query_yes_no_cancel,
    k_output_user_query_count
};

/* ---------- definitions */

union argb_color;
union rgb_color;

class c_output_handler
{
public:
    virtual void handle_output_message(argb_color const * color, char const * string, bool newline);
    virtual void handle_output_message_block_begin(void);
    virtual void handle_output_message_block_end(void);
    virtual void handle_output_error(char const * string);
    virtual void handle_output_debug(char const * string);
    virtual void handle_output_event(e_event_level level, char const * category, char const * string, rgb_color const * color);
    virtual bool provides_console_window(void);
    virtual bool handle_wait_for_keypress(void);
    virtual bool handle_alert(char const * string);
    virtual e_output_user_choice handle_ask_user_with_timeout(char const * title, char const * message, e_output_user_query query_type, long timeout_milliseconds, e_output_user_choice timeout_choice);
};

class c_output_handler_registry
{
    friend class c_output_handler_iterator;

public:
    static void attach_handler(c_output_handler * handler);
    static void detach_handler(c_output_handler * handler);
    static bool active(void);

protected:
    static long const k_maximum_output_handlers = 8;
    static c_static_stack<c_output_handler *, k_maximum_output_handlers> g_handlers;
};

class c_output_handler_iterator
{
public:
    c_output_handler_iterator(void);
    c_output_handler * get_first(void);
    c_output_handler * get_next(void);

private:
    long m_handler_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __OUTPUT_HANDLER_H__
