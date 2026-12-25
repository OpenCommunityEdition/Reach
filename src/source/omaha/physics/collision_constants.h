#pragma once
#ifndef __COLLISION_CONSTANTS_H__
#define __COLLISION_CONSTANTS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_collision_test_flag
{
    _collision_test_structure_bit = 0,
    _collision_test_media_bit,
    _collision_test_soft_ceilings_bit,
    _collision_test_instanced_geometry_bit,
    _collision_test_render_only_bsps_bit,
    _collision_test_ignore_child_objects_bit,
    _collision_test_ignore_nonpathfindable_objects_bit,
    _collision_test_ignore_non_flight_blocking_bit,
    _collision_test_ignore_cinematic_objects_bit,
    _collision_test_ignore_dead_bipeds_bit,
    _collision_test_ignore_geometry_that_ignores_aoe_bit,
    _collision_test_front_facing_surfaces_bit,
    _collision_test_back_facing_surfaces_bit,
    _collision_test_ignore_two_sided_surfaces_bit,
    _collision_test_ignore_invisible_surfaces_bit,
    _collision_test_ignore_breakable_surfaces_bit,
    _collision_test_allow_early_out_bit,
    _collision_test_try_to_keep_location_valid_bit,
    _collision_test_ignore_non_prt_objects_bit,
    _collision_test_ignore_non_collision_model_physics_bit,
    _collision_test_ignore_non_camera_camera_collision_bit,
    _collision_test_ignore_invisible_to_projectile_aiming_bit,
    _collision_test_bit_22,
    _collision_test_bit_23,
    k_collision_test_flags_count,
};
typedef c_flags_no_init<e_collision_test_flag, unsigned long, k_collision_test_flags_count> c_collision_test_flags;

enum e_collision_test_objects_flag
{
    _collision_test_objects_bit = 0,
    _collision_test_objects_first_type_bit = 1,
    _collision_test_objects_bipeds_bit = 1,
    _collision_test_objects_vehicles_bit = 2,
    _collision_test_objects_weapons_bit = 3,
    _collision_test_objects_equipment_bit = 4,
    _collision_test_objects_terminals_bit = 5,
    _collision_test_objects_projectiles_bit = 6,
    _collision_test_objects_scenery_bit = 7,
    _collision_test_objects_machines_bit = 8,
    _collision_test_objects_controls_bit = 9,
    _collision_test_objects_sound_scenery_bit = 10,
    _collision_test_objects_crates_bit = 11,
    _collision_test_objects_creatures_bit = 12,
    _collision_test_objects_giants_bit = 13,
    _collision_test_objects_effect_scenery_bit = 14,
    _collision_test_objects_last_type_bit = 14,
    _collision_test_objects_bit_15 = 15,
    k_collision_test_objects_flags_count = 16,
};
typedef c_flags_no_init<e_collision_test_objects_flag, unsigned long, k_collision_test_objects_flags_count> c_collision_test_objects_flags;

enum e_object_collision_cull_flag
{
    k_object_collision_cull_flags_count = 13,
};
typedef c_flags<e_object_collision_cull_flag, unsigned short, k_object_collision_cull_flags_count> c_object_collision_cull_flags;

/* ---------- definitions */

struct s_collision_test_flags
{
    c_collision_test_flags collision_flags;
    c_collision_test_objects_flags object_flags;
};

/* ---------- prototypes */

inline s_collision_test_flags collision_test_flags_build(unsigned long collision_test_flags, unsigned long collision_test_object_flags);
inline s_collision_test_flags collision_test_flags_or(s_collision_test_flags flags_a, s_collision_test_flags flags_b);
inline s_collision_test_flags collision_test_flags_and(s_collision_test_flags flags_a, s_collision_test_flags flags_b);
inline s_collision_test_flags collision_test_flags_flip(s_collision_test_flags flags_a);
inline bool collision_test_flags_empty(s_collision_test_flags flags);

/* ---------- globals */

