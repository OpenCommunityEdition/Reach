#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_matchmaking_quality.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_lsp_statistics.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_matchmaking_quality::initialize(bool reset_start_time)
{
    unsigned long start_time = network_time_get();

    m_desires_submission_to_webstats = false;
    if (!reset_start_time)
    {
        start_time = m_data.start_time;
    }

    memset(&m_data, 0, sizeof(m_data));
    m_data.start_time = start_time;
    set_local_ip();
}

inline unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void c_matchmaking_quality::add_qos_result(s_transport_session_description const * description, s_transport_qos_result const * qos_result)
{
    if (m_data.qos_sample_count < m_data.qos_samples.get_count())
    {
        s_matchmaking_quality_qos_sample * sample = &m_data.qos_samples[m_data.qos_sample_count];

        set_matchmaking_quality_address_from_secure_address(&description->host_address, &sample->address);
        sample->qos_result = *qos_result;
        m_data.qos_sample_count++;
    }
}

void c_matchmaking_quality::set_posse_data(
    s_matchmaking_session_properties const * session_properties,
    s_online_session_search_parameters const * search_parameters,
    long locality_count,
    s_machine_locality * machine_localities)
{
    assert_tag_debug_untracked_jul_11_2011(57, !m_data.posse_data_valid);
    assert_tag_debug_untracked_jul_11_2011(58, locality_count <= k_network_maximum_machines_per_session);

    m_data.posse_session_properties = *session_properties;
    m_data.posse_search_parameters = *search_parameters;
    m_data.posse_locality_count = locality_count;
    memcpy(m_data.posse_localities.get_elements(), machine_localities, locality_count * sizeof(s_machine_locality));
    m_data.posse_data_time = network_time_get();
    m_data.posse_data_valid = true;
}

void c_matchmaking_quality::set_joined_group_data(
    s_matchmaking_session_properties const * session_properties,
    s_online_session_search_parameters const * search_parameters,
    unsigned long ping_msec,
    float initial_session_score,
    float desirability,
    long tracked_session_count,
    long joinable_session_count)
{
    m_data.joined_group_session_properties = *session_properties;
    m_data.joined_group_search_parameters = *search_parameters;
    m_data.joined_group_ping_msec = ping_msec;
    m_data.joined_group_time_seconds = network_time_since(m_data.posse_data_time) / 1000;
    m_data.joined_group_initial_session_score = initial_session_score;
    m_data.joined_group_desirability = desirability;
    m_data.joined_group_tracked_session_count = tracked_session_count;
    m_data.joined_group_joinable_session_count = joinable_session_count;
    m_data.joined_group_data_valid = true;
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void c_matchmaking_quality::set_match_start_group_data(s_matchmaking_session_properties const * session_properties, long locality_count, s_machine_locality * machine_localities)
{
    assert_tag_debug_untracked_jul_11_2011(99, !m_data.match_start_group_data_valid);
    assert_tag_debug_untracked_jul_11_2011(100, locality_count <= k_network_maximum_machines_per_session);

    m_data.match_start_group_session_properties = *session_properties;
    m_data.match_start_group_locality_count = locality_count;
    memcpy(m_data.match_start_group_localities.get_elements(), machine_localities, locality_count * sizeof(s_machine_locality));
    m_data.match_start_time_seconds = network_time_since(m_data.posse_data_time) / 1000;
    m_data.match_start_total_time_seconds = network_time_since(m_data.start_time) / 1000;
    m_data.match_start_group_data_valid = true;
}

void c_matchmaking_quality::set_group_game_host_selection_data(s_network_session_find_host_results const * find_host_results)
{
    assert_tag_debug_untracked_jul_11_2011(116, !m_data.group_game_host_selection_data_valid);

    m_data.group_game_host_selection_results = *find_host_results;
    m_data.group_game_host_selection_data_valid = true;
}

void c_matchmaking_quality::set_voting_round(long round_index, s_matchmaking_quality_voting_round const * voting_round)
{
    assert_tag_debug_untracked_jul_11_2011(128, VALID_INDEX(round_index, k_hopper_max_voting_rounds_including_load_failures));

    m_data.voting_round_count = round_index + 1;
    m_data.voting_rounds[round_index] = *voting_round;
}

void c_matchmaking_quality::set_aborted(e_life_cycle_disbanding_reason reason)
{
    m_data.aborted = true;
    m_data.aborted_time_seconds = network_time_since(m_data.posse_data_time) / 1000;
    m_data.aborted_reason = reason;
}

void c_matchmaking_quality::set_role_searching(void)
{
    m_data.searching = true;
}

void c_matchmaking_quality::set_role_gathering(void)
{
    m_data.gathering = true;
}

void c_matchmaking_quality::set_role_gathering_by_force(void)
{
    m_data.gathering_by_force = true;
}

bool c_matchmaking_quality::needs_submission_to_webstats(void) const
{
    return m_desires_submission_to_webstats;
}

void c_matchmaking_quality::submit_to_webstats(void)
{
    m_desires_submission_to_webstats = true;
    if (game_lsp_submit_matchmaking_quality(&m_data))
    {
        m_desires_submission_to_webstats = false;
    }
}

/* ---------- private code */

void c_matchmaking_quality::set_local_ip(void)
{
    s_transport_secure_address local_secure_address;

    if (transport_secure_address_get(&local_secure_address))
    {
        set_matchmaking_quality_address_from_secure_address(&local_secure_address, &m_data.local_address);
    }
}

void c_matchmaking_quality::set_matchmaking_quality_address_from_secure_address(s_transport_secure_address const * secure_address, s_matchmaking_quality_address * matchmaking_quality_address_out)
{
    assert_tag_debug_untracked_jul_11_2011(208, secure_address);
    assert_tag_debug_untracked_jul_11_2011(209, matchmaking_quality_address_out);

    XNADDR const * xnaddr = reinterpret_cast<XNADDR const *>(secure_address);

    matchmaking_quality_address_out->ina = xnaddr->ina;
    matchmaking_quality_address_out->inaOnline = xnaddr->inaOnline;
    matchmaking_quality_address_out->wPortOnline = xnaddr->wPortOnline;
    memcpy(matchmaking_quality_address_out->abOnline, xnaddr->abOnline, sizeof(xnaddr->abOnline));
}
