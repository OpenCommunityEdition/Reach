#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\synchronization\\busy_wait.cpp"

/* ---------- headers */

#include "foundation\baselib\multithreading\synchronization\busy_wait.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

struct s_busy_wait busy_wait_declare(long lock_level, struct s_busy_wait_definition const * definition)
{
    assert_tag_debug_untracked_jul_11_2011(22, definition);
    assert_tag_debug_untracked_jul_11_2011(23, definition->name);

    struct s_busy_wait busy_wait;
    busy_wait.index = synchronization_declare_busy_wait(lock_level, definition);
    vassert_tag_debug_untracked_jul_11_2011(26, busy_wait.index != NONE, "too many busy-waits, increase k_maximum_busy_waits");

    return busy_wait;
}

c_busy_wait_timer::c_busy_wait_timer(struct s_busy_wait busy_wait)
{
    m_busy_wait = busy_wait;
}

c_busy_wait_timer::~c_busy_wait_timer(void)
{
}

/* ---------- private code */
