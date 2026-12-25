#pragma once
#ifndef __GAME_SOUND_TRANSMISSION_H__
#define __GAME_SOUND_TRANSMISSION_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\cseries\location.h"
#include "omaha\game\players.h"
#include "omaha\math\real_math.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum
{
    k_maximum_number_of_sound_transmission_rooms = 1024,
    k_maximum_number_of_game_sound_transmission_sources = 256,
};

/* ---------- definitions */

struct s_sound_source;

struct s_game_sound_transmission_source
{
    long listener_index; // 0x0
    real_point3d position; // 0x4
    float reference_distance; // 0x10
    s_location location; // 0x14
    bool ignore_position; // 0x16
    bool use_large_sound_calculation; // 0x17
    float minimum_distance; // 0x18
    long ignore_object_index; // 0x1C
    float direct_path_q; // 0x20
    float reverb_path_q; // 0x24
};

struct s_global_sound_transmission
{
    s_static_array<float, k_maximum_number_of_sound_transmission_rooms> room_occlusions; // 0x0
};

struct s_sound_transmission_listener
{
    long listener_index; // 0x0
    real_point3d position; // 0x4
    s_location location; // 0x10
};

struct s_sound_environment_propagation
{
    float exclusion; // 0x0
    float portal_occlusion; // 0x4
};

/* ---------- prototypes */

extern void game_sound_calculate_transmission(c_static_stack<s_game_sound_transmission_source, k_maximum_number_of_game_sound_transmission_sources> * transmission_sources);
extern bool sound_occluded_simply(e_output_user_index output_user_index, s_sound_source const * source, float occlusion_multiplier);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SOUND_TRANSMISSION_H__

