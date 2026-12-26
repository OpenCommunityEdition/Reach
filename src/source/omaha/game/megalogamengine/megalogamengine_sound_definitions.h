#pragma once
#ifndef __MEGALOGAMENGINE_SOUND_DEFINITIONS_H__
#define __MEGALOGAMENGINE_SOUND_DEFINITIONS_H__

/* ---------- headers */

#include "omaha/tag_files/tag_groups.h"

/* ---------- constants */

enum
{
    MEGALOGAMENGINE_SOUND_GROUP_TAG = 'mgls',
    k_megalo_sound_count = 95
};

/* ---------- definitions */

enum e_megalo_sound;

struct s_megalogamengine_sound_group
{
    s_tag_reference sounds[k_megalo_sound_count];
};

/* ---------- prototypes */

extern long megalogamengine_get_sound_definition_index(e_megalo_sound sound);

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_SOUND_DEFINITIONS_H__

