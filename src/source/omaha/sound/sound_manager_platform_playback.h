#pragma once
#ifndef __SOUND_MANAGER_PLATFORM_PLAYBACK_H__
#define __SOUND_MANAGER_PLATFORM_PLAYBACK_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_game_sound_platform_playback_type
{
    _game_sound_platform_playback_tag = 0,
    _game_sound_platform_playback_global,
    _game_sound_platform_playback_scenario,
    _game_sound_platform_playback_suppress,
    k_number_of_game_sound_platform_playback_types,
};

enum
{
    k_game_sound_platform_playback_index_bits = 30,
};

/* ---------- definitions */

struct s_platform_sound_playback_definition;

struct s_platform_sound_voice_update_definition
{
    long listener_index;
    unsigned long flags;
    real_point3d position;
    vector3d velocity;
    vector3d forward;
    vector3d up;
};

/* ---------- prototypes */

extern long game_sound_find_platform_playback_by_label(long playback_label);
extern long game_sound_get_platform_playback_label(long playback_designator);
extern s_platform_sound_playback_definition const * game_sound_get_platform_playback_definition(long definition_index, long playback_designator);
extern s_platform_sound_playback_definition const * game_sound_get_default_platform_playback_definition(long definition_index);

extern void platform_sound_synch_playback(long controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_MANAGER_PLATFORM_PLAYBACK_H__
