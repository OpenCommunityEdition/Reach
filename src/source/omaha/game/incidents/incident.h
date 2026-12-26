#pragma once
#ifndef __INCIDENT_H__
#define __INCIDENT_H__

/* ---------- headers */

#include "omaha\game\incidents\incident_definitions.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\game_allegiance.h"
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

/* ---------- definitions */

struct s_incident_metadata
{
    long cause_player_index; // 0x0
    long cause_object_index; // 0x4
    long effect_player_index; // 0x8
    long effect_object_index; // 0xC
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> cause_multiplayer_team; // 0x10
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> effect_multiplayer_team; // 0x11
    s_damage_reporting_info damage_reporting_info; // 0x12
    t_incident_special_kill_flags special_kill_type_flags; // 0x14
    unsigned short custom_value; // 0x18
}; // 0x1C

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

/* ---------- globals */

/* ---------- public code */

#endif // __INCIDENT_H__
