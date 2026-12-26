#pragma once
#ifndef __INCIDENT_H__
#define __INCIDENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\sliding_window.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

/* built-in incidents (string id namespace 15) */
enum
{
    k_first_built_in_incident = 0x1DFFFF,
    _string_id_incident_kill = 0x1E0000,
    _string_id_incident_assist = 0x1E0001,
    _string_id_incident_death = 0x1E0002,
    _string_id_incident_suicide = 0x1E0003,
    _string_id_incident_kill_betrayal = 0x1E0004,
    _string_id_incident_guardian_kill = 0x1E0005,
    _string_id_incident_wildlife_kill = 0x1E0006,
    _string_id_incident_enemy_vehicle_kill = 0x1E0007,
    _string_id_incident_player_quit = 0x1E0008,
    _string_id_incident_player_joined = 0x1E0009,
    _string_id_incident_player_rejoined = 0x1E000A,
    _string_id_incident_player_switched_team = 0x1E000B,
    _string_id_incident_sticky_grenade_kill = 0x1E000C,
    _string_id_incident_shotgun_kill_sword = 0x1E000D,
    _string_id_incident_kill_from_the_grave = 0x1E000E,
    _string_id_incident_driver_assist_gunner = 0x1E000F,
    _string_id_incident_driver_assist_death = 0x1E0010,
    _string_id_incident_highjack = 0x1E0011,
    _string_id_incident_skyjack = 0x1E0012,
    _string_id_incident_killjoy = 0x1E0013,
    _string_id_incident_extermination = 0x1E0014,
    _string_id_incident_finishing_move_kill = 0x1E0015,
    _string_id_incident_assassination_kill = 0x1E0016,
    _string_id_incident_splatter_kill = 0x1E0017,
    _string_id_incident_melee_kill = 0x1E0018,
    _string_id_incident_headshot_kill = 0x1E0019,
    _string_id_incident_revenge_kill = 0x1E001A,
    _string_id_incident_round_over = 0x1E001B,
    _string_id_incident_30_minutes_remaining = 0x1E001C,
    _string_id_incident_15_minutes_remaining = 0x1E001D,
    _string_id_incident_5_minutes_remaining = 0x1E001E,
    _string_id_incident_1_minute_remaining = 0x1E001F,
    _string_id_incident_30_seconds_remaining = 0x1E0020,
    _string_id_incident_10_seconds_remaining = 0x1E0021,
    _string_id_incident_game_over = 0x1E0022,
    _string_id_incident_player_booted_player = 0x1E0023,
    _string_id_incident_first_blood = 0x1E0024,
    _string_id_incident_perfection = 0x1E0025,
    _string_id_incident_player_spawn = 0x1E0026,
    _string_id_incident_team_ten_seconds_to_win = 0x1E0027,
    _string_id_incident_ten_seconds_to_win = 0x1E0028,
    _string_id_incident_team_half_minute_to_win = 0x1E0029,
    _string_id_incident_half_minute_to_win = 0x1E002A,
    _string_id_incident_team_one_minute_to_win = 0x1E002B,
    _string_id_incident_one_minute_to_win = 0x1E002C,
    _string_id_incident_teleporter_used = 0x1E002D,
    _string_id_incident_teleporter_blocked = 0x1E002E,
    _string_id_incident_respawn_tick = 0x1E002F,
    _string_id_incident_respawn_final_tick = 0x1E0030,
    _string_id_incident_gained_team_lead = 0x1E0031,
    _string_id_incident_gained_lead = 0x1E0032,
    _string_id_incident_lost_team_lead = 0x1E0033,
    _string_id_incident_lost_lead = 0x1E0034,
    _string_id_incident_tied_team_leader = 0x1E0035,
    _string_id_incident_tied_leader = 0x1E0036,
    _string_id_incident_forge_theoretical_object_limit_reached = 0x1E0037,
    _string_id_incident_forge_cannot_place_object = 0x1E0038,
    _string_id_incident_campaign_level_completed = 0x1E0039,
    _string_id_incident_campaign_level_completed_deathless = 0x1E003A,
    _string_id_incident_hero = 0x1E003B,
    _string_id_incident_boarded_vehicle = 0x1E003C,
    _string_id_incident_wingman_spawn = 0x1E003D,
    _string_id_incident_close_call = 0x1E003E,
    _string_id_incident_emp_assist = 0x1E003F,
    _string_id_incident_second_wind = 0x1E0040,
    _string_id_incident_avenged = 0x1E0041,
    _string_id_incident_avenger = 0x1E0042,
    _string_id_incident_life_saved = 0x1E0043,
    _string_id_incident_lifesaver = 0x1E0044,
    _string_id_incident_terminal_velocity_assassination = 0x1E0045,
    _string_id_incident_recharge_health = 0x1E0046,
    _string_id_incident_survival_skull_iron = 0x1E0047,
    _string_id_incident_survival_skull_black_eye = 0x1E0048,
    _string_id_incident_survival_skull_tough_luck = 0x1E0049,
    _string_id_incident_survival_skull_catch = 0x1E004A,
    _string_id_incident_survival_skull_fog = 0x1E004B,
    _string_id_incident_survival_skull_famine = 0x1E004C,
    _string_id_incident_survival_skull_thunderstorm = 0x1E004D,
    _string_id_incident_survival_skull_tilt = 0x1E004E,
    _string_id_incident_survival_skull_mythic = 0x1E004F,
    _string_id_incident_survival_skull_assassin = 0x1E0050,
    _string_id_incident_survival_skull_blind = 0x1E0051,
    _string_id_incident_survival_skull_superman = 0x1E0052,
    _string_id_incident_survival_skull_grunt_birthday_party = 0x1E0053,
    _string_id_incident_survival_skull_iwhbyd = 0x1E0054,
    _string_id_incident_survival_skull_red = 0x1E0055,
    _string_id_incident_survival_skull_yellow = 0x1E0056,
    _string_id_incident_survival_skull_blue = 0x1E0057,
    _string_id_incident_survival_skull_activation_finished = 0x1E0058,
    _string_id_incident_survival_skull_single = 0x1E0059,
    _string_id_incident_survival_skulls_multiple = 0x1E005A,
    _string_id_incident_survival_set_completed = 0x1E005B,
    _string_id_incident_survival_set_completed_deathless = 0x1E005C,
    _string_id_incident_survival_full_round_completed = 0x1E005D,
    _string_id_incident_survival_full_round_completed_deathless = 0x1E005E,
    _string_id_incident_survival_wave_completed = 0x1E005F,
    _string_id_incident_survival_wave_completed_deathless = 0x1E0060,
    k_built_in_incident_count
};

