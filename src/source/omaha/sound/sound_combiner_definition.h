#pragma once
#ifndef __SOUND_COMBINER_DEFINITION_H__
#define __SOUND_COMBINER_DEFINITION_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    SOUND_COMBINER_GROUP_TAG = 'scmb',
};

/* ---------- definitions */

struct s_sound_combiner_definition_entry
{
    s_tag_reference sound;
    float delay_lower_bound;
    float delay_upper_bound;
};

struct s_sound_combiner_definition
{
    s_tag_block entries;
};

/* ---------- prototypes */

extern s_sound_combiner_definition const * sound_combiner_definition_get(long definition_index);
extern s_sound_combiner_definition_entry const * sound_combiner_definition_get_entry(s_sound_combiner_definition const * definition, long entry_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_COMBINER_DEFINITION_H__

