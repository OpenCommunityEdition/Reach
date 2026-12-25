#pragma once
#ifndef __SOUND_PREFERENCES_H__
#define __SOUND_PREFERENCES_H__

/* ---------- headers */

/* ---------- constants */

enum e_sound_channel_source
{
    _sound_channel_source_mono = 0,
    _sound_channel_source_stereo,
    _sound_channel_source_quad,
    _sound_channel_source_5_dot_1,
    _sound_channel_source_codec,
    k_number_of_sound_channel_sources,
};

/* ---------- definitions */

struct s_sound_preferences
{
    short physical_source_counts[k_number_of_sound_channel_sources];
    short virtual_source_counts[k_number_of_sound_channel_sources];
    short physical_3d_voice_count;
    float speed_of_sound;
};

/* ---------- prototypes */

extern void read_sound_preferences(s_sound_preferences const ** preferences);
extern void write_sound_preferences(void);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_PREFERENCES_H__

