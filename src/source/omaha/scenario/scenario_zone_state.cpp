/* ---------- headers */

#include "omaha\scenario\scenario_zone_state.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_log.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_zone_state.cpp"

/* ---------- public code */

bool scenario_zone_states_any_active_changes(s_scenario_zone_state const * lhs, s_scenario_zone_state const * rhs)
{
    assert_tag_debug_untracked_jul_11_2011(13, lhs);
    assert_tag_debug_untracked_jul_11_2011(14, rhs);

    return lhs->valid != rhs->valid
        || static_cast<unsigned long>(lhs->data[0]) != static_cast<unsigned long>(rhs->data[0])
        || static_cast<unsigned long>(lhs->data[1]) != static_cast<unsigned long>(rhs->data[1])
        || static_cast<unsigned long>(lhs->data[2]) != static_cast<unsigned long>(rhs->data[2])
        || static_cast<unsigned long>(lhs->data[3]) != static_cast<unsigned long>(rhs->data[3]);
}

bool scenario_zone_states_any_pending_changes(s_scenario_zone_state const * lhs, s_scenario_zone_state const * rhs)
{
    assert_tag_debug_untracked_jul_11_2011(29, lhs);
    assert_tag_debug_untracked_jul_11_2011(30, rhs);

    return lhs->valid != rhs->valid
        || static_cast<unsigned long>(lhs->data[4]) != static_cast<unsigned long>(rhs->data[4])
        || static_cast<unsigned long>(lhs->data[5]) != static_cast<unsigned long>(rhs->data[5])
        || static_cast<unsigned long>(lhs->data[6]) != static_cast<unsigned long>(rhs->data[6]);
}
