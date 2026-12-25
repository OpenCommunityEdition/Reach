/* ---------- headers */

#include "omaha\physics\collision_constants.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_collision_test_flags _collision_test_empty_flags = collision_test_flags_build(0, 0);
s_collision_test_flags _collision_test_structure_geometry_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_front_facing_surfaces_bit),
    0);
s_collision_test_flags _collision_test_environment_flags = _collision_test_structure_geometry_flags;
s_collision_test_flags _collision_test_objects_sight_blocking_flags = collision_test_flags_build(
    0,
    FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_vehicles_bit) | FLAG(_collision_test_objects_scenery_bit) | FLAG(_collision_test_objects_machines_bit) | FLAG(_collision_test_objects_crates_bit) | FLAG(_collision_test_objects_giants_bit));
s_collision_test_flags _collision_test_objects_all_types_flags = collision_test_flags_build(
    0,
    FLAG_RANGE(_collision_test_objects_first_type_bit, _collision_test_objects_last_type_bit));
s_collision_test_flags _collision_test_for_projectiles_flags = collision_test_flags_or(
    _collision_test_environment_flags,
    collision_test_flags_build(
        FLAG(_collision_test_ignore_invisible_surfaces_bit) | FLAG(_collision_test_try_to_keep_location_valid_bit),
        FLAG(_collision_test_objects_bit)));
s_collision_test_flags _collision_test_for_projectile_headshots_flags = collision_test_flags_or(
    _collision_test_environment_flags,
    collision_test_flags_build(
        FLAG(_collision_test_ignore_child_objects_bit) | FLAG(_collision_test_ignore_invisible_surfaces_bit),
        FLAG(_collision_test_objects_bit)));
s_collision_test_flags _collision_test_for_melee_obstruction_flags = collision_test_flags_or(
    _collision_test_for_projectiles_flags,
    collision_test_flags_build(FLAG(_collision_test_allow_early_out_bit), 0));
s_collision_test_flags _collision_test_for_line_of_sight_flags = collision_test_flags_or(
    collision_test_flags_or(_collision_test_structure_geometry_flags, _collision_test_objects_sight_blocking_flags),
    collision_test_flags_build(
        FLAG(_collision_test_ignore_two_sided_surfaces_bit) | FLAG(_collision_test_ignore_invisible_surfaces_bit),
        FLAG(_collision_test_objects_bit)));
s_collision_test_flags _collision_test_for_line_of_sight_obstruction_flags = collision_test_flags_or(
    _collision_test_for_line_of_sight_flags,
    collision_test_flags_build(FLAG(_collision_test_allow_early_out_bit), 0));
s_collision_test_flags _collision_test_for_objects_structure_ignore_invisible_flags = collision_test_flags_or(
    collision_test_flags_or(_collision_test_structure_geometry_flags, _collision_test_objects_sight_blocking_flags),
    collision_test_flags_build(FLAG(_collision_test_try_to_keep_location_valid_bit), FLAG(_collision_test_objects_bit)));
s_collision_test_flags _collision_test_for_editor_flags = collision_test_flags_or(
    collision_test_flags_or(_collision_test_structure_geometry_flags, _collision_test_objects_sight_blocking_flags),
    collision_test_flags_build(
        FLAG(_collision_test_ignore_invisible_surfaces_bit) | FLAG(_collision_test_try_to_keep_location_valid_bit),
        FLAG(_collision_test_objects_bit)));
s_collision_test_flags _collision_test_for_sound_transmission_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_ignore_child_objects_bit) | FLAG(_collision_test_front_facing_surfaces_bit) | FLAG(_collision_test_ignore_two_sided_surfaces_bit) | FLAG(_collision_test_ignore_invisible_surfaces_bit),
    FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_scenery_bit) | FLAG(_collision_test_objects_machines_bit) | FLAG(_collision_test_objects_giants_bit));
s_collision_test_flags _collision_test_for_sound_transmission_structure_only_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_front_facing_surfaces_bit),
    0);
s_collision_test_flags _collision_test_for_damage_flags = collision_test_flags_or(
    _collision_test_objects_sight_blocking_flags,
    collision_test_flags_build(
        FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_ignore_geometry_that_ignores_aoe_bit) | FLAG(_collision_test_front_facing_surfaces_bit) | FLAG(_collision_test_ignore_invisible_surfaces_bit) | FLAG(_collision_test_try_to_keep_location_valid_bit),
        FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_equipment_bit) | FLAG(_collision_test_objects_bit_15)));
s_collision_test_flags _collision_test_for_damage_obstruction_flags = collision_test_flags_build(
    (_collision_test_for_damage_flags.collision_flags.get_unsafe() | FLAG(_collision_test_allow_early_out_bit)) & ~FLAG(_collision_test_try_to_keep_location_valid_bit),
    FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_equipment_bit));
