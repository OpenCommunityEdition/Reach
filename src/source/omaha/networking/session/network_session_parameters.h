#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_H__
#define __NETWORK_SESSION_PARAMETERS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_active_roster_join_manager.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_base.h"
#include "omaha\networking\session\network_session_parameters_game_variant.h"
#include "omaha\networking\session\network_session_parameters_generic.h"
#include "omaha\networking\session\network_session_parameters_map_variant.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\session\network_session_parameters_quality.h"
#include "omaha\networking\session\network_session_parameters_session.h"
#include "omaha\networking\session\network_session_parameters_voice.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

enum e_network_session_parameters_flags
{
    _network_session_parameters_initial_update_received_bit = 0,
    _network_session_parameters_acknowledge_initial_update_bit = 1,
    k_network_session_parameters_flags_count = 2
};

enum e_session_parameter_update_subset
{
    _session_parameter_update_subset_high_priority = 0,
    _session_parameter_update_subset_normal = 1,
    _session_parameter_update_subset_low_priority = 2,
    k_session_parameter_update_subset_count
};

enum e_session_game_start_error
{
    _session_game_start_error_none = 0,
    _session_game_start_error_hopper_specific_file_pending = 16,
    _session_game_start_error_no_map_selected = 17,
    _session_game_start_error_no_game_variant_selected = 18,
    _session_game_start_error_map_load_failure = 19,
    _session_game_start_error_map_load_precaching = 20,
    _session_game_start_error_invalid_film_selected = 21,
    _session_game_start_error_no_film_selected = 22,
    _session_game_start_error_too_many_teams = 23,
    _session_game_start_error_too_many_local_players_for_coop = 25,
    _session_game_start_error_too_many_players_for_network_coop = 26,
    _session_game_start_error_players_incompatible_for_network_coop = 27,
    _session_game_start_error_must_be_connected_to_live_in_live_lobby = 56,
    _session_game_start_error_theater_too_many_players = 59,
    _session_game_start_error_theater_must_have_hard_drive = 60,
    _session_game_start_error_theater_leader_must_be_host = 61,
    _session_game_start_error_theater_all_players_not_compatible_with_film = 62,
    _session_game_start_error_forge_too_many_players = 63,
    _session_game_start_error_user_content_not_permitted = 64,
    _session_game_start_error_coop_player_missing_hdd = 65,
    _session_game_start_error_coop_player_hdd_mismatch = 66,
    _session_game_start_error_user_controller_not_attached = 69,
    _session_game_start_error_too_many_players_for_survival = 70,
    _session_game_start_error_incoming_join_in_progress = 71,
    _session_game_start_error_map_variant_incompatible_with_game_variant = 72,
    k_session_game_start_error_count = 73
};

enum e_session_game_start_warning
{
    _session_game_start_warning_none = 0,
    _session_game_start_warning_1 = 1,
    _session_game_start_warning_2 = 2,
    k_session_game_start_warning_count = 3
};

enum e_session_game_start_status
{
    _session_game_start_status_none = 0,
    _session_game_start_status_not_pregame = 1,
    _session_game_start_status_join_in_progress = 3,
    _session_game_start_status_loading = 4,
    _session_game_start_status_ready = 5,
    _session_game_start_status_countdown = 6,
    _session_game_start_status_error = 7,
    _session_game_start_status_activities = 8,
    k_session_game_start_status_count = 9
};

enum e_network_session_map_status
{
    _network_session_map_status_none = 0,
    _network_session_map_status_failed = 1,
    _network_session_map_status_precaching = 2,
    _network_session_map_status_precached = 3,
    _network_session_map_status_loaded = 4,
    k_network_session_map_status_count = 5
};

enum e_network_session_matchmaking_hopper_flags
{
    _network_session_matchmaking_hopper_ranked_bit = 0,
    _network_session_matchmaking_hopper_arbitrated_bit = 1,
    _network_session_matchmaking_hopper_guests_allowed_bit = 2,
    _network_session_matchmaking_hopper_opponents_visible_bit = 3,
    _network_session_matchmaking_hopper_arena_lsp_stats_bit = 4,
    _network_session_matchmaking_hopper_high_score_leaderboard_bit = 5,
    _network_session_matchmaking_hopper_team_game_bit = 6,
    _network_session_matchmaking_hopper_ffa_scoring_for_leaderboard_writes_bit = 7,
    _network_session_matchmaking_hopper_restrict_open_channel_bit = 8,
    k_network_session_matchmaking_hopper_flags_count = 9
};

