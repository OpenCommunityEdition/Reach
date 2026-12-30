#pragma once
#ifndef __GAME_PLAYER_GLOBALS_H__
#define __GAME_PLAYER_GLOBALS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

#ifndef __E_PLAYER_CHARACTER_TYPE_DEFINED__
#define __E_PLAYER_CHARACTER_TYPE_DEFINED__
enum e_player_character_type
{
    _player_character_type_spartan = 0,
    _player_character_type_elite,
    _player_character_type_monitor,
    k_player_character_type_count,
};
#endif

enum e_night_vision_sound
{
    _night_vision_sound_on = 0,
    _night_vision_sound_off,
    k_night_vision_sound_count,
};

/* ---------- definitions */

struct s_game_globals_player_information
{
    float walking_speed;
    float run_forward_speed;
    float run_backward_speed;
    float run_sideways_speed;
    float run_acceleration;
    float sneak_forward_speed;
    float sneak_backward_speed;
    float sneak_sideways_speed;
    float sneak_acceleration;
    float airborne_acceleration;
    real_point3d grenade_origin;
    c_function_definition grenade_aiming;
    float first_person_idle_time[2];
    float first_person_skip_fraction;
    s_tag_reference coop_countdown_sound;
    s_tag_reference coop_respawn_sound;
    s_tag_reference coop_respawn_effect;
    s_tag_reference hologram_death_effect;
    long binoculars_zoom_count;
    float binoculars_zoom_range[2];
    s_tag_reference night_vision_sounds[k_night_vision_sound_count];
    float fire_team_objective_range;
    float fire_team_sandbox_range;
    float fire_team_cone_angle;
    float sprint_seconds_to_start;
    float sprint_seconds_to_full_speed;
    float sprint_decay_rate;
    float sprint_full_speed_multiplier;
    float sprint_turn_multiplier;
    float sprint_maximum_look_yaw_velocity;
    float sprint_maximum_look_pitch_velocity;
    float sprint_minimum_player_velocity;
    float sprint_window_length;
    long sprint_animation_stance;
};

struct s_game_globals_player_representation
{
    unsigned char flags;
    unsigned char pad_01[3];
    s_tag_reference chud_globals;
    s_tag_reference first_person_hands;
    s_tag_reference first_person_body;
    s_tag_reference third_person_unit;
    long third_person_variant;
    s_tag_reference binoculars_zoom_in_sound;
    s_tag_reference binoculars_zoom_out_sound;
    long player_information_index;
};

/* ---------- prototypes */

extern char * format_player_character_block_names(long tag_index, __int64 locator, s_tag_block * block, long block_index, char * buffer, long buffer_size);
extern void prune_player_information(s_game_globals_player_information * player_information);
extern void prune_player_representation(s_game_globals_player_representation * player_representation);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_PLAYER_GLOBALS_H__
