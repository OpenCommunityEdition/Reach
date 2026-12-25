#pragma once
#ifndef __OUTPUT_GLOBALS_H__
#define __OUTPUT_GLOBALS_H__

/* ---------- headers */

#include "foundation\baselib\errors\output\output_handler.h"

/* ---------- constants */

/* ---------- definitions */

class c_default_output_handler : public c_output_handler
{
public:
    c_default_output_handler(void)
    {
    }

    virtual void handle_output_debug(char const * string);
};

/* ---------- prototypes */

extern void output_message_color(union argb_color const * color, char const * format, ...);
extern void output_debug(char const * format, ...);
extern void output_debug_string(char const * string);
extern void output_message(char const * format, ...);
extern void output_route_to_default_handler(bool route_to_default_handler);
extern void output_message_string(char const * format, ...);
extern void output_message_color(argb_color const * color, char const * format, ...);
extern void output_message_block_begin(void);
extern void output_message_block_end(void);
extern void output_error(char const * format, ...);
extern void output_event(e_event_level level, char const * category, char const * string, rgb_color const * color);
extern bool output_wait_for_keypress(void);
extern void output_alert(char const * string);
extern bool output_has_console_window(void);
extern e_output_user_choice output_ask_user(char const * title, char const * message, e_output_user_query query_type);
extern e_output_user_choice output_ask_user_with_timeout(char const * title, char const * message, e_output_user_query query_type, long timeout_milliseconds, e_output_user_choice timeout_choice);

/* ---------- globals */

/* ---------- public code */

#endif // __OUTPUT_GLOBALS_H__