enum e_network_game_countdown_delayed_reason
{
    _network_game_countdown_delayed_reason_none = 0,
    _network_game_countdown_delayed_reason_waiting_on_player = 1,
    k_network_game_countdown_delayed_reason_count = 3
};

enum e_network_game_start_mode
{
    _network_game_start_mode_none = 0,
    _network_game_start_mode_custom_game = 1,
    _network_game_start_mode_matchmaking = 2,
    _network_game_start_mode_film = 3,
    k_network_game_start_mode_count = 4
};

enum e_network_session_request_campaign_quit_reason
{
    _network_session_request_campaign_quit_reason_none = 0,
    _network_session_request_campaign_quit_reason_fade_out = 1,
    k_network_session_request_campaign_quit_reason_count = 4
};

enum e_matchmaking_game_configuration_flags
{
    _matchmaking_game_configuration_auto_film_upload_bit = 0,
    k_matchmaking_game_configuration_flags_count = 1
};

/* ---------- definitions */

class c_game_variant;
class c_map_variant;

struct s_network_session_parameter_map
{
    e_campaign_id campaign_id;
    e_map_id map_id;
    char scenario_path[128];
    unsigned char campaign_progression[112];
};

struct s_network_session_parameter_game_start_status
{
    c_enum<e_session_game_start_status, char, 0, k_session_game_start_status_count> start_status;
    c_enum<e_session_game_start_warning, char, 0, k_session_game_start_warning_count> start_warning;
    unsigned char m_pad_02[2];
    c_flags<long, unsigned long, 16> player_warning_mask;
    c_enum<e_session_game_start_error, char, 0, k_session_game_start_error_count> start_error;
    unsigned char m_pad_09[3];
    c_flags<long, unsigned long, 16> player_error_mask;
    long map_load_progress;
};

struct s_network_session_matchmaking_hopper_team_data
{
    c_enum<e_game_engine_team_options_model_override_type, unsigned char, 0, 5> model_override_type;
    c_enum_no_init<e_hopper_team_allegiance, unsigned char, 0, k_hopper_team_allegiance_count> allegiance;
};

struct s_network_session_matchmaking_hopper
{
    c_flags<e_network_session_matchmaking_hopper_flags, unsigned short, k_network_session_matchmaking_hopper_flags_count> flags; // 0x00
    unsigned short identifier; // 0x02
    unsigned char xlast_index; // 0x04
    unsigned char m_pad_05[3];
    long draw_probability; // 0x08
    float beta; // 0x0C
    float tau; // 0x10
    long repeated_opponents_to_consider_for_penalty; // 0x14
    long repeated_opponents_skill_throttle_start; // 0x18
    long repeated_opponents_skill_throttle_stop; // 0x1C
    s_hopper_voting_configuration voting_configuration; // 0x20
    long pre_match_voice; // 0x3C
    long in_match_voice; // 0x40
    long post_match_voice; // 0x44
    c_enum_no_init<e_posse_formation, e_posse_formation, _posse_formation_disabled, k_posse_formation_count> posse_formation; // 0x48
    long post_match_countdown_time_seconds; // 0x4C
    c_enum<e_hopper_game_type, unsigned char, _hopper_game_type_none, k_hopper_game_type_count> game_type; // 0x50
    unsigned char m_pad_51[3];
    c_flags<e_multiplayer_team, unsigned long, 16> valid_teams; // 0x54
    s_static_array<s_network_session_matchmaking_hopper_team_data, k_multiplayer_team_count> teams; // 0x58
    c_enum<e_game_engine_team_options_model_override_type, unsigned char, 0, 5> model_override_type; // 0x68
    c_enum<e_hopper_player_investment_category, unsigned char, 0, k_hopper_player_investment_category_count> player_investment_category; // 0x69
    unsigned char m_pad_6A[2];
    long jackpot; // 0x6C
    long jackpot_seconds; // 0x70
}; // 0x74

struct s_network_session_parameter_matchmaking_game_configuration
{
    c_flags<e_matchmaking_game_configuration_flags, unsigned char, k_matchmaking_game_configuration_flags_count> flags;
    unsigned char m_pad_01[3];
    s_game_set_replicated_data game_configuration;
};

