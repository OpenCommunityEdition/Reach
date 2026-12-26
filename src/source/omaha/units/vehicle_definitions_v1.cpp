#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\vehicle_definitions_v1.cpp"

/* ---------- headers */

#include "omaha\units\vehicle_definitions_v1.h"

#include <stddef.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\units\vehicle_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable torque_curve_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition torque_curve_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim torque_curve_struct_vtable_shim(&torque_curve_struct_legacy_vtable, &torque_curve_struct_manual_fixup);

static s_tag_struct_legacy_vtable gear_block_v1_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition gear_block_v1_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim gear_block_v1_struct_definition_vtable_shim(&gear_block_v1_struct_definition_legacy_vtable, &gear_block_v1_struct_definition_manual_fixup);

/* ---------- public code */

bool load_old_vehicle_definition_v1(
    unsigned long version,
    s_tag_field const * old_fields,
    long old_count,
    long old_element_size,
    void * old_element,
    s_tag_field const * new_fields,
    long new_count,
    long new_element_size,
    void * new_element)
{
#line 264
    assert_tag_debug_untracked_jul_11_2011(264, old_count==new_count);
#line 265
    vassert_tag_debug_untracked_jul_11_2011(265, old_count == 1, "tag_groups can't have more than one instance");
#line 266
    assert_tag_debug_untracked_jul_11_2011(266, version == 0);
#line 267
    assert_tag_debug_untracked_jul_11_2011(267, old_element_size == sizeof(struct vehicle_definition_v1));
#line 268
    assert_tag_debug_untracked_jul_11_2011(268, new_element_size == sizeof(struct vehicle_definition));

    vehicle_definition_v1 * old_struct = static_cast<vehicle_definition_v1 *>(old_element);
    vehicle_definition * new_struct = static_cast<vehicle_definition *>(new_element);
    s_vehicle_engine_definition * engine = NULL;
    s_vehicle_steering_control_definition * steering_control = NULL;
    s_vehicle_turning_control_definition * turning_control = NULL;

    memcpy(new_struct, old_struct, offsetof(vehicle_definition_v1, unit));
    memcpy(&new_struct->unit, &old_struct->unit, sizeof(new_struct->unit));

    new_struct->flags.set(_vehicle_frictionless_with_driver_bit, old_struct->flags.test(_vehicle_v1_flag_frictionless_with_driver_bit));
    new_struct->flags.set(_vehicle_autoaim_when_teamless_bit, old_struct->flags.test(_vehicle_v1_flag_autoaim_when_teamless_bit));
    new_struct->flags.set(_vehicle_ai_weapon_cannot_rotate_bit, old_struct->flags.test(_vehicle_v1_flag_ai_weapon_cannot_rotate_bit));
    new_struct->flags.set(_vehicle_ai_does_not_require_driver_bit, old_struct->flags.test(_vehicle_v1_flag_ai_does_not_require_driver_bit));
    new_struct->flags.set(_vehicle_ai_driver_enable_bit, old_struct->flags.test(_vehicle_v1_flag_ai_driver_enable_bit));
    new_struct->flags.set(_vehicle_ai_driver_flying_bit, old_struct->flags.test(_vehicle_v1_flag_ai_driver_flying_bit));
    new_struct->flags.set(_vehicle_ai_driver_can_sidestep_bit, old_struct->flags.test(_vehicle_v1_flag_ai_driver_can_sidestep_bit));
    new_struct->flags.set(_vehicle_ai_driver_hovering_bit, old_struct->flags.test(_vehicle_v1_flag_ai_driver_hovering_bit));
    new_struct->flags.set(_vehicle_noncombat_bit, old_struct->flags.test(_vehicle_v1_flag_noncombat_bit));
    new_struct->flags.set(_vehicle_causes_collision_damage_bit, !old_struct->flags.test(_vehicle_v1_flag_causes_collision_damage_bit));

    new_struct->havok_vehicle_physics = old_struct->havok_vehicle_physics;

    new_struct->training_type = static_cast<char>(old_struct->training_type);
    new_struct->vehicle_size = static_cast<char>(old_struct->vehicle_size);
    new_struct->flipping_angular_velocity_min = old_struct->flipping_angular_velocity_min;
    new_struct->flipping_angular_velocity_max = old_struct->flipping_angular_velocity_max;
    new_struct->crouch_transition_time = old_struct->crouch_transition_time;
    new_struct->runtime_crouch_transition_velocity = old_struct->runtime_crouch_transition_velocity;
    new_struct->seat_entrance_acceleration_scale = old_struct->seat_entrance_acceleration_scale;
    new_struct->seat_exit_acceleration_scale = old_struct->seat_exit_acceleration_scale;
    new_struct->blur_speed = old_struct->blur_speed;
    new_struct->flip_message = old_struct->flip_message;

    tag_reference_copy(&new_struct->suspension_sound, &old_struct->suspension_sound);
    tag_reference_copy(&new_struct->special_effect, &old_struct->special_effect);

    switch (old_struct->type)
    {
    case _vehicle_type_v1_human_tank:
        {
            tag_block_add_element(&new_struct->physics_types.tag_blocks[_vehicle_type_human_tank]);
            s_vehicle_human_tank_definition * human_tank = static_cast<s_vehicle_human_tank_definition *>(
                tag_block_get_element_with_size(&new_struct->physics_types.tag_blocks[_vehicle_type_human_tank], 0, sizeof(s_vehicle_human_tank_definition)));
            engine = &human_tank->engine;
            human_tank->forward_differential = old_struct->slide;
            human_tank->reverse_differential = human_tank->forward_differential;
            human_tank->forward_turn_scale = old_struct->forward_arc;
            human_tank->reverse_turn_scale = human_tank->forward_turn_scale;
            human_tank->wheel_circumference = old_struct->wheel_circumference;
        }
        break;
    case _vehicle_type_v1_human_jeep:
        {
            tag_block_add_element(&new_struct->physics_types.tag_blocks[_vehicle_type_human_jeep]);
            s_vehicle_human_jeep_definition * human_jeep = static_cast<s_vehicle_human_jeep_definition *>(
                tag_block_get_element_with_size(&new_struct->physics_types.tag_blocks[_vehicle_type_human_jeep], 0, sizeof(s_vehicle_human_jeep_definition)));
            engine = &human_jeep->engine;
            steering_control = &human_jeep->steering;
            turning_control = &human_jeep->turning;
            human_jeep->wheel_circumference = old_struct->wheel_circumference;
        }
        break;
    case _vehicle_type_v1_human_plane:
        {
            tag_block_add_element(&new_struct->physics_types.tag_blocks[_vehicle_type_human_plane]);
            s_vehicle_human_plane_definition * human_plane = static_cast<s_vehicle_human_plane_definition *>(
                tag_block_get_element_with_size(&new_struct->physics_types.tag_blocks[_vehicle_type_human_plane], 0, sizeof(s_vehicle_human_plane_definition)));
            human_plane->speed = old_struct->speed;
            human_plane->slide = old_struct->slide;
            human_plane->rise = old_struct->slide;
            human_plane->torque_scale = old_struct->torque_scale;
            human_plane->air_friction_deceleration_scale = old_struct->air_friction_deceleration_scale;
            human_plane->thrust_scale = old_struct->thrust_scale;
            human_plane->turn_rate_scale_when_boosting = 0.0f;
            human_plane->maximum_roll = 0.0f;
            if (old_struct->specific_type == 4)
            {
                human_plane->turn_rate_scale_when_boosting = 2.5f;
                human_plane->maximum_roll = 45.0f;
            }
        }
        break;
    case _vehicle_type_v1_alien_scout:
        {
            tag_block_add_element(&new_struct->physics_types.tag_blocks[_vehicle_type_alien_scout]);
            s_vehicle_alien_scout_definition * alien_scout = static_cast<s_vehicle_alien_scout_definition *>(
                tag_block_get_element_with_size(&new_struct->physics_types.tag_blocks[_vehicle_type_alien_scout], 0, sizeof(s_vehicle_alien_scout_definition)));
            steering_control = &alien_scout->steering;
            alien_scout->speed = old_struct->speed;
            alien_scout->slide = old_struct->slide;
            switch (old_struct->specific_type)
            {
            case 1:
                alien_scout->specific_type = s_vehicle_alien_scout_definition::_specific_type_ghost;
                break;
            case 2:
                alien_scout->specific_type = s_vehicle_alien_scout_definition::_specific_type_wraith;
                break;
            case 3:
                alien_scout->specific_type = s_vehicle_alien_scout_definition::_specific_type_spectre;
                break;
            }
        }
        break;
    case _vehicle_type_v1_alien_fighter:
        {
            tag_block_add_element(&new_struct->physics_types.tag_blocks[_vehicle_type_alien_fighter]);
            s_vehicle_alien_fighter_definition * alien_fighter = static_cast<s_vehicle_alien_fighter_definition *>(
                tag_block_get_element_with_size(&new_struct->physics_types.tag_blocks[_vehicle_type_alien_fighter], 0, sizeof(s_vehicle_alien_fighter_definition)));
            steering_control = &alien_fighter->steering;
            turning_control = &alien_fighter->turning;
            alien_fighter->speed = old_struct->speed;
            alien_fighter->slide = old_struct->slide;
            alien_fighter->torque_scale = old_struct->torque_scale;
            alien_fighter->fixed_gun_yaw = old_struct->fixed_gun_yaw;
            alien_fighter->fixed_gun_pitch = old_struct->fixed_gun_pitch;
            alien_fighter->maximum_trick_frequency = 1.5f;
            alien_fighter->loop_trick_duration = 1.5f;
            alien_fighter->roll_trick_duration = 1.5f;
            alien_fighter->zero_gravity_speed = 1.5f;
            alien_fighter->full_gravity_speed = 0.5f;
            alien_fighter->strafe_boost_scale_factor = 7.5f;
            alien_fighter->finger_off_stick_deceleration_factor = 0.1f;
            alien_fighter->cruising_throttle = 0.4f;
            alien_fighter->dive_speed_scale = 0.4f;
        }
        break;
    }

    if (steering_control != NULL)
    {
        steering_control->overdampen_cusp = old_struct->overdampen_cusp;
        steering_control->overdampen_exponent = old_struct->overdampen_exponent;
    }

    if (turning_control != NULL)
    {
        turning_control->turn_rate = old_struct->turn_rate;
        turning_control->turn = old_struct->turn;
    }

    if (engine != NULL)
    {
        engine->engine_moment = old_struct->engine_moment;
        engine->engine_max_angular_velocity = old_struct->engine_max_angular_velocity;
        tag_block_resize(&engine->gears, old_struct->gears.count);
        for (long gear_index = 0; gear_index < old_struct->gears.count; gear_index++)
        {
            s_vehicle_gear_definition_v1 * old_gear = static_cast<s_vehicle_gear_definition_v1 *>(
                tag_block_get_element_with_size(&old_struct->gears, gear_index, sizeof(s_vehicle_gear_definition_v1)));
            s_vehicle_gear_definition * new_gear = static_cast<s_vehicle_gear_definition *>(
                tag_block_get_element_with_size(&engine->gears, gear_index, sizeof(s_vehicle_gear_definition)));
            new_gear->minimum_time_above_theshold_to_upshift = old_gear->minimum_time_above_theshold_to_upshift;
            new_gear->up_shift_engine_scale = old_gear->up_shift_engine_scale;
            new_gear->gear_ratio = old_gear->gear_ratio;
            new_gear->minimum_time_below_theshold_to_downshift = old_gear->minimum_time_below_theshold_to_downshift;
            new_gear->down_shift_engine_scale = old_gear->down_shift_engine_scale;
        }
    }

    return true;
}

/* ---------- private code */
