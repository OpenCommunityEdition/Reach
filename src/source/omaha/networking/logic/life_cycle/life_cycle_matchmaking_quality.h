#pragma once
#ifndef __LIFE_CYCLE_MATCHMAKING_QUALITY_H__
#define __LIFE_CYCLE_MATCHMAKING_QUALITY_H__

/* ---------- headers */

#include <xtl.h>
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\players.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\storage\game\network_storage_machine_file_definitions.h"
#include "omaha\networking\online\online_session_search_xenon.h"
#include "omaha\networking\session\network_session_state.h"
#include "omaha\networking\transport\transport_qos.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum
{
    k_hopper_max_voting_rounds_including_load_failures = 12,
    k_matchmaking_quality_maximum_qos_samples = 100
};

/* ---------- definitions */

struct s_machine_locality;
struct s_matchmaking_session_properties;

struct s_matchmaking_quality_voting_round
{

    s_network_session_parameter_matchmaking_voting_descriptions voting_descriptions; // 0x000
    s_static_array<unsigned long, 4> vote_counts; // 0x0FC
    long voted_option_index; // 0x10C
    bool encountered_load_failure; // 0x110
    unsigned char m_pad_111[3];
}; // 0x114

struct s_matchmaking_quality_address
{
    IN_ADDR ina; // 0x00
    IN_ADDR inaOnline; // 0x04
    unsigned short wPortOnline; // 0x08
    unsigned char abOnline[20]; // 0x0A
}; // 0x20

struct s_matchmaking_quality_qos_sample
{
    s_matchmaking_quality_address address; // 0x00
    s_transport_qos_result qos_result; // 0x20
}; // 0x40

struct s_matchmaking_quality_data
{
    unsigned long start_time; // 0x0000

    bool posse_data_valid; // 0x0004
    s_matchmaking_session_properties posse_session_properties; // 0x0008
    s_online_session_search_parameters posse_search_parameters; // 0x01E0
    long posse_locality_count; // 0x06A0
    unsigned long posse_data_time; // 0x06A4
    s_static_array<s_machine_locality, k_network_maximum_machines_per_session> posse_localities; // 0x06A8

    bool joined_group_data_valid; // 0x0768
    s_matchmaking_session_properties joined_group_session_properties; // 0x076C
    s_online_session_search_parameters joined_group_search_parameters; // 0x0940
    unsigned long joined_group_ping_msec; // 0x0E00
    long joined_group_time_seconds; // 0x0E04
    float joined_group_initial_session_score; // 0x0E08
    float joined_group_desirability; // 0x0E0C
    long joined_group_tracked_session_count; // 0x0E10
    long joined_group_joinable_session_count; // 0x0E14

    bool match_start_group_data_valid; // 0x0E18
    s_matchmaking_session_properties match_start_group_session_properties; // 0x0E1C
    long match_start_group_locality_count; // 0x0FF0
    s_static_array<s_machine_locality, k_network_maximum_machines_per_session> match_start_group_localities; // 0x0FF4
    long match_start_time_seconds; // 0x10B4
    long match_start_total_time_seconds; // 0x10B8

    bool group_game_host_selection_data_valid; // 0x10BC
    s_network_session_find_host_results group_game_host_selection_results; // 0x10C0

    bool aborted; // 0x11CC
    long aborted_time_seconds; // 0x11D0
    e_life_cycle_disbanding_reason aborted_reason; // 0x11D4

    s_matchmaking_quality_address local_address; // 0x11D8
    bool searching; // 0x11F8
    bool gathering; // 0x11F9
    bool gathering_by_force; // 0x11FA
    long voting_round_count; // 0x11FC
    s_static_array<s_matchmaking_quality_voting_round, k_hopper_max_voting_rounds_including_load_failures> voting_rounds; // 0x1200
    long qos_sample_count; // 0x1EF0
    s_static_array<s_matchmaking_quality_qos_sample, k_matchmaking_quality_maximum_qos_samples> qos_samples; // 0x1EF4
}; // 0x37F8

class c_matchmaking_quality
{
public:
    void initialize(bool reset_start_time);
    void add_qos_result(s_transport_session_description const * description, s_transport_qos_result const * qos_result);
    void set_posse_data(
        s_matchmaking_session_properties const * session_properties,
        s_online_session_search_parameters const * search_parameters,
        long locality_count,
        s_machine_locality * machine_localities);
    void set_joined_group_data(
        s_matchmaking_session_properties const * session_properties,
        s_online_session_search_parameters const * search_parameters,
        unsigned long ping_msec,
        float initial_session_score,
        float desirability,
        long tracked_session_count,
        long joinable_session_count);
    void set_match_start_group_data(s_matchmaking_session_properties const * session_properties, long locality_count, s_machine_locality * machine_localities);
    void set_group_game_host_selection_data(s_network_session_find_host_results const * find_host_results);
    bool has_set_group_game_host_selection_data(void) const
    {
        return m_data.group_game_host_selection_data_valid;
    }
    void set_voting_round(long round_index, s_matchmaking_quality_voting_round const * voting_round);
    void set_aborted(e_life_cycle_disbanding_reason reason);
    void set_role_searching(void);
    void set_role_gathering(void);
    void set_role_gathering_by_force(void);
    bool needs_submission_to_webstats(void) const;
    void submit_to_webstats(void);

private:
    void set_local_ip(void);
    static void set_matchmaking_quality_address_from_secure_address(s_transport_secure_address const * secure_address, s_matchmaking_quality_address * matchmaking_quality_address_out);

    bool m_desires_submission_to_webstats; // 0x0000
    s_matchmaking_quality_data m_data; // 0x0008
}; // 0x3800

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_MATCHMAKING_QUALITY_H__
