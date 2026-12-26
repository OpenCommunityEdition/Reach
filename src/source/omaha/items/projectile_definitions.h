#pragma once
#ifndef __PROJECTILE_DEFINITIONS_H__
#define __PROJECTILE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_projectile_definition_flags
{
    _projectile_cannot_be_detached_by_equipment_bit = 25,
    k_projectile_definition_flag_count = 26
};

/* ---------- definitions */

struct projectile_definition
{
    union
    {
    unsigned char pad_000[0x1E8];
        struct
        {
            unsigned char pad_to_projectile_flags[0x178];
            c_flags_no_init<e_projectile_definition_flags, unsigned long, k_projectile_definition_flag_count> flags; // 0x178
        };
    };
    s_tag_reference detonation_damage;
    unsigned char pad_1F8[0x294 - 0x1F8];
    s_tag_reference impact_damage;
};

/* ---------- prototypes */

extern bool projectile_definition_can_supercombine_on_object(long projectile_definition_index, long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PROJECTILE_DEFINITIONS_H__

