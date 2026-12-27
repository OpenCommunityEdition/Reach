#pragma once
#ifndef __ATMOSPHERE_GLOBALS_H__
#define __ATMOSPHERE_GLOBALS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_atmosphere_globals
{
    s_tag_reference fog_bitmap;
    float texture_repeat_rate;
    float distance_between_sheets;
    float depth_fade_factor;
    float transparent_sort_distance;
    unsigned char transparent_sort_layer;
    s_tag_block underwater_settings;

    static s_atmosphere_globals const * get(void);
    static s_atmosphere_globals const * get(long tag_index);
    static s_atmosphere_globals * get_modifiable(long tag_index);
    static bool postprocess(long tag_index, bool for_editor);
    static bool on_new(void * element);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline s_atmosphere_globals * s_atmosphere_globals::get_modifiable(long tag_index)
{
    return static_cast<s_atmosphere_globals *>(tag_get('atgf', tag_index));
}

#endif // __ATMOSPHERE_GLOBALS_H__

