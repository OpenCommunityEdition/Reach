#pragma once
#ifndef __PROJECTILES_H__
#define __PROJECTILES_H__

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\objects\objects.h"

/* ---------- constants */

enum e_projectile_flags
{
    _projectile_attached_bit = 3,
    _projectile_ran_first_translate_bit = 18,
    _projectile_created_by_simulation_action_bit = 23,
    k_projectile_flag_count = 27
};

/* ---------- definitions */

struct s_projectile_datum_layout
{
    unsigned char pad0[0x1A8];
    c_flags_no_init<e_projectile_flags, unsigned long, k_projectile_flag_count> flags; // 0x1A8
    union
    {
    unsigned char pad_1AC[0x1C4 - 0x1AC];
        struct
        {
            unsigned char pad_1AC_to_1B8[0x1B8 - 0x1AC];
            vector3d hit_normal; // 0x1B8
        };
    };
    long ignore_object_index; // 0x1C4
};

struct projectile_datum
{
    union
    {
        long definition_index;
        s_object_data object;
        s_projectile_datum_layout projectile;
        struct
        {
            unsigned char pad_00_to_F0[0xF0];
            s_damage_owner damage_owner; // 0xF0
        };
    };
};

/* ---------- prototypes */

extern void projectile_accelerate(long projectile_index, vector3d const * linear_velocity, vector3d const * angular_velocity);
extern long projectile_get_super_detonation_object_index(long projectile_index);
extern bool projectile_aim_ballistic(
    float initial_velocity,
    float gravity_scale,
    s_location location,
    real_point3d const * source,
    real_point3d const * target,
    float * minimum_velocity,
    float * ballistic_fraction,
    float * max_height,
    bool high_arc,
    vector3d * aim_vector,
    float * velocity,
    float * time,
    float * total_distance,
    float * unused1,
    float * unused2);
extern bool projectile_aim_ballistic(
    float initial_velocity,
    float gravity_scale,
    real_point3d const * source,
    real_point3d const * target,
    float * minimum_velocity,
    float * ballistic_fraction,
    float * max_height,
    bool high_arc,
    vector3d * aim_vector,
    float * velocity,
    float * time,
    float * total_distance,
    float * unused1,
    float * unused2);
extern bool dangerous_projectiles_near_player(long * out_object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PROJECTILES_H__

