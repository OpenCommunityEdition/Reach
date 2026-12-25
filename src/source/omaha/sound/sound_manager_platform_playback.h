#pragma once
#ifndef __SOUND_MANAGER_PLATFORM_PLAYBACK_H__
#define __SOUND_MANAGER_PLATFORM_PLAYBACK_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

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

extern void platform_sound_synch_playback(long controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_MANAGER_PLATFORM_PLAYBACK_H__
