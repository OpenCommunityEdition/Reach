#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_GAME_H__
#define __NETWORK_SESSION_PARAMETERS_GAME_H__

/* ---------- headers */

#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\sound\game_sound.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session.h"

/* ---------- constants */

enum e_network_game_countdown_delayed_reason
{
    _network_game_countdown_delayed_reason_none = 0,
    _network_game_countdown_delayed_reason_waiting_on_player = 1,
    k_network_game_countdown_delayed_reason_count = 3
};

enum e_network_game_start_mode
{
    k_network_game_start_mode_count = 4
};

enum e_network_campaign_quit_reason
{
    k_network_campaign_quit_reason_count = 4
};

/* ---------- definitions */

class c_bitstream;

struct s_campaign_armaments
{
    unsigned char data[112];
};

struct s_network_session_parameter_countdown_timer
{
    long countdown_timer;
    e_network_game_countdown_delayed_reason countdown_delayed_reason;
    long countdown_delayed_timer;
    s_player_identifier countdown_delayed_culprit;
    bool countdown_running;
};

class c_network_session_parameter_countdown_timer :
    public c_generic_network_session_parameter_data<s_network_session_parameter_countdown_timer>
{
public:
    long get_countdown_timer(void) const;
    e_network_game_countdown_delayed_reason get_countdown_delayed_reason(void) const;
    s_player_identifier const * get_countdown_delayed_culprit(void) const;
    bool set(bool countdown_running, long countdown_timer, e_network_game_countdown_delayed_reason countdown_delayed_reason, s_player_identifier const * culprit);
    bool request_change(bool countdown_running, long countdown_timer, e_network_game_countdown_delayed_reason countdown_delayed_reason, s_player_identifier const * culprit);

private:
    virtual bool handle_change_payload(void const * payload);
    virtual bool handle_change_request_payload(void const * payload);
    bool set_internal(bool countdown_running, long countdown_timer, long countdown_delayed_timer, e_network_game_countdown_delayed_reason countdown_delayed_reason, s_player_identifier const * culprit);
};

struct s_network_session_privacy_mode
{
    c_enum<e_network_session_privacy, char, 0, k_network_session_privacy_count> privacy_mode;
    c_enum<e_network_session_closed_status, unsigned char, 0, k_network_session_closed_status_count> closed_mode;
    unsigned char maximum_player_count;
    bool is_closed_by_user;
};

struct s_network_session_parameter_synchronous_out_of_sync
{
    bool out_of_sync;
    bool determinism_failure;
};

struct s_network_session_parameter_request_campaign_quit
{
    e_network_campaign_quit_reason reason;
    long peer_index;
};

struct s_network_session_parameter_leader_properties
{
    char override_hopper_directory[64];
};

struct s_network_session_parameter_synchronous_halt_state
{
    bool showing_halt_screen;
    c_flags_no_init<long, unsigned long, 16> halting_peer_mask;
    s_static_array<long, 16> peer_halt_countdowns_seconds;
};

/* ---------- prototypes */

extern void game_campaign_armaments_encode(c_bitstream * packet, s_campaign_armaments const * armaments);
extern bool game_campaign_armaments_decode(c_bitstream * packet, s_campaign_armaments * armaments);

extern void game_start_status_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool game_start_status_decode_function(c_bitstream * packet, void * data, long data_size);
extern void countdown_timer_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool countdown_timer_decode_function(c_bitstream * packet, void * data, long data_size);
extern void map_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool map_decode_function(c_bitstream * packet, void * data, long data_size);
extern void initial_participants_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool initial_participants_decode_function(c_bitstream * packet, void * data, long data_size);
extern void game_instance_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool game_instance_decode_function(c_bitstream * packet, void * data, long data_size);
extern void random_seed_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool random_seed_decode_function(c_bitstream * packet, void * data, long data_size);
extern void language_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool language_decode_function(c_bitstream * packet, void * data, long data_size);
extern void determinism_version_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool determinism_version_decode_function(c_bitstream * packet, void * data, long data_size);
extern void simulation_protocol_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool simulation_protocol_decode_function(c_bitstream * packet, void * data, long data_size);
extern void campaign_difficulty_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool campaign_difficulty_decode_function(c_bitstream * packet, void * data, long data_size);
extern void active_skulls_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool active_skulls_decode_function(c_bitstream * packet, void * data, long data_size);
extern void campaign_metagame_scoring_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool campaign_metagame_scoring_decode_function(c_bitstream * packet, void * data, long data_size);
extern void campaign_insertion_point_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool campaign_insertion_point_decode_function(c_bitstream * packet, void * data, long data_size);
extern void end_game_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool end_game_decode_function(c_bitstream * packet, void * data, long data_size);
extern void privacy_mode_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool privacy_mode_decode_function(c_bitstream * packet, void * data, long data_size);
extern void start_mode_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool start_mode_decode_function(c_bitstream * packet, void * data, long data_size);
extern void synchronous_out_of_sync_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool synchronous_out_of_sync_decode_function(c_bitstream * packet, void * data, long data_size);
extern void request_campaign_quit_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool request_campaign_quit_decode_function(c_bitstream * packet, void * data, long data_size);
extern void leader_properties_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool leader_properties_decode_function(c_bitstream * packet, void * data, long data_size);
extern void synchronous_halt_state_encode_function(c_bitstream * packet, void const * data, long data_size);
extern bool synchronous_halt_state_decode_function(c_bitstream * packet, void * data, long data_size);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_GAME_H__
