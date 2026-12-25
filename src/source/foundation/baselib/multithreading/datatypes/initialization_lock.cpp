#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\datatypes\\initialization_lock.cpp"

/* ---------- headers */

#include "foundation\baselib\multithreading\datatypes\initialization_lock.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

struct s_initialization_lock_globals g_initialization_lock_globals;

/* ---------- public code */

void initialization_lock_startup_begin(void)
{
    assert_tag_debug_untracked_jul_11_2011(34, g_initialization_lock_globals.initialization_started.peek()==0);
    assert_tag_debug_untracked_jul_11_2011(35, g_initialization_lock_globals.initialization_complete.peek()==0);
    g_initialization_lock_globals.initialization_started.set(1);
}

void initialization_lock_thread_begin(void)
{
    assert_tag_debug_untracked_jul_11_2011(43, g_initialization_lock_globals.initialization_started.peek());
    assert_tag_debug_untracked_jul_11_2011(44, g_initialization_lock_globals.initialization_complete.peek()==0);
    assert_tag_debug_untracked_jul_11_2011(45, g_initialization_lock_globals.thread_initializing.peek()==0);

    long previous_value = g_initialization_lock_globals.thread_initializing.set_if_equal(1, 0);
    assert_tag_debug_untracked_jul_11_2011(48, previous_value==0);
    g_initialization_lock_globals.initializing_thread_id = thread_get_current_id();
}

void initialization_lock_thread_end(void)
{
    struct s_thread_id current_thread = thread_get_current_id();
    assert_tag_debug_untracked_jul_11_2011(59, g_initialization_lock_globals.thread_initializing.peek());
    assert_tag_debug_untracked_jul_11_2011(60, g_initialization_lock_globals.initializing_thread_id.id==current_thread.id);

    g_initialization_lock_globals.initializing_thread_id = k_thread_id_invalid;
    g_initialization_lock_globals.thread_initializing.set(0);
}

void initialization_lock_startup_complete(void)
{
    assert_tag_debug_untracked_jul_11_2011(70, g_initialization_lock_globals.initialization_started.peek());
    assert_tag_debug_untracked_jul_11_2011(71, g_initialization_lock_globals.thread_initializing.peek()==0);
    g_initialization_lock_globals.initialization_complete.set(1);
}

void initialization_lock_assert_thread_read_valid(void)
{
    if (g_initialization_lock_globals.initialization_started.peek() == 0)
    {
        // only one thread exists before startup begins
    }
    else if (g_initialization_lock_globals.initialization_complete.peek())
    {
        // protected structures are read only once startup completes
    }
    else if (g_initialization_lock_globals.thread_initializing.peek())
    {
        struct s_thread_id current_thread = thread_get_current_id();
        vassert_tag_debug_untracked_jul_11_2011(90, g_initialization_lock_globals.initializing_thread_id.id == current_thread.id, "can't read a protected structure from a thread other than the one that is initializing");
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(94, "can't read protected structure - calling before startup begins?");
    }
}

void initialization_lock_assert_thread_write_valid(void)
{
    if (g_initialization_lock_globals.initialization_started.peek() == 0)
    {
        // only one thread exists before startup begins
    }
    else if (g_initialization_lock_globals.initialization_complete.peek())
    {
        halt_tag_debug_untracked_jul_11_2011(107, "can't write to protected structure after startup completes");
    }
    else if (g_initialization_lock_globals.thread_initializing.peek())
    {
        struct s_thread_id current_thread = thread_get_current_id();
        vassert_tag_debug_untracked_jul_11_2011(113, g_initialization_lock_globals.initializing_thread_id.id == current_thread.id, "can't write to a protected structure from a thread other than the one that is initializing");
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(117, "can't write to protected structure - calling before startup begins?");
    }
}

s_initialization_lock_globals::s_initialization_lock_globals(void)
{
}

s_initialization_lock_globals::~s_initialization_lock_globals(void)
{
}

/* ---------- private code */