enum
{
    k_maximum_suppressed_incidents = 10,
    k_maximum_queued_incidents = 100,
    k_maximum_incident_accumulators = 300,
    k_incident_history_size = 1000,
    k_maximum_network_queued_incidents = 256,
    k_network_incident_outgoing_window_size = 128
};

enum e_suppressed_incident_flags
{
    _suppressed_incident_cause_player_bit = 0,
    _suppressed_incident_effect_player_bit = 1,
    _suppressed_incident_cause_team_bit = 2,
    _suppressed_incident_effect_team_bit = 3,
    _suppressed_incident_medal_display_bit = 4,
    _suppressed_incident_medal_stats_bit = 5,
    k_suppressed_incident_flag_count = 6
};

enum e_incident_special_kill_type
{
    _incident_special_kill_headshot = 0,
    _incident_special_kill_grenade_stick = 1,
    _incident_special_kill_stealth_kill = 2,
    _incident_special_kill_fancy_assassination = 3,
    _incident_special_kill_superdetonation = 4,
    _incident_special_kill_emp_kill = 5,
    _incident_special_kill_melee = 6,
    _incident_special_kill_collision = 7,
    _incident_special_kill_leader_killed = 8,
    _incident_special_kill_team_elimination_kill = 9,
    _incident_special_kill_ffa_elimination_kill = 10,
    k_incident_special_kill_type_count = 11
};

enum e_incident_accumulator_reset
{
    _incident_accumulator_reset_four_seconds_since_last_event = 0,
    _incident_accumulator_reset_player_death = 1,
    _incident_accumulator_reset_round_over = 2,
    _incident_accumulator_reset_game_over = 3,
    k_incident_accumulator_reset_count = 4
};

