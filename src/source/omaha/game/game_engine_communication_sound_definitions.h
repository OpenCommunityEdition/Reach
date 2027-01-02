#pragma once
#ifndef __GAME_ENGINE_COMMUNICATION_SOUND_DEFINITIONS_H__
#define __GAME_ENGINE_COMMUNICATION_SOUND_DEFINITIONS_H__

/* ---------- headers */

#include "omaha/tag_files/tag_groups.h"
#include "omaha/text/static_wchar_string.h"

/* ---------- constants */

enum e_communication_sound
{
    _communication_sound_silence = 0,
    _communication_sound_location_first = 17,
    k_communication_location_sound_count = 190,
    k_communication_sound_count = _communication_sound_location_first + k_communication_location_sound_count
};

enum
{
    COMMUNICATION_SOUNDS_TAG = 'coms'
};

/* ---------- definitions */

struct s_communication_sound_group
{
    s_tag_reference sounds[k_communication_sound_count];
};

/* ---------- prototypes */

long communication_get_sound_definition_index(e_communication_sound sound);
long communication_get_location_sound_index(c_static_wchar_string<32> const * location_name);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_COMMUNICATION_SOUND_DEFINITIONS_H__

