#pragma once
#ifndef __SOUND_MANAGER_H__
#define __SOUND_MANAGER_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\sound\game_sound_definitions.h"

/* ---------- constants */

enum
{
    k_number_of_sound_manager_listeners = 4,
};

enum e_sound_spatialization_mode
{
    _sound_spatialization_mode_none = 0,
    _sound_spatialization_mode_absolute = 1,
};

/* ---------- definitions */

struct s_sound_source
{
    unsigned short flags;
    char volume_type;
    char spatialization_mode : 4;
    char default_spatialization_mode : 4;
    float scale;
    float gain_db;
    s_sound_location location;
};

/* ---------- prototypes */

extern void sound_manager_prepare_for_tag_reload(void);
extern void sound_manager_handle_tag_reload(void);
extern bool sound_is_active(void);
extern unsigned char sound_manager_get_flip_flop(void);
extern float calculate_doppler_shift_cents(e_output_user_index closest_listener_index, s_sound_location const * location);
extern bool sound_manager_allocate_hardware_voice_explicit(short hardware_voice_index);
extern void sound_manager_free_hardware_voice(short hardware_voice_index);
extern void sound_stop_all(long game_state_proc_flags);
extern void sound_render_deferred_wait(bool wait);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_MANAGER_H__
