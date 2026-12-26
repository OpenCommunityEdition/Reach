/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\motor_system_creature.cpp"

#include "omaha\motor\motor_system_creature.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\location.h"
#include "omaha\creatures\creature_definitions.h"
#include "omaha\creatures\creatures.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\physics\physics_constants.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool motor_system_creature_physics_update(long creature_index, s_character_physics_update_input_datum * physics_input, s_character_physics_update_output_datum * physics_output)
{
    s_creature_motor_datum * creature = static_cast<s_creature_motor_datum *>(object_get_and_verify_type(creature_index, FLAG(_object_type_creature)));
    s_creature_motor_definition const * creature_definition = static_cast<s_creature_motor_definition const *>(tag_get(CREATURE_DEFINITION_TAG, creature->object.definition_index));
    c_animation_manager * animation_manager = static_cast<c_animation_manager *>(object_header_block_get(creature_index, &creature->object.animation));
    float const movement_scale = 1.0f;
    bool result = true;
    vector3d translational_velocity;
    real_point3d position;

    object_get_origin(creature_index, &position);

    if (creature_definition->physics_flags.test(s_character_physics_definition::_flag_not_physical_bit))
    {
        translational_velocity = creature->object.linear_velocity;
    }
    else
    {
        object_get_velocities(creature_index, &translational_velocity, NULL);
    }

    character_physics_update_input_datum_initialize(
        creature_index,
        physics_input,
        &creature->creature.physics,
        &creature_definition->physics,
        creature->object.havok_component_index,
        animation_manager,
        movement_scale,
        _havok_group_creatures,
        creature->object.physics_flags.test(_object_connected_to_physics_bit),
        false,
        true,
        false,
        creature->object.physics_flags.test(_object_physics_at_rest_bit),
        creature->creature.flags.test(_creature_airborne_bit),
        creature->creature.flags.test(_creature_contact_with_ground_bit),
        creature->creature.flags.test(_creature_slipping_bit),
        false,
        creature_definition->physics_flags.test(s_character_physics_definition::_flag_climb_any_surface_bit),
        false,
        false,
        global_gravity_get(object_get_location(creature_index)),
        1.0f,
        &creature->creature.control_data.throttle,
        &position,
        &creature->object.forward,
        &creature->object.up,
        &creature->object.forward,
        &creature->object.forward,
        &translational_velocity,
        NULL);

    switch (creature->creature.physics.get_mode())
    {
    case c_character_physics_component::_mode_flying:
        character_physics_update_input_datum_initialize_flying(
            creature_index,
            physics_input,
            &creature->creature.physics,
            creature->creature.bank,
            0.0f);
        creature->creature.physics.snap_facing(&creature->object.forward, &creature->object.up, physics_input);
        break;
    case c_character_physics_component::_mode_ground:
        character_physics_update_input_datum_initialize_ground(
            physics_input,
            &creature->creature.physics,
            false,
            false,
            creature->creature.flags.test(_creature_effected_by_phantom_this_tick_bit),
            false,
            0.0f,
            0.0f,
            0);
        break;
    case c_character_physics_component::_mode_dead:
        {
            bool in_relaxation_state = animation_manager->state_channel_reached_last_frame();
            character_physics_update_input_datum_initialize_dead(
                physics_input,
                &creature->creature.physics,
                false,
                false,
                true,
                in_relaxation_state);
        }
        break;
    default:
        break;
    }

    creature->creature.physics.update(physics_output, physics_input);

    creature->creature.flags.set(_creature_moving_bit, magnitude_squared3d(&physics_input->desired_movement_speed) > 0.0f);

    {
        bool remain_active = creature_should_remain_active(creature_index);
        object_set_desired_velocities(creature_index, &physics_output->new_velocity, NULL, remain_active);
    }

    return result;
}

bool creature_should_remain_active(long creature_index)
{
    s_creature_motor_datum const * creature = static_cast<s_creature_motor_datum const *>(object_get_and_verify_type(creature_index, FLAG(_object_type_creature)));
    bool remain_active = false;

    if (!creature->object.damage_flags.test(_object_dead_bit))
    {
        if (creature->creature.flags.test(_creature_airborne_bit) || creature->creature.flags.test(_creature_moving_bit))
        {
            remain_active = true;
        }
    }

    return remain_active;
}

bool motor_system_creature_move(long creature_index, s_character_physics_move_output_datum * physics_output)
{
    s_creature_motor_datum * creature = static_cast<s_creature_motor_datum *>(object_get_and_verify_type(creature_index, FLAG(_object_type_creature)));
    s_creature_motor_definition const * creature_definition = static_cast<s_creature_motor_definition const *>(tag_get(CREATURE_DEFINITION_TAG, creature->object.definition_index));
    bool result = false;

    if (creature->object.havok_component_index != NONE)
    {
        c_havok_component const * havok_component = get_havok_component(creature->object.havok_component_index);

        if (havok_component->is_active() || !creature->object.physics_flags.test(_object_connected_to_physics_bit))
        {
            s_character_physics_move_input_datum physics_input;
            real_point3d position;

            object_get_origin(creature_index, &position);

            character_physics_move_input_datum_initialize(
                &physics_input,
                &creature->creature.physics,
                &creature_definition->physics,
                creature_index,
                creature->object.havok_component_index,
                creature->object.physics_flags.test(_object_physics_at_rest_bit),
                creature->creature.flags.test(_creature_airborne_bit),
                false,
                false,
                false,
                creature_definition->physics_flags.test(s_character_physics_definition::_flag_climb_any_surface_bit),
                false,
                false,
                &position,
                &creature->object.up,
                &creature->object.forward,
                &creature->creature.control_data.throttle);

            switch (creature->creature.physics.get_mode())
            {
            case c_character_physics_component::_mode_flying:
                character_physics_move_input_datum_initialize_flying(&physics_input, &creature->creature.physics);
                break;
            case c_character_physics_component::_mode_ground:
                character_physics_move_input_datum_initialize_ground(&physics_input, &creature->creature.physics, true);
                break;
            case c_character_physics_component::_mode_dead:
                character_physics_move_input_datum_initialize_dead(&physics_input, &creature->creature.physics, false);
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(215, "unreachable");
                break;
            }

            creature->creature.physics.move(physics_output, &physics_input);

            creature->object.physics_flags.set(
                _object_accepted_local_physics_bit,
                TEST_BIT(physics_output->flags, s_character_physics_move_output_datum::_localized_physics_accepted_bit) != 0);
            creature->creature.flags.set(
                _creature_contact_with_ground_bit,
                !TEST_BIT(physics_output->flags, s_character_physics_move_output_datum::_no_contact_with_ground_bit));

            result = true;
        }

        if (creature_definition->physics_flags.test(s_character_physics_definition::_flag_not_physical_bit))
        {
            creature->object.physics_flags.set(_object_physics_at_rest_bit, false);
        }
    }

    return result;
}