extern s_collision_test_flags _collision_test_empty_flags;
extern s_collision_test_flags _collision_test_structure_geometry_flags;
extern s_collision_test_flags _collision_test_environment_flags;
extern s_collision_test_flags _collision_test_objects_sight_blocking_flags;
extern s_collision_test_flags _collision_test_objects_all_types_flags;
extern s_collision_test_flags _collision_test_for_projectiles_flags;
extern s_collision_test_flags _collision_test_for_projectile_headshots_flags;
extern s_collision_test_flags _collision_test_for_melee_obstruction_flags;
extern s_collision_test_flags _collision_test_for_line_of_sight_flags;
extern s_collision_test_flags _collision_test_for_line_of_sight_obstruction_flags;
extern s_collision_test_flags _collision_test_for_objects_structure_ignore_invisible_flags;
extern s_collision_test_flags _collision_test_for_editor_flags;
extern s_collision_test_flags _collision_test_for_sound_transmission_flags;
extern s_collision_test_flags _collision_test_for_sound_transmission_structure_only_flags;
extern s_collision_test_flags _collision_test_for_damage_flags;
extern s_collision_test_flags _collision_test_for_damage_obstruction_flags;
extern s_collision_test_flags _collision_test_for_vehicles_flags;
extern s_collision_test_flags _collision_test_for_unit_access_obstruction_flags;
extern s_collision_test_flags _collision_test_for_biped_sight_position_offset_flags;
extern s_collision_test_flags _collision_test_ragdoll_bring_inside_world_flags;
extern s_collision_test_flags _collision_test_unit_enter_seat_flags;
extern s_collision_test_flags _collision_test_pathfinding_flags;
extern s_collision_test_flags _collision_test_pathfinding_editor_add_flags;
extern s_collision_test_flags _collision_test_pathfinding_editor_remove_flags;
extern s_collision_test_flags _collision_test_pathfinding_structure_only_flags;
extern s_collision_test_flags _collision_test_footstep_effect_flags;
extern s_collision_test_flags _collision_test_fix_position_flags;
extern s_collision_test_flags k_movement_collision_flags;
extern s_collision_test_flags k_movement_no_objects_collision_flags;
extern s_collision_test_flags k_perception_collision_flags;
extern s_collision_test_flags k_perception_early_out_collision_flags;
extern s_collision_test_flags k_communication_collision_flags;
extern s_collision_test_flags k_trivial_obstruction_collision_flags;
extern s_collision_test_flags _collision_test_for_laser_designation;

/* ---------- public code */

inline s_collision_test_flags collision_test_flags_build(unsigned long collision_test_flags, unsigned long collision_test_object_flags)
{
    s_collision_test_flags flags;
    flags.collision_flags.set_unsafe(collision_test_flags);
    flags.object_flags.set_unsafe(collision_test_object_flags);
    return flags;
}

inline s_collision_test_flags collision_test_flags_or(s_collision_test_flags flags_a, s_collision_test_flags flags_b)
{
    s_collision_test_flags flags;
    flags.collision_flags = flags_a.collision_flags | flags_b.collision_flags;
    flags.object_flags = flags_a.object_flags | flags_b.object_flags;
    return flags;
}

inline s_collision_test_flags collision_test_flags_and(s_collision_test_flags flags_a, s_collision_test_flags flags_b)
{
    s_collision_test_flags flags;
    flags.collision_flags = flags_a.collision_flags & flags_b.collision_flags;
    flags.object_flags = flags_a.object_flags & flags_b.object_flags;
    return flags;
}

inline s_collision_test_flags collision_test_flags_flip(s_collision_test_flags flags_a)
{
    s_collision_test_flags flags;
    flags.collision_flags = ~flags_a.collision_flags;
    flags.object_flags = ~flags_a.object_flags;
    return flags;
}

inline bool collision_test_flags_empty(s_collision_test_flags flags)
{
    return flags.collision_flags.get_unsafe() == 0 && flags.object_flags.get_unsafe() == 0;
}

#endif // __COLLISION_CONSTANTS_H__
