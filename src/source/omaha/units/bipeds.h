#pragma once
#ifndef __BIPEDS_H__
#define __BIPEDS_H__

/* ---------- headers */

#include "omaha\units\units.h"

/* ---------- constants */

enum e_biped_flag
{
    _biped_flag_bit_0 = 0,
    _biped_flag_bit_7 = 7,
    k_biped_flag_count = 17,
};

/* ---------- definitions */

struct biped_datum :
    public unit_datum
{
    unsigned char pad_558[0xA2C - 0x558];
    long laser_designation_index; // 0xA2C
    bool laser_designation_control_was_pressed; // 0xA30
};

/* ---------- prototypes */

extern long biped_get_current_weapon(long biped_index);
extern bool biped_fix_position(long biped_index, long ignore_object_index, union real_point3d const * old_position, union real_point3d const * desired_position, union real_point3d * fixed_position, float height_offset, float radius_scale, bool scale_by_physics_pill, bool ignore_vehicles);

extern bool biped_is_dead_or_dying(long biped_index);

#endif // __BIPEDS_H__