enum e_network_queued_incident_flag
{
    _network_queued_incident_pending_bit = 0,
    _network_queued_incident_use_long_delay_bit = 1,
    k_network_queued_incident_flag_count = 2
};

/* ---------- definitions */

class c_bitstream;
struct s_incident_definition;
struct s_specialized_incident_object_properties_definition;

typedef c_flags<e_suppressed_incident_flags, unsigned char, k_suppressed_incident_flag_count> t_suppressed_incident_flags;
typedef c_flags<e_incident_special_kill_type, unsigned long, k_incident_special_kill_type_count> t_incident_special_kill_flags;

struct s_incident_metadata
{
    long cause_player_index; // 0x0
    long cause_object_index; // 0x4
    long effect_player_index; // 0x8
    long effect_object_index; // 0xC
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> cause_team_index; // 0x10
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> effect_team_index; // 0x11
    s_damage_reporting_info damage_reporting_info; // 0x12
    t_incident_special_kill_flags special_kill_flags; // 0x14
    unsigned short custom_value; // 0x18
}; // 0x1C

struct s_incident_networked
{
    void encode(c_bitstream * packet, bool is_replicated) const;
    bool decode(c_bitstream * packet, bool is_replicated);

    long incident_name; // 0x0
    t_suppressed_incident_flags suppressed_flags; // 0x4
    s_incident_metadata metadata; // 0x8
    long incident_identifier; // 0x24
}; // 0x28

struct s_network_queued_incident : s_incident_networked
{
    long queued_game_time; // 0x28
    c_flags<e_network_queued_incident_flag, unsigned char, k_network_queued_incident_flag_count> flags; // 0x2C
}; // 0x30

class c_incident_networking
{
public:
    c_incident_networking(void);
    void reset(void);
    void queue_and_network_incident(long incident_name, t_suppressed_incident_flags const & suppressed_flags, s_incident_metadata const & metadata, s_incident_definition const * incident_definition);
    void handle_incident_from_network(s_incident_networked const * incident);
    void dispatch_queued_incidents(bool dispatch_immediately);
    void promote_to_authority(void);
    void notify_player_deleted(long player_index);
    void notify_player_changed_indices(long old_player_index, long new_player_index);

private:
    void postprocess_networked_incident_after_queue_insertion(s_network_queued_incident * queued_incident);
    void close_window_as_far_as_possible(c_sliding_window * window);
    long minimally_offset_sequence_number_from_sequence_identifier(long sequence_identifier) const;
    static long sequence_identifier_from_sequence_number(long sequence_number);

    s_static_array<s_network_queued_incident, k_maximum_network_queued_incidents> m_queued_incidents; // 0x0
    c_sliding_window m_outgoing_window; // 0x3000
    c_sliding_window m_incoming_window; // 0x301C
    bool m_waiting_for_first_incident; // 0x3038
}; // 0x303C

struct s_active_incident_definition_identifier
{
    static long const k_maximum_active_incidents = 700;

    long incident_name; // 0x0
    long incident_globals_index; // 0x4
    long incident_index; // 0x8
}; // 0xC

struct s_suppressed_incident
{
    long incident_name; // 0x0
    t_suppressed_incident_flags suppressed_flags; // 0x4
}; // 0x8

struct s_incident_with_metadata
{
    long incident_name; // 0x0
    s_incident_metadata metadata; // 0x4
}; // 0x20

struct s_incident_accumulator
{
    long incident_name; // 0x0
    long player_index; // 0x4
    long counts[k_incident_accumulator_reset_count]; // 0x8, by e_incident_accumulator_reset
    long last_increment_time; // 0x18
}; // 0x1C

struct s_incident_history_entry
{
    s_incident_with_metadata incident; // 0x0
    unsigned char m_unknown_20[0x24 - 0x20];
}; // 0x24

