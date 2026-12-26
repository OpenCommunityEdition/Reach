#pragma once
#ifndef __PROJECTILE_DEFINITIONS_H__
#define __PROJECTILE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct projectile_definition
{
    unsigned char pad_000[0x1E8];
    s_tag_reference detonation_damage;
    unsigned char pad_1F8[0x294 - 0x1F8];
    s_tag_reference impact_damage;
};

/* ---------- prototypes */

extern bool projectile_definition_can_supercombine_on_object(long projectile_definition_index, long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PROJECTILE_DEFINITIONS_H__

