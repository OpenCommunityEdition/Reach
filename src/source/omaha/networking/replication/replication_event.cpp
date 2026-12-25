/* ---------- headers */

#include "omaha\networking\replication\replication_event.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_event.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

/* ---------- public code */

void c_replication_outgoing_event::make_ready(void)
{
    assert_tag_debug_untracked_jul_11_2011(14, m_state==_replication_event_state_initializing);
    assert_tag_debug_untracked_jul_11_2011(15, m_outgoing_mask==0);
    assert_tag_debug_untracked_jul_11_2011(16, m_pending_acknowledgement_mask==0);

    m_state = _replication_event_state_ready;
    m_timestamp = network_time_get();
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void c_replication_outgoing_event::validate(void) const
{
    assert_tag_debug_untracked_jul_11_2011(25, m_state>=0 && m_state<k_replication_event_state_count);
    assert_tag_debug_untracked_jul_11_2011(28, (m_pending_acknowledgement_mask & m_outgoing_mask)==m_pending_acknowledgement_mask);
    assert_tag_debug_untracked_jul_11_2011(31, m_event_manager_index!=NONE);

    if (m_state > _replication_event_state_initializing)
    {
        assert_tag_debug_untracked_jul_11_2011(36, m_outgoing_mask | m_pending_acknowledgement_mask);
    }
}

/* ---------- private code */