struct s_network_session_matchmaking_hopper_category
{
    unsigned short category_identifier;
    unsigned short category_image_index;
    utf8 name[32];
};

struct s_network_session_matchmaking_hopper_for_list
{
    unsigned short identifier; // 0x00
    unsigned short category_identifier; // 0x02
    unsigned char category_index; // 0x04
    unsigned char hopper_equivalency_id; // 0x05
    unsigned char m_pad_06[2];
    long hopper_image_index; // 0x08
    bool is_hopper_visible; // 0x0C
    bool is_hopper_playable; // 0x0D
    bool is_skill_visible; // 0x0E
    unsigned char field_0F;
    c_enum<e_hopper_game_type, unsigned char, _hopper_game_type_none, k_hopper_game_type_count> game_type; // 0x10
    c_enum<e_hopper_player_investment_category, unsigned char, 0, k_hopper_player_investment_category_count> player_investment_category; // 0x11
    utf8 name[34]; // 0x12
}; // 0x34

struct s_network_session_matchmaking_hopper_list
{
    e_network_file_load_status hopper_load_status;
    long session_membership_version;
    long arena_season;
    c_flags<unsigned char, unsigned short, 16> visible_category_mask;
    unsigned char m_pad_0E[0x02];
    long category_count;
    s_network_session_matchmaking_hopper_category hopper_categories[16];
    long count;
    s_network_session_matchmaking_hopper_for_list entries[32];
};

struct s_network_session_parameter_countdown_timer
{
    long countdown_timer;
    e_network_game_countdown_delayed_reason countdown_delayed_reason;
    long countdown_delayed_timer;
    s_player_identifier countdown_delayed_culprit;
    bool countdown_running;
};

