#pragma once
#ifndef __SOUND_CACHE_FILE_DEFINITIONS_H__
#define __SOUND_CACHE_FILE_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    SOUND_CACHE_FILE_GESTALT_TAG = 'ugh!',
};

/* ---------- definitions */

class c_cache_file_global_tag_registry;

/* ---------- prototypes */

extern bool build_cache_file_prepare_sound_gestalt(c_cache_file_global_tag_registry * global_tag_registry);

/* ---------- globals */

extern bool g_allow_sound_cache_file_editing;

/* ---------- public code */

#endif // __SOUND_CACHE_FILE_DEFINITIONS_H__

