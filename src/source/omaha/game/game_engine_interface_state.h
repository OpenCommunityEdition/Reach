#pragma once
#ifndef __GAME_ENGINE_INTERFACE_STATE_H__
#define __GAME_ENGINE_INTERFACE_STATE_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\emblems.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\game\megalogamengine\megalogamengine_hud_widgets.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

enum
{
    k_maximum_objective_fireteam_members = 3
};

enum e_mp_objective_fireteam_member_flags
{
    _mp_objective_fireteam_member_valid_bit = 0,
    _mp_objective_fireteam_member_unknown1_bit = 1,
    _mp_objective_fireteam_member_speaking_bit = 2,
    k_mp_objective_fireteam_member_flag_count = 3
};

enum e_game_engine_type;

enum e_mp_player_status
{
    _mp_player_status_valid_bit = 0,
    _mp_player_status_firing_bit = 1,
    _mp_player_status_in_line_of_sight_bit = 2,
    _mp_player_status_taking_damage_bit = 3,
    _mp_player_status_talking_bit = 4,
    _mp_player_status_respawning_bit = 5,
    k_mp_player_status_count = 6
};

enum e_sandbox_crosshair_state
{
    _sandbox_crosshair_no_target = 0,
    _sandbox_crosshair_valid_target,
    _sandbox_crosshair_editing_object,
    _sandbox_crosshair_invalid_target,
    k_sandbox_crosshair_state_count
};

/* ---------- definitions */

struct s_mp_objective_fireteam_member
{
    c_flags_no_init<e_mp_objective_fireteam_member_flags, unsigned char, k_mp_objective_fireteam_member_flag_count> flags; // 0x0
    long player_index; // 0x4
    c_static_wchar_string<19> name; // 0x8
    s_emblem_info emblem_info; // 0x2E
    long kills; // 0x38
    float shield_vitality; // 0x3C
    long weapon_object_index; // 0x40
    float relative_bearing; // 0x44
    long alive; // 0x48
    unsigned char pad_4C[0x50 - 0x4C];
    float respawn_progress; // 0x50
};

struct s_player_status
{
    c_flags_no_init<e_mp_player_status, unsigned char, k_mp_player_status_count> flags; // 0x0
    long player_index; // 0x4
    unsigned char m_data_08[0x0C - 0x08];
};

struct s_sandbox_interface_state
{
    e_sandbox_crosshair_state crosshair_state; // 0x0
    float budget_fraction; // 0x4
    long budget_total; // 0x8
    long budget_spent; // 0xC
};

struct game_engine_interface_state
{
    e_game_engine_type engine_type; // 0x0
    c_static_wchar_string<32> variant_name_string; // 0x4
    // firefight shows a license plate through the objective and allegiance fields below: the counts go in the icon indices
    bool objective_changed; // 0x44
    long engine_icon_index; // 0x48
    c_static_wchar_string<128> objective_title; // 0x4C
    c_static_wchar_string<128> license_plate_title; // 0x14C
    bool allegiance_valid; // 0x24C
    long allegiance_icon_index; // 0x250
    c_static_wchar_string<128> allegiance_description; // 0x254
    bool local_player_flag_14; // 0x354
    bool local_player_respawning; // 0x355
    bool respawn_failures[6]; // 0x356
    bool in_sudden_death; // 0x35C
    bool timed_game; // 0x35D
    wchar_t time_left_string[20]; // 0x35E
    bool round_starting; // 0x386
    bool friendly_score_available; // 0x387
    unsigned char pad_388[0x38C - 0x388];
    argb_color friendly_color; // 0x38C
    long friendly_score; // 0x39C
    bool enemy_score_available; // 0x3A0
    argb_color enemy_color; // 0x3A4
    long enemy_score; // 0x3B4
    long enemy_team_or_player_index; // 0x3B8
    bool friendly_over_enemy; // 0x3BC
    long score_max; // 0x3C0
    bool player_talking; // 0x3C4
    wchar_t talking_player_name[32]; // 0x3C6
    bool progress_bar_visible; // 0x406
    float progress_bar_fraction; // 0x408
    argb_color progress_bar_color; // 0x40C
    unsigned char pad_41C[0x4E0 - 0x41C];
    s_static_array<s_player_status, k_network_maximum_players_per_session> player_statuses; // 0x4E0
    unsigned char pad_5A0[0x5A4 - 0x5A0];
    s_static_array<s_mp_objective_fireteam_member, k_maximum_objective_fireteam_members> fireteam_members; // 0x5A4
    s_sandbox_interface_state sandbox; // 0x6A0
    unsigned char pad_6B0[0x6C4 - 0x6B0];
    s_megalogamengine_interface_state megalo_widgets; // 0x6C4
};

struct s_objective_status
{
    c_flags<long, unsigned long, k_network_maximum_players_per_session> player_flags;
};

/* ---------- prototypes */

extern bool game_engine_get_objective_status(e_output_user_index output_user_index, s_objective_status * status);

extern bool game_engine_get_hud_interface_state(e_output_user_index output_user_index, game_engine_interface_state * interface_state);
extern bool game_engine_minimap_available(e_output_user_index output_user_index);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_INTERFACE_STATE_H__

