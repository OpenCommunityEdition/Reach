#pragma once
#ifndef __SOUND_VOICE_MANAGER_XENON_H__
#define __SOUND_VOICE_MANAGER_XENON_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_first_player_spatial_hardware_voice_index = 196,
};

/* ---------- definitions */

struct s_sound_preferences;
struct sound_datum;

/* ---------- prototypes */

extern bool sound_voice_manager_initialize(s_sound_preferences const * preferences);
extern void sound_voice_manager_initialize_for_new_structure_bsp(void);
extern void sound_voice_manager_dispose_from_old_map(void);
extern void sound_voice_manager_dispose(void);
extern long sound_voice_manager_find_or_create_voice(sound_datum const * sound, short hardware_voice_index);
extern short sound_voice_manager_get_hardware_voice(long voice_index);
extern short sound_voice_manager_get_player_spatial_voice(long player_index);
extern bool sound_voice_manager_update_voice(long voice_index, sound_datum const * sound, bool * out_first_time);
extern void sound_voice_manager_release_voice(long voice_index);
extern long sound_voice_manager_get_actual_count(void);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_VOICE_MANAGER_XENON_H__