struct s_network_session_parameter_request_campaign_quit
{
    e_network_session_request_campaign_quit_reason reason;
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

class c_network_session_parameter_life_cycle :
    public c_generic_network_session_parameter<s_network_session_parameter_life_cycle>
{
public:
    bool set_state(e_life_cycle_state state);
    bool set_mode(e_life_cycle_mode mode);
    bool increment_state_token(void);
    bool set_disbanding(e_life_cycle_disbanding_reason disbanding_reason);

private:
    void increment_state_token_internal(void);
};

class c_network_session_parameter_ui_game_mode :
    public c_generic_network_session_parameter_data<e_gui_game_mode>
{
public:
    e_gui_game_mode const * get(void) const;
    bool set(e_gui_game_mode mode);
    bool request_change(e_gui_game_mode mode);

private:
    virtual bool handle_change_request_payload(void const * payload);
    void clear_session_parameters_for_ui_mode_transition(void);
};

struct s_network_session_parameter_initial_participants
{
    bool initial_participants_exist;
    union
    {
        game_machine_options initial_machines;
        struct
        {
            unsigned long machine_valid_mask;
            s_machine_identifier machine_identifiers[16];
            bool local_machine_exists;
            s_machine_identifier local_machine_identifier;
            unsigned char pad_6B;
        };
    };
    game_player_options initial_players[k_maximum_players];
};

class c_network_session_parameter_initial_participants :
    public c_generic_network_session_parameter_data<s_network_session_parameter_initial_participants>
{
public:
    bool get(game_machine_options const ** machine_options, game_player_options const ** player_options) const;
    bool set(game_machine_options const * machine_options, game_player_options const * player_options);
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

struct s_network_session_parameter_synchronous_out_of_sync
{
    bool out_of_sync;
    bool determinism_failure;
};

enum e_parameter_change_request_source
{
    _parameter_change_request_source_peer = 0,
    _parameter_change_request_source_leader = 1,
    k_parameter_change_request_source_count
};

struct s_network_message_parameters_update;
struct s_network_message_parameters_request;
class c_network_channel_manager;

class c_network_session_parameters
{
public:
    c_network_session_parameters(void);
    void initialize(c_network_session * session, c_network_channel_manager * channel_manager);
    void clear(void);
    void clear_parameter(e_network_session_parameter_type parameter_type);
    void clear_parameters_with_mask(t_network_session_parameter_mask parameter_mask);
    void transition_state(bool is_host);
    void set_transmission_periods(e_network_session_parameter_type parameter_type, float a2, float a3);
    t_network_session_parameter_mask get_outstanding_parameter_update_mask_for_peer(long peer_index) const;
    bool parameters_valid(t_network_session_parameter_mask parameter_mask) const;
    bool parameter_transmitted_to_peers(e_network_session_parameter_type parameter_type) const;
    bool parameters_transmitted_to_peers(t_network_session_parameter_mask parameter_mask) const;
    bool parameter_outgoing_change_request(e_network_session_parameter_type parameter_type) const;
    bool parameter_incoming_change_request(e_network_session_parameter_type parameter_type) const;

private:
    char const * get_session_description(void) const;
    void check_to_send_updates(void);
    void check_to_send_change_requests(void);
    void register_parameters(void);
    void check_parameter_registration(void);
    void add_parameters_to_update(long peer_index, e_session_parameter_update_subset update_subset, bool suppress_chunked_parameters, unsigned char * parameter_update_payload, long maximum_update_size, t_network_session_parameter_mask * parameters_update_mask_out, long * parameter_update_size_out);
    bool parameters_handle_update(t_network_session_parameter_mask update_parameter_mask, unsigned char const * update, long update_max_size, long * updated_size_out, t_network_session_parameter_mask * handled_update_mask_out);
    void check_to_send_normal_update_for_peer(long peer_index);
    void check_to_send_low_priority_update_for_peer(long peer_index);
    void finalize_and_send_update_to_peer(long peer_index, s_network_message_parameters_update * parameters_update_message, t_network_session_parameter_mask parameters_update_mask, t_network_session_parameter_mask parameters_clear_mask, bool low_priority);
    t_network_session_parameter_mask build_update_for_peer(long peer_index, e_session_parameter_update_subset update_subset, bool suppress_chunked_parameters, s_network_message_parameters_update * parameters_update_message);
    t_network_session_parameter_mask build_clear_mask_for_peer(long peer_index);

public:
    bool initial_update_received(void) const;
    void set_initial_update_received(void);
    void update(void);
    t_network_session_parameter_mask get_valid_parameter_mask(void) const;
    bool parameter_valid(e_network_session_parameter_type type) const;
    bool handle_update(s_network_message_parameters_update const * message);
    bool handle_change_request(e_parameter_change_request_source source, s_network_message_parameters_request const * message, long peer_index);
    void reset_peer_state(long peer_index);

    struct s_network_session_parameters_internal
    {
        c_network_session_parameter_session_size session_size; // 0x00000
        c_network_session_parameter_life_cycle life_cycle; // 0x00080
        c_generic_network_session_parameter<s_network_session_privacy_mode> privacy_mode; // 0x00108
        c_network_session_parameter_ui_game_mode ui_game_mode; // 0x00180
        c_generic_network_session_parameter<s_network_session_parameter_map> map; // 0x001F8
        c_network_session_parameter_initial_participants initial_participants; // 0x00458
        c_generic_network_session_parameter<unsigned __int64> game_instance; // 0x026A8
        c_generic_network_session_parameter<unsigned long> random_seed; // 0x02728
        c_generic_network_session_parameter<e_language> language; // 0x027A0
        c_generic_network_session_parameter<long> determinism_version; // 0x02818
        c_generic_network_session_parameter<e_network_game_simulation_protocol> simulation_protocol; // 0x02890
        c_generic_network_session_parameter<e_campaign_difficulty_level> campaign_difficulty; // 0x02908
        c_generic_network_session_parameter<c_flags<e_game_skulls, unsigned long, k_game_skulls_count> > campaign_active_skulls; // 0x02980
        c_generic_network_session_parameter<e_campaign_metagame_scoring> campaign_metagame_scoring; // 0x029F8
        c_generic_network_session_parameter<short> campaign_insertion_point; // 0x02A70
        c_generic_network_session_parameter<e_network_game_start_mode> start_mode; // 0x02AE4
        c_network_session_parameter_game_variant game_variant; // 0x02B5C
        c_network_session_parameter_map_variant map_variant; // 0x2BC48
        c_generic_network_session_parameter<s_saved_film_description> saved_film_description; // 0x5508C
        c_generic_network_session_parameter<s_network_session_parameter_game_start_status> game_start_status; // 0x55544
        c_network_session_parameter_countdown_timer countdown_timer; // 0x555DC
        c_generic_network_session_parameter<s_network_session_remote_session_join_data> requested_remote_join_data; // 0x55680
        c_generic_network_session_parameter<s_network_session_remote_session_join_data> remote_join_data; // 0x557B0
        c_generic_network_session_parameter<s_network_active_roster_outgoing_join_request> active_roster_outgoing_join_request; // 0x558E0
        c_generic_network_session_parameter<s_network_active_roster_outgoing_join_session_data> active_roster_outgoing_join_data; // 0x55990
        c_generic_network_session_parameter<s_network_active_roster_incoming_join_session_data> active_roster_incoming_join_data; // 0x57F40
        c_generic_network_session_parameter<unsigned __int64> matchmaking_arbitration_nonce; // 0x57FC8
        c_generic_network_session_parameter<bool> matchmaking_host_selected; // 0x58048
        c_generic_network_session_parameter<s_network_session_matchmaking_hopper_list> matchmaking_hopper_list; // 0x580BC
        c_generic_network_session_parameter<unsigned short> matchmaking_requested_hopper; // 0x592DC
        c_generic_network_session_parameter<s_network_session_matchmaking_hopper> matchmaking_hopper; // 0x59350
        c_generic_network_session_parameter<bool> end_game; // 0x594A8
        c_generic_network_session_parameter<bool> matchmaking_abort_requested; // 0x5951C
        c_generic_network_session_parameter<t_matchmaking_preference_flags> matchmaking_search_preference; // 0x59590
        c_generic_network_session_parameter<s_replicated_life_cycle_matchmaking_progress> matchmaking_progress; // 0x59604
        c_generic_network_session_parameter<s_replicated_life_cycle_matchmaking_progress_search_criteria> matchmaking_progress_search_criteria; // 0x596E4
        c_generic_network_session_parameter<unsigned long> matchmaking_assembly_peer_evict_mask; // 0x5977C
        c_network_session_parameter_matchmaking_rematch_data matchmaking_rematch_data; // 0x597F4
        c_generic_network_session_parameter<s_matchmaking_single_hopper_statistics> matchmaking_hopper_statistics; // 0x5A0EC
        c_generic_network_session_parameter<long> matchmaking_tip; // 0x5A16C
        c_generic_network_session_parameter<s_network_session_parameter_synchronous_out_of_sync> synchronous_out_of_sync; // 0x5A1E4
        c_network_session_parameter_session_messaging session_messaging; // 0x5A258
        c_network_session_parameter_matchmaking_voting_results matchmaking_voting_results; // 0x5A2E0
        c_generic_network_session_parameter<s_network_session_parameter_matchmaking_voting_rounds> matchmaking_voting_rounds; // 0x5A380
        c_generic_network_session_parameter<s_network_session_parameter_matchmaking_voting_descriptions> matchmaking_voting_description; // 0x5B7C0
        c_generic_network_session_parameter<s_network_session_parameter_matchmaking_game_configuration> matchmaking_game_configuration; // 0x5BA28
        c_generic_network_session_parameter<s_network_session_parameter_request_campaign_quit> request_campaign_quit; // 0x5BAC8
        c_generic_network_session_parameter<s_network_session_parameter_leader_properties> leader_properties; // 0x5BB48
        c_generic_network_session_parameter<s_network_session_parameter_synchronous_halt_state> synchronous_halt_state; // 0x5BC38
        c_generic_network_session_parameter<s_network_session_parameter_speculative_migration> speculative_migration; // 0x5BD38
        c_network_session_parameter_voice voice; // 0x5BDB8
        c_generic_network_session_parameter<s_network_session_parameter_scoreboard_quality> scoreboard_quality; // 0x5C0A8
        c_network_session_parameter_live_quality live_quality; // 0x5C198
    } m_parameters;
    c_network_session * m_session; // 0x5C408
    c_network_channel_manager * m_channel_manager; // 0x5C40C
    s_static_array<c_network_session_parameter_base *, k_network_session_parameter_type_count> m_parameter_interfaces; // 0x5C410
    c_flags<e_network_session_parameters_flags, unsigned long, k_network_session_parameters_flags_count> m_flags; // 0x5C4E4
    c_flags<long, unsigned long, 16> m_peer_initial_update_sent_flags; // 0x5C4E8
    c_flags<long, unsigned long, 16> m_peer_initial_update_acknowledged_flags; // 0x5C4EC
};

/* ---------- prototypes */

extern void network_session_parameters_register_parameter_type_collection(class c_network_session_parameter_type_collection * session_parameter_types);

/* ---------- globals */

extern class c_network_session_parameter_type_collection * g_network_session_parameter_type_collection;

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_H__
