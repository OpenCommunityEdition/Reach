#pragma once
#ifndef __EFFECTS_H__
#define __EFFECTS_H__

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_match_all_markers
{
    _match_all_markers_no = 0,
    _match_all_markers_yes
};

enum e_effect_deterministic
{
    _effect_not_deterministic = 0,
    _effect_deterministic
};

/* ---------- definitions */

struct effect_datum
{
    unsigned short identifier;
    unsigned char pad_02[0xB0 - 0x02];
};

struct event_datum
{
    unsigned short identifier;
    unsigned char flags;
    unsigned char block_index;
    unsigned short counter;
    long next_datum_index;
    float time;
    float duration;
};

struct effect_location_datum
{
    unsigned short identifier;
    unsigned char pad_02[0x4C - 0x02];
};

/* ---------- prototypes */

extern void effects_handle_game_state_after_load(long game_state_proc_flags);
extern void effects_globals_initialize_from_tags(void);
extern void effects_handle_tag_changes(void);
extern long effect_new_from_point_vector(class c_tag_index effect_definition_index, union real_point3d const * point, union vector3d const * up, union vector3d const * forward, e_match_all_markers match_all_markers, e_effect_deterministic deterministic, struct plane3d const * plane, struct s_location const * location);

/* ---------- globals */

/* ---------- public code */

#endif // __EFFECTS_H__

