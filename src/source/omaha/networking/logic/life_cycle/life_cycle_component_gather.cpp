#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_component_gather.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_component_gather.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\logic_matchmaking_desirability.h"
#include "omaha\networking\logic\logic_qos_reply_manager.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_life_cycle_component_gather::c_life_cycle_component_gather(void)
{
    clear_state();
}

void c_life_cycle_component_gather::start_gather(c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> start_flags)
{
    m_flags.set(_life_cycle_component_gather_gathering_desired_bit, true);
    m_flags.set(_life_cycle_component_gather_process_joins_immediately_bit, start_flags.test(_life_cycle_component_gather_start_process_joins_immediately_bit));
    m_flags.set(_life_cycle_component_gather_team_matchmaking_bit, start_flags.test(_life_cycle_component_gather_start_team_matchmaking_bit));
}

void c_life_cycle_component_gather::stop_gather(c_network_session * session)
{
    if (m_flags.test(_life_cycle_component_gather_gathering_bit))
    {
        generate_event(_event_message, "networking:logic:life-cycle:life_cycle_component_gather: stopping gather");
        if (session->is_host())
        {
            network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
            c_life_cycle_helpers::close_advertised_session(session, false);
        }
    }

    clear_state();
    m_flags.set(_life_cycle_component_gather_gathering_desired_bit, false);
    m_flags.set(_life_cycle_component_gather_gathering_bit, false);
}

void c_life_cycle_component_gather::update(c_network_session * session)
{
    assert_tag_debug_untracked_jul_11_2011(67, session->is_host());

    if (!m_flags.test(_life_cycle_component_gather_gathering_bit) && m_flags.test(_life_cycle_component_gather_gathering_desired_bit))
    {
        if (m_flags.test(_life_cycle_component_gather_process_joins_immediately_bit))
        {
            network_join_set_join_queue_mode(_network_join_process_queued_group_joins);
        }
        else
        {
            network_join_set_join_queue_mode(_network_join_queue_joins_to_group);
        }

        generate_event(
            _event_message,
            "networking:logic:life_cycle:life_cycle_component_gather: we are now gathering [%s]",
            m_flags.test(_life_cycle_component_gather_process_joins_immediately_bit) ? "processing-joins" : "queueing-joins");
        m_gather_start_time = network_time_get();
        m_flags.set(_life_cycle_component_gather_gathering_bit, true);
    }

    if (m_flags.test(_life_cycle_component_gather_gathering_bit))
    {
        if (!m_flags.test(_life_cycle_component_gather_qos_reply_block_set_bit))
        {
            s_transport_secure_identifier session_id;

            if (session->get_session_id(&session_id) && logic_qos_reply_manager_session_data_set_for_group(&session_id))
            {
                m_flags.set(_life_cycle_component_gather_qos_reply_block_set_bit, true);
            }
            else if (network_time_since(m_gather_start_time) >= 2000)
            {
                generate_event(_event_error, "networking:logic:life_cycle:life_cycle_component_gather: we should be gathering, but our qos has not been set!!!");
            }
        }

        if (!m_flags.test(_life_cycle_component_gather_session_slots_set_bit) && m_flags.test(_life_cycle_component_gather_qos_reply_block_set_bit))
        {
            c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();

            generate_event(_event_message, "networking:logic:life_cycle:life_cycle_component_gather: qos reply block set, as are session properties, opening session to the public");

            {
                long public_slot_count = 0;
                if (m_flags.test(_life_cycle_component_gather_team_matchmaking_bit))
                {
                    public_slot_count = hopper_configuration->get_team_matchmaking_team_size();
                }
                else
                {
                    public_slot_count = hopper_configuration->get_maximum_player_count();
                }

                session->get_session_membership_for_update()->set_slot_counts(0, public_slot_count, false);
            }

            m_session_slots_set_time = network_time_get();
            m_flags.set(_life_cycle_component_gather_session_slots_set_bit, true);
        }

        if (m_flags.test(_life_cycle_component_gather_session_slots_set_bit) && !m_flags.test(_life_cycle_component_gather_process_joins_immediately_bit))
        {
            if (network_time_since(m_session_slots_set_time) >= get_network_configuration().sub_0470_group.sub_04E4.m_u32_04F4 &&
                network_join_get_join_queue_mode() == _network_join_queue_joins_to_group)
            {
                generate_event(_event_message, "networking:logic:life_cycle:life_cycle_component_gather: opening group to joins");
                network_join_set_join_queue_mode(_network_join_process_queued_group_joins);
            }
        }

        {
            s_matchmaking_gather_party_properties gather_party_properties;
            if (network_life_cycle_get_matchmaking_gather_party_properties(&gather_party_properties))
            {
                if (network_globals.m_matchmaking_hopper_id_adjustment != 0)
                {
                    gather_party_properties.session_properties.hopper_identifier |= (version_get_build_number() << 16) | network_globals.m_matchmaking_hopper_id_adjustment;
                }

                if (memcmp(&gather_party_properties.session_properties, &m_advertised_session_properties, sizeof(m_advertised_session_properties)) != 0)
                {
                    m_advertised_session_properties = gather_party_properties.session_properties;
                    c_life_cycle_helpers::update_advertised_session(&m_advertised_session_properties);
                }
            }
        }
    }

    c_life_cycle_helpers::update_qos_listener_data(session, &m_qos_listener_data);

    if (!gathering())
    {
        network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
        c_life_cycle_helpers::close_advertised_session(session, false);
    }
}

inline unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

bool c_life_cycle_component_gather::gathering(void) const
{
    return m_flags.test(_life_cycle_component_gather_gathering_bit);
}

unsigned long c_life_cycle_component_gather::get_gather_start_time(void) const
{
    return m_gather_start_time;
}

/* ---------- private code */

void c_life_cycle_component_gather::clear_state(void)
{
    m_flags.clear();
    m_gather_start_time = 0;
    m_session_slots_set_time = 0;
    memset(&m_advertised_session_properties, 0, sizeof(m_advertised_session_properties));
    memset(&m_qos_listener_data, 0, sizeof(m_qos_listener_data));
}
