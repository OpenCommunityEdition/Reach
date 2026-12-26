#pragma once
#ifndef __BIPEDS_H__
#define __BIPEDS_H__

/* ---------- headers */

#include "omaha\units\units.h"

/* ---------- constants */

enum e_biped_flag
{
    _biped_flag_bit_0 = 0,
    _biped_falling_to_his_death_bit = 4,
    _biped_flag_bit_7 = 7,
    k_biped_flag_count = 17,
};

enum e_biped_pill_type
{
    _biped_pill_type_default = 0,
};

/* ---------- definitions */

struct biped_datum :
    public unit_datum
{
    union
    {
    unsigned char pad_558[0xA2C - 0x558];
        struct
        {
            unsigned char pad_558_to_A18[0xA18 - 0x558];
            float physics_height; // 0xA18
            unsigned char pad_A1C[0xA2C - 0xA1C];
        };
    };
    long laser_designation_index; // 0xA2C
    bool laser_designation_control_was_pressed; // 0xA30
};

/* ---------- prototypes */

extern void biped_get_physics_pill(long biped_index, union real_point3d * base, float * radius, float * height, e_biped_pill_type pill_type);
extern void biped_compute_lean(long biped_index, real_point3d * position, vector3d * forward, vector3d * up);
extern long biped_get_current_weapon(long biped_index);
extern bool biped_fix_position(long biped_index, long ignore_object_index, union real_point3d const * old_position, union real_point3d const * desired_position, union real_point3d * fixed_position, float height_offset, float radius_scale, bool scale_by_physics_pill, bool ignore_vehicles);

extern bool biped_is_dead_or_dying(long biped_index);

#endif // __BIPEDS_H__
