#pragma once
#ifndef __STYLES_H__
#define __STYLES_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    STYLE_DEFINITION_TAG = 'styl',
};

enum e_style_control_flags
{
    _style_new_behaviors_default_to_on_bit = 0,
};

/* ---------- definitions */

struct style_behavior_name
{
    char name[32];
};

struct style_definition
{
    char name[32];
    short combat_status_decay_options;
    unsigned char pad_22[2];
    long control_flags;
    c_big_flags<256> behaviors;
    s_tag_block special_movement;
    s_tag_block behavior_names;
};

struct style_palette_entry
{
    s_tag_reference reference;
};

/* ---------- prototypes */

extern bool style_postprocess(long tag_index, bool for_editor);
extern long style_get_by_name(char const * style_name);
extern long style_get_valid(long actor_index);

/* ---------- globals */

/* ---------- public code */

#endif // __STYLES_H__