struct s_incident_globals
{
    bool paused; // 0x0
    long active_incident_definition_count; // 0x4
    s_static_array<s_active_incident_definition_identifier, s_active_incident_definition_identifier::k_maximum_active_incidents> active_incident_definitions; // 0x8
    long suppressed_incident_count; // 0x20D8
    s_static_array<s_suppressed_incident, k_maximum_suppressed_incidents> suppressed_incidents; // 0x20DC
    long queued_incident_count; // 0x212C
    s_static_array<s_incident_with_metadata, k_maximum_queued_incidents> queued_incidents; // 0x2130
    long incident_accumulator_count; // 0x2DB0
    s_static_array<s_incident_accumulator, k_maximum_incident_accumulators> incident_accumulators; // 0x2DB4
    long incident_history_index; // 0x4E84
    s_static_array<s_incident_history_entry, k_incident_history_size> incident_history; // 0x4E88
    c_incident_networking networking; // 0xDB28
    bool temporarily_disable_networking; // 0x10B64
    s_static_array<long, k_number_of_controllers> cookie_totals_at_game_start; // 0x10B68
}; // 0x10B78

/* ---------- prototypes */

extern void submit_incident_with_cause_player(long incident_name, long cause_player_index);
extern void submit_incident(long incident_name);
extern void incident_initialize_for_saved_game(long game_state_proc_flags);
extern void incident_metadata_initialize(s_incident_metadata * metadata);
extern void incident_metadata_set_cause_data_from_player(long player_index, s_incident_metadata * metadata);
extern void submit_incident(long incident_name, s_incident_metadata const & metadata);
extern void submit_incident_local_only(long incident_name, s_incident_metadata const & metadata);
extern void incident_metadata_set_cause_data_from_object(long object_index, s_incident_metadata * metadata);
extern void incident_metadata_set_effect_data_from_object(long object_index, s_incident_metadata * metadata);
extern void incident_event_with_information(e_event_level event_level, char const * description, long incident_name, s_incident_metadata const & metadata);
extern void incident_metadata_set_effect_data_from_player(long player_index, s_incident_metadata * metadata);
extern void incident_metadata_set_cause_data_from_team(e_multiplayer_team team_index, s_incident_metadata * metadata);
extern void incident_metadata_set_effect_data_from_team(e_multiplayer_team team_index, s_incident_metadata * metadata);
extern void submit_incident_content_defined(long incident_name, s_incident_metadata const & metadata);
extern long incident_get_player_kills_in_a_row(long player_index);

extern void __tls_set_g_incident_globals_allocator(void * new_address);
extern void incident_initialize(void);
extern void incident_dispose(void);
extern void incident_initialize_for_new_map(void);
extern void incident_dispose_from_old_map(void);
extern void incident_update(void);
extern void incident_update_player(long player_index);
extern void incident_notify_player_deleted(long player_index);
extern void incident_notify_player_changed_indices(long old_player_index, long new_player_index);
extern void incident_promote_to_authority(void);
extern bool incident_get_paused(void);
extern void incident_set_paused(bool paused);
extern void incident_submit_from_network(s_incident_networked const * incident);
extern s_incident_definition const * incident_globals_find_incident_by_name(long incident_name);
extern void incident_metadata_set_cause_data_from_object_and_player(long object_index, long player_index, s_incident_metadata * metadata);
extern void incident_metadata_set_effect_data_from_object_and_player(long object_index, long player_index, s_incident_metadata * metadata);
extern void incident_metadata_set_cause_data_from_effect_data(s_incident_metadata * metadata, s_incident_metadata const * source_metadata);
extern void incident_metadata_set_effect_data_from_cause_data(s_incident_metadata * metadata, s_incident_metadata const * source_metadata);
extern void incident_metadata_set_cause_data_from_team(e_multiplayer_team team, s_incident_metadata * metadata);
extern void incident_metadata_set_effect_data_from_team(e_multiplayer_team team, s_incident_metadata * metadata);
extern void incident_metadata_set_damage_reporting_info(s_damage_reporting_info const & damage_reporting_info, s_incident_metadata * metadata);
extern void incident_metadata_set_special_kill_flags(t_incident_special_kill_flags const & special_kill_flags, s_incident_metadata * metadata);
extern void submit_incident_for_campaign_team(long incident_name, e_campaign_team campaign_team);
extern void submit_incident_with_cause_team(long incident_name, e_multiplayer_team cause_team);
extern void submit_incident_with_cause_player_and_effect_player(long incident_name, long cause_player_index, long effect_player_index);
extern void submit_incident_with_cause_player_and_effect_team(long incident_name, long cause_player_index, e_multiplayer_team effect_team);
extern void submit_incident_with_cause_team_and_effect_player(long incident_name, e_multiplayer_team cause_team, long effect_player_index);
extern void submit_incident_with_cause_team_and_effect_team(long incident_name, e_multiplayer_team cause_team, e_multiplayer_team effect_team);
extern void incident_player_kill(long nullable_strong_killing_player_index, long nullable_strong_killing_object_index, c_game_team const & killing_team, long strong_dead_object_index, s_damage_reporting_info const & damage_reporting_info, bool killer_dealt_final_blow, bool betrayal, bool suppress_friendly_fire_incidents);
extern void incident_process_kill(long strong_dead_object_index, long nullable_strong_killing_player_index, long nullable_strong_killing_object_index, c_game_team const & killing_team, s_damage_reporting_info const & damage_reporting_info, float damage_amount, bool suppress_friendly_fire_incidents);
extern void incident_identifier_encode(c_bitstream * packet, long incident_identifier);
extern bool incident_identifier_decode(c_bitstream * packet, long * out_incident_identifier);
extern void incident_handle_script_verification(void);
extern void bug_now_on_next_kill(char const * bug_text);
extern long player_rewards_get_cookie_total_for_game(e_controller_index controller_index);
extern bool player_holding_achievement_oddball(long player_index);

