#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\biped_definitions_v1.cpp"

/* ---------- headers */

#include "omaha\units\biped_definitions_v1.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\units\biped_definitions.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable contact_point_block_v1_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition contact_point_block_v1_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim contact_point_block_v1_struct_definition_vtable_shim(&contact_point_block_v1_struct_definition_legacy_vtable, &contact_point_block_v1_struct_definition_manual_fixup);

/* ---------- public code */

bool load_old_biped_definition_v1(
    unsigned long version,
    s_tag_field const * old_fields,
    long old_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_count,
    long new_element_size,
    void * new_elements)
{
    assert_tag_debug_untracked_jul_11_2011(238, old_count==new_count);
    vassert_tag_debug_untracked_jul_11_2011(239, old_count == 1, "tag_groups can't have more than one instance");
    assert_tag_debug_untracked_jul_11_2011(240, version == 0);
    assert_tag_debug_untracked_jul_11_2011(241, old_element_size == sizeof(struct biped_definition_v1));
    assert_tag_debug_untracked_jul_11_2011(242, new_element_size == sizeof(struct biped_definition));

    biped_definition_v1 * old_biped_definition = static_cast<biped_definition_v1 *>(old_elements);
    biped_definition * new_biped_definition = static_cast<biped_definition *>(new_elements);

    memcpy(new_biped_definition->object_data, old_biped_definition->object_data, sizeof(new_biped_definition->object_data));
    memcpy(&new_biped_definition->unit, &old_biped_definition->unit, sizeof(new_biped_definition->unit));

    new_biped_definition->biped.flags.set(_biped_turns_without_animating_bit, TEST_BIT(old_biped_definition->biped.flags, _biped_v1_turns_without_animating_bit) != 0);
    new_biped_definition->biped.flags.set(_biped_immune_to_falling_damage_bit, TEST_BIT(old_biped_definition->biped.flags, _biped_v1_immune_to_falling_damage_bit) != 0);
    new_biped_definition->biped.flags.set(_biped_random_speed_increase_bit, TEST_BIT(old_biped_definition->biped.flags, _biped_v1_random_speed_increase_bit) != 0);

    new_biped_definition->biped.moving_turning_speed = old_biped_definition->biped.moving_turning_speed;
    new_biped_definition->biped.stationary_turning_threshold = old_biped_definition->biped.stationary_turning_threshold;
    new_biped_definition->biped.jump_velocity = old_biped_definition->biped.jump_velocity;
    new_biped_definition->biped.maximum_soft_landing_time = old_biped_definition->biped.maximum_soft_landing_time;
    new_biped_definition->biped.maximum_hard_landing_time = old_biped_definition->biped.maximum_hard_landing_time;
    new_biped_definition->biped.minimum_soft_landing_velocity = old_biped_definition->biped.minimum_soft_landing_velocity;
    new_biped_definition->biped.minimum_hard_landing_velocity = old_biped_definition->biped.minimum_hard_landing_velocity;
    new_biped_definition->biped.maximum_hard_landing_velocity = old_biped_definition->biped.maximum_hard_landing_velocity;
    new_biped_definition->biped.stun_duration = old_biped_definition->biped.stun_duration;
    new_biped_definition->biped.standing_camera_height = old_biped_definition->biped.standing_camera_height;
    new_biped_definition->biped.crouching_camera_height = old_biped_definition->biped.crouching_camera_height;
    new_biped_definition->biped.crouch_transition_time = old_biped_definition->biped.crouch_transition_time;
    new_biped_definition->biped.camera_interpolation_start = old_biped_definition->biped.camera_interpolation_start;
    new_biped_definition->biped.camera_interpolation_end = old_biped_definition->biped.camera_interpolation_end;
    new_biped_definition->biped.camera_forward_movement_scale = old_biped_definition->biped.camera_forward_movement_scale;
    new_biped_definition->biped.camera_side_movement_scale = old_biped_definition->biped.camera_side_movement_scale;
    new_biped_definition->biped.autoaim_width = old_biped_definition->biped.autoaim_width;
    new_biped_definition->biped.contact_points = old_biped_definition->biped.contact_points;

    if (old_biped_definition->biped.material_effects.name_length != 0 && old_biped_definition->object.material_effects.name_length == 0)
    {
        new_biped_definition->object.material_effects = old_biped_definition->biped.material_effects;
    }

    s_character_physics_definition * physics_definition = &new_biped_definition->biped.physics;
    physics_definition->physics_flags.set(s_character_physics_definition::_centered_at_origin_bit, TEST_BIT(old_biped_definition->biped.flags, _biped_v1_physics_pill_centered_at_origin_bit) != 0);
    physics_definition->physics_flags.set(s_character_physics_definition::_shape_spherical_bit, TEST_BIT(old_biped_definition->biped.flags, _biped_v1_spherical_bit) != 0);
    physics_definition->physics_flags.set(s_character_physics_definition::_use_player_physics_bit, TEST_BIT(old_biped_definition->biped.flags, _biped_v1_uses_player_physics_bit) != 0);
    physics_definition->physics_flags.set(s_character_physics_definition::_climb_any_surface_bit, TEST_BIT(old_biped_definition->biped.flags, _biped_v1_climbs_any_surface_bit) != 0);
    physics_definition->physics_flags.set(s_character_physics_definition::_flying_bit, TEST_BIT(old_biped_definition->biped.flags, _biped_v1_flying_bit) != 0);
    physics_definition->height_standing = old_biped_definition->biped.standing_collision_height;
    physics_definition->height_crouching = old_biped_definition->biped.crouching_collision_height;
    physics_definition->collision_radius = old_biped_definition->biped.collision_radius;
    physics_definition->mass = old_biped_definition->biped.mass;
    physics_definition->living_material_name = old_biped_definition->biped.living_material_name;
    physics_definition->dead_material_name = old_biped_definition->biped.dead_material_name;
    physics_definition->ground.maximum_slope_angle = old_biped_definition->biped.maximum_slope_angle;
    physics_definition->ground.downhill_falloff_angle = old_biped_definition->biped.downhill_falloff_angle;
    physics_definition->ground.downhill_cutoff_angle = old_biped_definition->biped.downhill_cutoff_angle;
    physics_definition->ground.uphill_falloff_angle = old_biped_definition->biped.uphill_falloff_angle;
    physics_definition->ground.uphill_cutoff_angle = old_biped_definition->biped.uphill_cutoff_angle;
    physics_definition->ground.downhill_velocity_scale = old_biped_definition->biped.downhill_velocity_scale;
    physics_definition->ground.uphill_velocity_scale = old_biped_definition->biped.uphill_velocity_scale;
    physics_definition->flying.bank_angle = old_biped_definition->biped.bank_angle;
    physics_definition->flying.bank_apply_time = old_biped_definition->biped.bank_apply_time;
    physics_definition->flying.bank_decay_time = old_biped_definition->biped.bank_decay_time;
    physics_definition->flying.pitch_ratio = old_biped_definition->biped.pitch_ratio;
    physics_definition->flying.maximum_velocity = old_biped_definition->biped.max_velocity;
    physics_definition->flying.maximum_sidestep_velocity = old_biped_definition->biped.max_sidestep_velocity;
    physics_definition->flying.acceleration = old_biped_definition->biped.acceleration;
    physics_definition->flying.deceleration = old_biped_definition->biped.deceleration;
    physics_definition->flying.flying_angular_velocity = old_biped_definition->biped.angular_velocity_maximum;
    physics_definition->flying.flying_angular_acceleration = old_biped_definition->biped.angular_acceleration_maximum;
    physics_definition->flying.crouch_velocity_modifier = old_biped_definition->biped.crouch_velocity_modifier;

    return true;
}
