#pragma once
#ifndef __PLATFORM_SOUND_EFFECT_DEFINITIONS_H__
#define __PLATFORM_SOUND_EFFECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    SOUND_EFFECT_COLLECTION_DEFINITION_TAG = 'sfx+',
};

/* ---------- definitions */

struct s_platform_sound_playback_definition
{
    unsigned char pad_00[0x2C];
};

struct s_platform_sound_playback_named_definition
{
    long name;
    s_platform_sound_playback_definition playback;
};

struct s_platform_sound_playback_collection
{
    s_tag_block playback_collection;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLATFORM_SOUND_EFFECT_DEFINITIONS_H__