/* used only by incident.cpp */
extern bool incident_definition_identifier_compare(void const * a, void const * b, void const * context);
extern long compare_incident_identifier(void const * key, void const * element, void const * context);
extern void incident_handle_incident_internal(long incident_name, s_incident_metadata const & metadata);
extern void increment_incident_accumulators(long player_index, long incident_name);
extern void process_incidents(void);
extern void dispatch_incident_begin(void);
extern void dispatch_incident(long incident_name, t_suppressed_incident_flags const & suppressed_flags, s_incident_metadata const & metadata);
extern void dispatch_incident_end(void);
extern void display_incident_begin(void);
extern void display_incident_client_responses(long incident_name, t_suppressed_incident_flags const & suppressed_flags, s_incident_metadata const & metadata);
extern void display_incident_end(void);
extern long incident_accumulator_get(long player_index, long incident_name);
extern long incident_accumulator_get_or_create(long player_index, long incident_name);
extern void delete_incident_accumulator(long accumulator_index);
extern void enqueue_incident(long incident_name, s_incident_metadata const & metadata);
extern void add_suppressed_incident(long incident_name, t_suppressed_incident_flags const & suppressed_flags);
extern bool incident_test_object_properties(long object_index, s_specialized_incident_object_properties_definition const * properties, bool already_matched);
extern void enqueue_incident_if_specialized(s_incident_definition const * incident_definition, long incident_name, s_incident_metadata const & metadata);
extern void enqueue_incident_if_accumulated(s_incident_definition const * incident_definition, long incident_name, s_incident_metadata const & metadata);
extern void add_incident_to_queue(long incident_name, s_incident_metadata const & metadata);
extern bool game_team_from_object_and_player(long object_index, long player_index, c_game_team const ** out_team);
extern e_multiplayer_team multiplayer_team_from_object_and_player(long object_index, long player_index);
extern void incident_metadata_set_data_from_object_and_player_internal(long object_index, long player_index, long * out_metadata_object, long * out_metadata_player, c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> * out_metadata_multiplayer_team);
extern void incident_player_kill_add_built_in_specialized_incidents(long incident_name, long killing_object_index, long killing_player_index, c_game_team const & killing_team, long dead_player_index, long dead_object_index, bool betrayal, s_incident_metadata const & metadata, t_incident_special_kill_flags const & special_kill_flags, e_damage_reporting_type damage_reporting_type, bool killer_dealt_final_blow);
extern void send_incident_to_clients(s_incident_networked const * incident, bool send_to_everyone);
extern void incident_build_player_response_list(s_incident_networked const * incident, long * player_response_list, long player_response_list_max_count, long * out_player_response_count);

/* ---------- globals */

extern __declspec(thread) s_incident_globals * incident_globals;
extern t_restricted_allocation_manager<1, NULL, NULL, &__tls_set_g_incident_globals_allocator> g_incident_globals_allocator;
extern bool g_assert_on_weak_damage_owner_code;
extern bool g_guardian_kills_awarded_to_most_damage;

/* ---------- public code */

#endif // __INCIDENT_H__
