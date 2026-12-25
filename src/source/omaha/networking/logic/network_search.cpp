/* ---------- headers */

#include "omaha\networking\logic\network_search.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\logic\network_broadcast_search.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_search.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static bool network_search_begin(e_controller_index controller_index);
static void network_search_end(void);
static bool network_search_session_valid(s_available_session const * session);
static void network_search_test_fill(void);

/* ---------- globals */

/* ---------- private variables */

static s_network_search_globals g_network_search_globals;

/* ---------- public code */

bool network_search_initialize(void)
{
    memset(&g_network_search_globals, 0, sizeof(g_network_search_globals));
    return true;
}

void network_search_dispose(void)
{
    network_search_end();
}

bool network_search_start(
    e_controller_index controller_index,
    e_session_search_category category,
    long maximum_sessions,
    long available_squad_search_flags,
    c_allocation_interface * session_allocator)
{
    bool success = false;

    if (g_network_search_globals.reference_count > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(75, category==g_network_search_globals.search_category);
        assert_tag_debug_untracked_jul_11_2011(76, maximum_sessions==g_network_search_globals.maximum_sessions);
        assert_tag_debug_untracked_jul_11_2011(77, available_squad_search_flags==g_network_search_globals.squad_search_flags);
        assert_tag_debug_untracked_jul_11_2011(78, session_allocator==g_network_search_globals.available_sessions_allocator);
    }
    else
    {
        g_network_search_globals.search_category = category;
        g_network_search_globals.maximum_sessions = maximum_sessions;
        g_network_search_globals.squad_search_flags = available_squad_search_flags;
        g_network_search_globals.available_sessions_allocator = session_allocator;
    }

    success = network_search_begin(controller_index);
    if (success)
    {
        ++g_network_search_globals.reference_count;
    }
    return success;
}

void network_search_stop(void)
{
    assert_tag_debug_untracked_jul_11_2011(101, g_network_search_globals.reference_count>0);

    g_network_search_globals.reference_count -= 1;

    if (g_network_search_globals.reference_count <= 0)
    {
        network_search_end();
        g_network_search_globals.maximum_sessions = 0;
        g_network_search_globals.available_sessions_allocator = NULL;
    }
}

bool network_search_is_complete(void)
{
    bool complete = false;
    return complete;
}

void network_search_active(e_controller_index controller_index, bool active)
{
    if (active)
    {
        assert_tag_debug_untracked_jul_11_2011(134, g_network_search_globals.reference_count>0);
        network_search_begin(controller_index);
    }
    else
    {
        network_search_end();
    }
}

long network_search_session_count(void)
{
    return g_network_search_globals.available_sessions_count;
}

s_available_session * network_search_session(long session_index)
{
    s_available_session * session = NULL;
    if (VALID_INDEX(session_index, g_network_search_globals.available_sessions_count))
    {
        s_available_session * test_session = &g_network_search_globals.available_sessions[session_index];
        if (network_search_session_valid(test_session))
        {
            session = test_session;
        }
    }
    return session;
}

bool network_search_alive(void)
{
    return g_network_search_globals.reference_count > 0;
}

/* ---------- private code */

static bool network_search_begin(e_controller_index controller_index)
{
    bool search_begun = false;

    if (g_network_search_globals.available_sessions == NULL)
    {
        g_network_search_globals.available_sessions = static_cast<s_available_session *>(
            g_network_search_globals.available_sessions_allocator->allocate(
                sizeof(s_available_session) * g_network_search_globals.maximum_sessions,
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                187,
                "session_array",
                NULL,
                "network_search_globals.available_sessions"));
    }

    if (g_network_search_globals.available_sessions != NULL)
    {
        g_network_search_globals.available_sessions_count = g_network_search_globals.maximum_sessions;

        switch (g_network_search_globals.search_category)
        {
        case _category_system_link:
            search_begun = network_broadcast_search_begin(
                controller_index,
                g_network_search_globals.available_sessions_count,
                g_network_search_globals.available_sessions);
            break;

        case _category_dummy_sessions:
            network_search_test_fill();
            search_begun = true;
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(203, "unreachable");
            break;
        }
    }

    return search_begun;
}

static void network_search_end(void)
{
    switch (g_network_search_globals.search_category)
    {
    case _category_system_link:
        network_broadcast_search_end();
        break;

    case _category_dummy_sessions:
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(218, "unreachable");
        break;
    }

    if (g_network_search_globals.available_sessions != NULL)
    {
        g_network_search_globals.available_sessions_allocator->deallocate(
            g_network_search_globals.available_sessions,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            225);
        g_network_search_globals.available_sessions = NULL;
        g_network_search_globals.available_sessions_count = 0;
    }
}

static bool network_search_session_valid(s_available_session const * session)
{
    bool valid = true;

    assert_tag_debug_untracked_jul_11_2011(242, session);

    valid = valid && session->session_valid;

    return valid;
}

static void network_search_test_fill(void)
{
    assert_tag_debug_untracked_jul_11_2011(256, false);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
