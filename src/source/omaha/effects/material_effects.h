#pragma once
#ifndef __MATERIAL_EFFECTS_H__
#define __MATERIAL_EFFECTS_H__

/* ---------- headers */

#include "omaha\game\materials.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_effect_type
{
    k_effect_type_first = 0,
    _effect_type_walk = 0,
    _effect_type_run,
    _effect_type_sliding,
    _effect_type_shuffle,
    _effect_type_jump,
    _effect_type_jump_land,
    _effect_type_sprint,
    _effect_type_body_fall,
    _effect_type_jump_land_hard,
    _effect_type_biped_unused_2,
    _effect_type_collision_small,
    _effect_type_collision_medium,
    _effect_type_collision_large,
    _effect_type_grinding,
    _effect_type_rolling,
    _effect_type_projectile_impact_detonate,
    _effect_type_projectile_fizzle,
    _effect_type_projectile_overpenetrate,
    _effect_type_projectile_attach,
    _effect_type_projectile_bounce,
    _effect_type_projectile_ricochet_bounce_dud,
    _effect_type_collision_damage,
    _effect_type_melee_impact,
    _effect_type_melee_explosion,
    k_material_effect_type_count = 24,
    k_material_effect_v1_type_count = 14,
};

inline e_effect_type operator++(e_effect_type & value, int)
{
    e_effect_type old_value = value;
    value = static_cast<e_effect_type>(static_cast<long>(value) + 1);
    return old_value;
}

enum e_sweetener_size
{
    _small_sweetener = 0,
    _medium_sweetener,
    _large_sweetener,
    k_sweetener_size_count
};

/* ---------- definitions */

struct s_location;
struct s_water_physics_effect_parameters;

struct s_material_effects_result
{
    unsigned char m_pad_00[0x18];
    long water_ripple_index;
};

/* ---------- prototypes */

extern void material_effect_new(long material_effects_index, long object_index, e_effect_type effect_type, e_sweetener_size sweetener_size, c_global_material_type material_type, bool looping, real_point3d const * position, vector3d const * normal, vector3d const * velocity, s_location const * location, float scale, s_water_physics_effect_parameters const * effect_parameters, plane3d const * plane);
extern void material_effect_find_effects(bool looping, real_point3d const * position, long material_effects_index, c_global_material_type source_material_type, c_global_material_type target_material_type, bool predicted, e_effect_type effect_type, e_sweetener_size sweetener_size, s_material_effects_result * result);
extern bool effect_type_is_looping(e_effect_type effect_type);
extern e_effect_type get_collision_material_effect_type_from_sweetener_size(long sweetener_size);

/* ---------- globals */

/* ---------- public code */

#endif // __MATERIAL_EFFECTS_H__

