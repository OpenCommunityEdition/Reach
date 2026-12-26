#pragma once
#ifndef __USER_INTERFACE_SOUND_H__
#define __USER_INTERFACE_SOUND_H__

/* ---------- headers */

#include "omaha\interface\user_interface.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_user_interface_sounds_definition_tag = 'uise',
};

enum e_user_interface_sound
{
    k_user_interface_sound_count = 87,
};

/* ---------- definitions */

class c_cui_input_event;

struct s_user_interface_sounds
{
    s_tag_reference sounds[k_user_interface_sound_count];
};

/* ---------- prototypes */

extern void user_interface_play_sound(long sound_tag_index);
extern bool user_interface_play_sound(e_user_interface_sound sound, long override_sounds_tag_index);
extern bool user_interface_play_input_event_sound(c_cui_input_event const * input_event, long override_sounds_tag_index);
extern long user_interface_play_looping_sound(long sound_tag_index);
extern void user_interface_stop_looping_sound(long looping_sound_index);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_SOUND_H__

