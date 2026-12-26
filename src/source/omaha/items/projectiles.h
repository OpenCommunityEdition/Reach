#pragma once
#ifndef __PROJECTILES_H__
#define __PROJECTILES_H__

/* ---------- headers */

#include "omaha\objects\objects.h"

/* ---------- constants */

enum e_projectile_flags
{
    _projectile_created_by_simulation_action_bit = 23,
    k_projectile_flag_count = 27
};

/* ---------- definitions */

struct s_projectile_datum_layout
{
    unsigned char pad0[0x1A8];
    c_flags_no_init<e_projectile_flags, unsigned long, k_projectile_flag_count> flags; // 0x1A8
};

struct projectile_datum
{
    union
    {
        long definition_index;
        s_object_data object;
        s_projectile_datum_layout projectile;
    };
};

/* ---------- prototypes */

extern long projectile_get_super_detonation_object_index(long projectile_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PROJECTILES_H__