s_collision_test_flags _collision_test_for_vehicles_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_front_facing_surfaces_bit),
    FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_vehicles_bit) | FLAG(_collision_test_objects_terminals_bit) | FLAG(_collision_test_objects_scenery_bit) | FLAG(_collision_test_objects_machines_bit) | FLAG(_collision_test_objects_crates_bit));
s_collision_test_flags _collision_test_for_unit_access_obstruction_flags = collision_test_flags_or(
    collision_test_flags_or(_collision_test_structure_geometry_flags, _collision_test_objects_sight_blocking_flags),
    collision_test_flags_build(FLAG(_collision_test_ignore_invisible_surfaces_bit), FLAG(_collision_test_objects_bit)));
s_collision_test_flags _collision_test_for_biped_sight_position_offset_flags = collision_test_flags_or(
    _collision_test_structure_geometry_flags,
    collision_test_flags_build(
        FLAG(_collision_test_ignore_invisible_surfaces_bit),
        FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_scenery_bit)));
s_collision_test_flags _collision_test_ragdoll_bring_inside_world_flags = collision_test_flags_or(
    _collision_test_structure_geometry_flags,
    collision_test_flags_build(
        FLAG(_collision_test_ignore_non_collision_model_physics_bit),
        FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_scenery_bit)));
s_collision_test_flags _collision_test_unit_enter_seat_flags = collision_test_flags_or(
    _collision_test_structure_geometry_flags,
    collision_test_flags_build(0, FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_machines_bit)));
s_collision_test_flags _collision_test_pathfinding_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_ignore_nonpathfindable_objects_bit) | FLAG(_collision_test_front_facing_surfaces_bit),
    FLAG(_collision_test_objects_bit));
s_collision_test_flags _collision_test_pathfinding_editor_add_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_front_facing_surfaces_bit),
    0);
s_collision_test_flags _collision_test_pathfinding_editor_remove_flags = collision_test_flags_build(
    FLAG(_collision_test_ignore_non_camera_camera_collision_bit) | FLAG(_collision_test_bit_23),
    FLAG_RANGE(_collision_test_objects_first_type_bit, _collision_test_objects_last_type_bit));
s_collision_test_flags _collision_test_pathfinding_structure_only_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_front_facing_surfaces_bit),
    0);
s_collision_test_flags _collision_test_footstep_effect_flags = _collision_test_pathfinding_flags;
s_collision_test_flags _collision_test_fix_position_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_front_facing_surfaces_bit) | FLAG(_collision_test_ignore_invisible_surfaces_bit) | FLAG(_collision_test_allow_early_out_bit),
    FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_scenery_bit));
s_collision_test_flags k_movement_collision_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_ignore_non_flight_blocking_bit) | FLAG(_collision_test_front_facing_surfaces_bit) | FLAG(_collision_test_back_facing_surfaces_bit),
    FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_vehicles_bit) | FLAG(_collision_test_objects_scenery_bit) | FLAG(_collision_test_objects_machines_bit) | FLAG(_collision_test_objects_crates_bit));
s_collision_test_flags k_movement_no_objects_collision_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_ignore_non_flight_blocking_bit) | FLAG(_collision_test_front_facing_surfaces_bit) | FLAG(_collision_test_back_facing_surfaces_bit),
    0);
s_collision_test_flags k_perception_collision_flags = collision_test_flags_or(
    _collision_test_objects_sight_blocking_flags,
    collision_test_flags_build(
        FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_front_facing_surfaces_bit) | FLAG(_collision_test_back_facing_surfaces_bit) | FLAG(_collision_test_ignore_invisible_surfaces_bit) | FLAG(_collision_test_ignore_breakable_surfaces_bit),
        0));
s_collision_test_flags k_perception_early_out_collision_flags = collision_test_flags_or(
    k_perception_collision_flags,
    collision_test_flags_build(FLAG(_collision_test_allow_early_out_bit), 0));
s_collision_test_flags k_communication_collision_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_front_facing_surfaces_bit) | FLAG(_collision_test_back_facing_surfaces_bit) | FLAG(_collision_test_ignore_two_sided_surfaces_bit) | FLAG(_collision_test_allow_early_out_bit),
    0);
s_collision_test_flags k_trivial_obstruction_collision_flags = collision_test_flags_build(
    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_front_facing_surfaces_bit) | FLAG(_collision_test_allow_early_out_bit),
    0);
s_collision_test_flags _collision_test_for_laser_designation = collision_test_flags_or(
    _collision_test_environment_flags,
    collision_test_flags_build(0, FLAG(_collision_test_objects_bit)));

/* ---------- public code */

/* ---------- private code */
