#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\hs\\hs_looper.cpp"

/* ---------- headers */

#include "omaha\hs\hs_looper.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\hs\hs.h"
#include "omaha\hs\hs_compile.h"
#include "omaha\hs\hs_runtime.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_hs_looper g_hs_looper;

/* ---------- public code */

c_hs_looper::c_hs_looper(void) :
    m_loop_expression(),
    m_loop_thread_index(NONE)
{
}

void c_hs_looper::reinitialize(void)
{
    m_loop_thread_index = NONE;
    m_loop_enabled = true;
}

void c_hs_looper::set_loop_expression(char const * new_loop_expression)
{
    clear();
    c_static_string<4096> loop_expression(new_loop_expression);
    m_loop_expression = loop_expression;
    m_loop_enabled = true;
}

void c_hs_looper::clear(void)
{
    m_loop_expression.clear();
    if (m_loop_thread_index != NONE)
    {
        hs_thread_try_to_delete(m_loop_thread_index, true);
        m_loop_thread_index = NONE;
    }
}

void c_hs_looper::game_tick(void)
{
    if (m_loop_thread_index == NONE && m_loop_enabled)
    {
        m_loop_thread_index = create_suspended_loop_thread();
        if (m_loop_thread_index != NONE)
        {
            hs_thread_main(m_loop_thread_index);
        }
    }
}

void c_hs_looper::reboot_loop(void)
{
    m_loop_enabled = true;
}

void c_hs_looper::handle_thread_delete(long thread_index)
{
    if (m_loop_thread_index == thread_index)
    {
        m_loop_thread_index = NONE;
    }
}

void c_hs_looper::restore_from_saved_game(void)
{
    m_loop_thread_index = NONE;
}

long c_hs_looper::create_suspended_loop_thread(void)
{
    long loop_thread_index = NONE;
    if (!m_loop_expression.is_empty())
    {
        char valid_loop_expression[4096];
        hs_validify_expression(static_cast<char const *>(m_loop_expression), valid_loop_expression, NUMBEROF(valid_loop_expression));
        if (hs_runtime_safe_to_gc())
        {
            hs_node_gc();
        }
        char const * error_message = NULL;
        char const * error_source = NULL;
        long loop_expression_index = hs_compile_expression(static_cast<long>(strlen(valid_loop_expression)), valid_loop_expression, &error_message, &error_source);
        if (loop_expression_index != NONE)
        {
            long thread_index = hs_thread_new(_hs_thread_type_runtime_evaluate, NONE, false);
            if (thread_index != NONE)
            {
                hs_thread * thread = hs_thread_get(thread_index);
                hs_destination_pointer destination;
                destination.destination_type = _hs_passthrough;
                hs_evaluate(thread_index, loop_expression_index, destination, NULL);
                if (TEST_BIT(thread->flags, _hs_thread_in_function_call_bit))
                {
                    loop_thread_index = thread_index;
                }
                else
                {
                    hs_thread_delete(thread_index, true);
                }
            }
            else
            {
                generate_event(_event_critical, "hs_runtime_evaluate: could not allocate thread to execute a command!");
            }
        }
        else if (error_message != NULL)
        {
            hs_compile_source_error(NULL, error_message, error_source, valid_loop_expression);
            m_loop_enabled = false;
        }
    }
    return loop_thread_index;
}

void hs_looper_setup(char const * expression)
{
    g_hs_looper.set_loop_expression(expression);
}

void hs_looper_clear(void)
{
    g_hs_looper.clear();
}

void hs_looper_handle_thread_delete(long thread_index)
{
    g_hs_looper.handle_thread_delete(thread_index);
}

void hs_looper_game_tick(void)
{
    g_hs_looper.game_tick();
}

void hs_looper_reboot(void)
{
    g_hs_looper.reboot_loop();
}

void hs_looper_reinitialize(void)
{
    g_hs_looper.reinitialize();
}

void hs_looper_restore_from_saved_game(void)
{
    g_hs_looper.restore_from_saved_game();
}

/* ---------- private code */
