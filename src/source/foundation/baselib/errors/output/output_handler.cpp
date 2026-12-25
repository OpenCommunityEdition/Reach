#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\errors\\output\\output_handler.cpp"

/* ---------- headers */

#include "foundation\baselib\errors\output\output_handler.h"

#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_static_stack<c_output_handler *, c_output_handler_registry::k_maximum_output_handlers> c_output_handler_registry::g_handlers;

/* ---------- public code */

void c_output_handler::handle_output_message(argb_color const * color, char const * message, bool newline)
{
}

void c_output_handler::handle_output_message_block_begin(void)
{
}

void c_output_handler::handle_output_message_block_end(void)
{
}

void c_output_handler::handle_output_error(char const * message)
{
}

void c_output_handler::handle_output_debug(char const * message)
{
}

void c_output_handler::handle_output_event(e_event_level level, char const * category, char const * message, rgb_color const * color)
{
}

bool c_output_handler::provides_console_window(void)
{
    return false;
}

bool c_output_handler::handle_wait_for_keypress(void)
{
    return false;
}

bool c_output_handler::handle_alert(char const * message)
{
    return false;
}

e_output_user_choice c_output_handler::handle_ask_user_with_timeout(char const * title, char const * message, e_output_user_query query, long timeout, e_output_user_choice default_choice)
{
    return _output_user_choice_none;
}

void c_output_handler_registry::attach_handler(c_output_handler * handler)
{
    assert_tag_debug_untracked_jul_11_2011(88, handler);
    g_handlers.push_back(handler);
}

void c_output_handler_registry::detach_handler(c_output_handler * handler)
{
    bool found = false;

    assert_tag_debug_untracked_jul_11_2011(97, handler);
    assert_tag_debug_untracked_jul_11_2011(98, g_handlers.valid());

    for (long index = 0; index < g_handlers.count(); index++)
    {
        if (g_handlers[index] == handler)
        {
            if (index != g_handlers.top())
            {
                g_handlers[index] = g_handlers[g_handlers.top()];
            }
            g_handlers.pop();
            found = true;
            break;
        }
    }

    vassert_tag_debug_untracked_jul_11_2011(114, found, "can't detach a handler that was never attached");
}

bool c_output_handler_registry::active(void)
{
    return !g_handlers.empty();
}

c_output_handler_iterator::c_output_handler_iterator(void) :
    m_handler_index(-1)
{
}

c_output_handler * c_output_handler_iterator::get_first(void)
{
    m_handler_index = 0;
    return get_next();
}

c_output_handler * c_output_handler_iterator::get_next(void)
{
    c_output_handler * handler = NULL;

    vassert_tag_debug_untracked_jul_11_2011(143, m_handler_index >= 0, "must call get_first() before get_next()");
    assert_tag_debug_untracked_jul_11_2011(144, c_output_handler_registry::g_handlers.valid());

    if (m_handler_index < c_output_handler_registry::g_handlers.count())
    {
        handler = c_output_handler_registry::g_handlers[m_handler_index++];
        assert_tag_debug_untracked_jul_11_2011(150, handler);
    }

    return handler;
}
