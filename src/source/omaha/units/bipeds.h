#pragma once
#ifndef __BIPEDS_H__
#define __BIPEDS_H__

/* ---------- constants */

enum e_biped_flag
{
    _biped_flag_bit_0 = 0,
    _biped_flag_bit_7 = 7,
    k_biped_flag_count = 17,
};

/* ---------- prototypes */

extern long biped_get_current_weapon(long biped_index);
extern bool biped_fix_position(long biped_index, long ignore_object_index, union real_point3d const * old_position, union real_point3d const * desired_position, union real_point3d * fixed_position, float height_offset, float radius_scale, bool scale_by_physics_pill, bool ignore_vehicles);

#endif // __BIPEDS_H__
