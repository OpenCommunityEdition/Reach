#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\errors\\output\\output_globals.cpp"

/* ---------- headers */

#include "foundation\baselib\errors\output\output_globals.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum
{
    k_output_string_length = 16384,
};

/* ---------- definitions */

/* ---------- prototypes */

void output_message_internal(argb_color const * color, s_static_string<k_output_string_length> * string, bool newline);

/* ---------- globals */

static bool g_route_to_default_handler = true;
static c_default_output_handler g_default_output_handler;

/* ---------- public code */

void output_route_to_default_handler(bool route_to_default_handler)
{
    g_route_to_default_handler = route_to_default_handler;
}

void output_message(char const * format, ...)
{
    s_static_string<k_output_string_length> text;
    va_list list;
    va_start(list, format);
    text.print_va(format, list);
    va_end(list);
    output_message_internal(NULL, &text, true);
}

void output_message_string(char const * format, ...)
{
    s_static_string<k_output_string_length> text;
    va_list list;
    va_start(list, format);
    text.print_va(format, list);
    va_end(list);
    output_message_internal(NULL, &text, false);
}

void output_message_color(argb_color const * color, char const * format, ...)
{
    s_static_string<k_output_string_length> text;
    va_list list;
    va_start(list, format);
    text.print_va(format, list);
    va_end(list);
    output_message_internal(color, &text, true);
}

void output_message_block_begin(void)
{
    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler; handler = iterator.get_next())
    {
        handler->handle_output_message_block_begin();
    }

    if (g_route_to_default_handler)
    {
        g_default_output_handler.handle_output_message_block_begin();
    }
}

void output_message_block_end(void)
{
    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler; handler = iterator.get_next())
    {
        handler->handle_output_message_block_end();
    }

    if (g_route_to_default_handler)
    {
        g_default_output_handler.handle_output_message_block_end();
    }
}

void output_error(char const * format, ...)
{
    s_static_string<k_output_string_length> text;
    va_list list;
    va_start(list, format);
    text.print_va(format, list);
    va_end(list);

    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler; handler = iterator.get_next())
    {
        handler->handle_output_error(text.get_string());
    }

    if (g_route_to_default_handler)
    {
        g_default_output_handler.handle_output_error(text.get_string());
    }
}

void output_debug(char const * format, ...)
{
    s_static_string<k_output_string_length> text;
    va_list list;
    va_start(list, format);
    text.print_va(format, list);
    va_end(list);
    text.append("\r\n");
    output_debug_string(text.get_string());
}

void output_debug_string(char const * string)
{
    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler; handler = iterator.get_next())
    {
        handler->handle_output_debug(string);
    }

    if (g_route_to_default_handler)
    {
        g_default_output_handler.handle_output_debug(string);
    }
}

void output_event(e_event_level level, char const * category, char const * string, rgb_color const * color)
{
    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler; handler = iterator.get_next())
    {
        handler->handle_output_event(level, category, string, color);
    }

    if (g_route_to_default_handler)
    {
        g_default_output_handler.handle_output_event(level, category, string, color);
    }
}

bool output_wait_for_keypress(void)
{
    bool keypress_received = false;
    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler && !keypress_received; handler = iterator.get_next())
    {
        keypress_received = handler->handle_wait_for_keypress();
    }

    if (!keypress_received && g_route_to_default_handler)
    {
        keypress_received = g_default_output_handler.handle_wait_for_keypress();
    }

    return keypress_received;
}

void output_alert(char const * string)
{
    bool handled = false;
    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler && !handled; handler = iterator.get_next())
    {
        handled = handler->handle_alert(string);
    }

    if (!handled && g_route_to_default_handler)
    {
        handled = g_default_output_handler.handle_alert(string);
    }
}

bool output_has_console_window(void)
{
    bool has_console_window = false;
    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler; handler = iterator.get_next())
    {
        has_console_window |= handler->provides_console_window();
    }

    if (g_route_to_default_handler)
    {
        has_console_window |= g_default_output_handler.provides_console_window();
    }

    return has_console_window;
}

e_output_user_choice output_ask_user(char const * title, char const * message, e_output_user_query query_type)
{
    return output_ask_user_with_timeout(title, message, query_type, 0, _output_user_choice_ok);
}

e_output_user_choice output_ask_user_with_timeout(char const * title, char const * message, e_output_user_query query_type, long timeout_milliseconds, e_output_user_choice timeout_choice)
{
    e_output_user_choice user_choice = _output_user_choice_none;

    assert_tag_debug_untracked_jul_11_2011(287, VALID_INDEX(query_type, k_output_user_query_count));
    assert_tag_debug_untracked_jul_11_2011(288, timeout_milliseconds>=0);
    assert_tag_debug_untracked_jul_11_2011(289, VALID_INDEX(timeout_choice, k_output_user_choice_count));

    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler && user_choice == _output_user_choice_none; handler = iterator.get_next())
    {
        user_choice = handler->handle_ask_user_with_timeout(title, message, query_type, timeout_milliseconds, timeout_choice);
    }

    if (user_choice == _output_user_choice_none && g_route_to_default_handler)
    {
        user_choice = g_default_output_handler.handle_ask_user_with_timeout(title, message, query_type, timeout_milliseconds, timeout_choice);
    }

    if (user_choice == _output_user_choice_none)
    {
        user_choice = timeout_choice;
    }

    return user_choice;
}

/* ---------- private code */

void output_message_internal(argb_color const * color, s_static_string<k_output_string_length> * string, bool newline)
{
    c_output_handler_iterator iterator;
    for (c_output_handler * handler = iterator.get_first(); handler; handler = iterator.get_next())
    {
        handler->handle_output_message(color, string->get_string(), newline);
    }

    if (g_route_to_default_handler)
    {
        g_default_output_handler.handle_output_message(color, string->get_string(), newline);
    }
}
