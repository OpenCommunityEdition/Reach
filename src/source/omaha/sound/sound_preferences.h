#pragma once
#ifndef __SOUND_PREFERENCES_H__
#define __SOUND_PREFERENCES_H__

/* ---------- headers */

#include "omaha\sound\game_sound_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_sound_preferences
{
    short physical_source_counts[k_number_of_sound_channel_types];
    short virtual_source_counts[k_number_of_sound_channel_types];
    short physical_3d_voice_count;
    float speed_of_sound;
};

/* ---------- prototypes */

extern void read_sound_preferences(s_sound_preferences const ** preferences);
extern void write_sound_preferences(void);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_PREFERENCES_H__

