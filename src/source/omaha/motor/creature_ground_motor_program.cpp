/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\creature_ground_motor_program.cpp"

#include "omaha\motor\creature_ground_motor_program.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\ai\ai_creatures.h"
#include "omaha\creatures\creature_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"
#include "omaha\motor\action_system_internal.h"
#include "omaha\motor\motor_animation.h"
#include "omaha\motor\motor_request.h"
#include "omaha\motor\motor_system.h"
#include "omaha\motor\motor_system_creature.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\biped_definitions.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_creature_animation_mode_default = 282,
    k_creature_animation_state_infection_wrestle = 570,
    k_creature_animation_state_leap_airborne = 80,
    k_creature_animation_state_airborne = 32,
    k_creature_animation_flag_initiate_bit = 0,
    k_creature_animation_flag_override_bit = 2,
    k_creature_animation_flag_jump_bit = 4,
    k_creature_turning_speed_casual = 1,
    k_motor_resource_mask_all = 0x0F,
    k_object_mask_mover = 0x1803,
    k_object_mask_biped = 0x0001,
    k_object_mask_creature = 0x0800,
    k_damage_part_chest = 2,
    k_unit_ping_hard = 1,
};

/* ---------- definitions */

/* ---------- prototypes */

e_motor_result infect_task_submit(long creature_index, c_motor_request_base const * request);
bool infect_task_update(long object_index, c_motor_task * task);
bool infect_task_finished(long mover_index, c_motor_task * task);
bool infect_task_interrupted(long mover_index, c_motor_task * task);
bool creature_ground_activate(long creature_index);
void creature_ground_delete_program(long creature_index);
bool creature_ground_update(long creature_index);
bool creature_update_animation_desires(long creature_index, s_animation_control_data * animation_control);
void creature_update_turning(long creature_index);
void creature_update_movement_desires(long creature_index, s_animation_control_data * animation_control, e_physics_animation_state animation_state);
e_motor_program creature_ground_move(long creature_index);
bool creature_move_update_jumping(long creature_index);
bool creature_ground_in_airborne_state(long creature_index);

/* ---------- private variables */

static float const k_creature_minimum_airborne_time = 0.15f;
static float const k_creature_climb_any_surface_stickyness_scale = 2.0f;
static float const k_creature_minimum_on_ground_time = 0.15f;
static float const k_creature_facing_epsilon = 0.0001f;
static float const k_unit_interpolation_time_short = 0.1f;

static s_motor_task_definition x_creature_ground_infect_task =
{
    _motor_task_infect,
    const_cast<char *>("creature_ground_infect"),
    infect_task_submit,
    NULL,
    infect_task_update,
    NULL,
    reinterpret_cast<void (*)(long, c_motor_task *)>(infect_task_interrupted),
    infect_task_finished
};

static s_motor_task_definition * creature_ground_task_list[] =
{
    &g_creature_default_task,
    &x_creature_ground_infect_task
};

/* ---------- globals */

c_motor_program_definition creature_ground_program_definition(
    creature_ground_activate,
    NULL,
    creature_ground_delete_program,
    generic_motor_program_submit,
    creature_ground_update,
    creature_ground_move,
    NULL,
    creature_ground_task_list,
    static_cast<short>(NUMBEROF(creature_ground_task_list)),
    creature_ground_in_airborne_state,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL);

/* ---------- public code */

e_motor_result infect_task_submit(long creature_index, c_motor_request_base const * base_request)
{
    e_motor_result result = _motor_failed;
    c_motor_request_infect const * request = static_cast<c_motor_request_infect const *>(
        base_request->cast_to(_motor_task_infect));

    assert_tag_debug_untracked_jul_11_2011(75, request);

    c_motor_task * task = motor_task_set_mode_and_state(
        creature_index,
        request->m_task,
        request->m_action,
        k_creature_animation_mode_default,
        k_creature_animation_state_infection_wrestle,
        k_unit_interpolation_time_short,
        k_motor_resource_mask_all,
        k_animation_state_change_zero_flags,
        k_animation_playback_default_flags,
        request->force());

    if (task != NULL)
    {
        object_reset_interpolation(creature_index);
        object_disconnect_from_physics(creature_index);

        long target_mover_index = request->target_mover_index;
        if (target_mover_index != NONE)
        {
            real_point3d origin;
            vector3d forward;
            vector3d up;

            object_get_origin(target_mover_index, &origin);
            object_get_orientation(target_mover_index, &forward, &up);
            object_set_position(creature_index, &origin, &forward, &up, NULL);
            object_set_velocities(creature_index, global_zero_vector3d, global_zero_vector3d);
        }

        reinterpret_cast<s_motor_task_generic *>(task)->m_data = target_mover_index;
        reinterpret_cast<s_motor_task_generic *>(task)->m_timer = request->ticks;
        result = _motor_persistent;
    }

    return result;
}

bool infect_task_update(long object_index, c_motor_task * task)
{
    bool result = false;
    return result;
}

bool infect_task_finished(long mover_index, c_motor_task * task)
{
    return false;
}

bool infect_task_interrupted(long mover_index, c_motor_task * task)
{
    s_mover_infect_datum * mover = static_cast<s_mover_infect_datum *>(
        object_get_and_verify_type(mover_index, k_object_mask_mover));
    if (mover->parent_object_index == NONE)
    {
        object_reconnect_to_physics(mover_index);
    }

    s_biped_infect_datum const * biped = static_cast<s_biped_infect_datum const *>(
        object_try_and_get_and_verify_type(reinterpret_cast<s_motor_task_generic *>(task)->m_data, k_object_mask_biped));
    if (biped != NULL && action_executing(reinterpret_cast<s_motor_task_generic *>(task)->m_data, _action_get_infected))
    {
        biped_definition const * definition = static_cast<biped_definition const *>(
            tag_get(BIPED_DEFINITION_TAG, biped->definition_index));
        if (definition->biped.reanimation_character.index != NONE)
        {
            motor_task_interrupt(reinterpret_cast<s_motor_task_generic *>(task)->m_data, k_motor_resource_mask_all, 0);

            {
                c_motor_request_weapon_draw draw_request;
                draw_request.setup(_action_none, true, true);
                motor_system_submit(reinterpret_cast<s_motor_task_generic *>(task)->m_data, &draw_request);
            }

            {
                action_request ping_request;
                ping_request.type = _action_ping;
                ping_request.ping.ping_type = k_unit_ping_hard;
                scale_vector3d(&biped->forward, -1.0f, &ping_request.ping.incoming_direction);
                ping_request.ping.incoming_direction_valid = true;
                ping_request.ping.damage_part = k_damage_part_chest;
                action_submit(reinterpret_cast<s_motor_task_generic *>(task)->m_data, &ping_request);
            }
        }
    }

    return true;
}

bool creature_ground_activate(long creature_index)
{
    s_creature_ground_datum * creature = static_cast<s_creature_ground_datum *>(
        object_get_and_verify_type(creature_index, k_object_mask_creature));
    s_creature_ground_motor_state * motor_state = static_cast<s_creature_ground_motor_state *>(
        object_header_block_get(creature_index, &creature->motor_state));

    creature->flags.set(_creature_airborne_bit, true);
    creature->physics.set_mode(c_character_physics_component::_mode_ground);
    c_animation_state_change_flags state_change_flags(2);
    motor_task_set_mode_and_state(
        creature_index,
        _motor_task_default,
        _action_none,
        1,
        1,
        0.0f,
        1,
        state_change_flags,
        k_animation_playback_default_looping_flags,
        false);
    creature_verify_vectors(creature_index, "creation");
    motor_state->allow_movement_animation = false;
    motor_state->airborne_ticks = 0;
    motor_state->off_ground_ticks = 0;

    return true;
}

void creature_ground_delete_program(long creature_index)
{
}

bool creature_ground_update(long creature_index)
{
    static long profile_index = profiler_add_new_definition("creature_ground_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 493);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    s_animation_control_data animation_control_data;
    animation_control_data.set_defaults();

    s_creature_ground_datum const * creature = static_cast<s_creature_ground_datum const *>(
        object_get_and_verify_type(creature_index, k_object_mask_creature));
    bool awake = false;

    creature_verify_vectors(creature_index, "creature-update-begin");

    if (creature->object.havok_component_index != NONE)
    {
        awake |= creature_update_animation_desires(creature_index, &animation_control_data);

        if (creature->object.parent_object_index == NONE)
        {
            creature_update_turning(creature_index);
        }

        {
            s_character_physics_update_input_datum physics_input;
            s_character_physics_update_output_datum physics_output;

            if (motor_system_creature_physics_update(creature_index, &physics_input, &physics_output))
            {
                creature_update_movement_desires(
                    creature_index,
                    &animation_control_data,
                    static_cast<e_physics_animation_state>(physics_output.animation_state));
            }
        }
    }

    creature_verify_vectors(creature_index, "pre-animation");

    s_animation_state_change_settings change_settings;
    s_state_changes_requested state_changes_found;

    motor_animation_build_state_change_settings_from_control_data(
        creature_index,
        &animation_control_data,
        &state_changes_found,
        &change_settings);
    awake |= motor_program_execute_state_change_settings(
        creature_index,
        &change_settings,
        animation_control_data.state_is_urgent);

    return awake;
}

bool creature_update_animation_desires(long creature_index, s_animation_control_data * animation_control)
{
    s_creature_ground_datum * creature = static_cast<s_creature_ground_datum *>(
        object_get_and_verify_type(creature_index, k_object_mask_creature));
    c_animation_manager * animation_manager = static_cast<c_animation_manager *>(
        object_header_block_get(creature_index, &creature->object.animation));
    s_creature_ground_motor_state * motor_state = static_cast<s_creature_ground_motor_state *>(
        object_header_block_get(creature_index, &creature->motor_state));
    bool awake = false;

    assert_tag_debug_untracked_jul_11_2011(297, animation_control);

    animation_control->mode_desired = k_creature_animation_mode_default;
    animation_control->set_state_desired(k_creature_animation_mode_default);
    motor_state->allow_movement_animation = false;

    if (creature->object.damage_flags.test(_object_dead_bit))
    {
    }
    else
    {
        animation_control->mode_desired = creature->desired_animation_mode;
        animation_control->set_state_desired(creature->desired_animation_state);

        if ((creature->animation_flags & FLAG(k_creature_animation_flag_initiate_bit)) != 0)
        {
            creature->flags.set(_creature_use_animation_state_bit, true);
        }
        else if (creature->flags.test(_creature_use_animation_state_bit) &&
            (creature->animation_flags & FLAG(k_creature_animation_flag_override_bit)) == 0)
        {
            animation_control->set_state_desired(
                animation_manager->get_state_name(),
                animation_manager->get_physics_animation_state());
        }
        else
        {
            motor_state->allow_movement_animation = true;
        }

        awake = true;
    }

    return awake;
}

void creature_update_turning(long creature_index)
{
    s_creature_ground_datum * creature = static_cast<s_creature_ground_datum *>(
        object_get_and_verify_type(creature_index, k_object_mask_creature));
    s_creature_ground_definition const * creature_definition = static_cast<s_creature_ground_definition const *>(
        tag_get(CREATURE_DEFINITION_TAG, creature->object.definition_index));

    creature_verify_vectors(creature_index, "pre-turning");

    if (!motor_animation_resource_busy(creature_index, _motor_resource_state))
    {
        float angular_velocity_limit = creature_definition->turning_velocity_maximum;
        float angular_acceleration_limit = creature_definition->turning_acceleration_maximum;

        if (creature->turning_speed == 1u)
        {
            angular_velocity_limit *= creature_definition->casual_turning_modifier;
            angular_acceleration_limit *= creature_definition->casual_turning_modifier;
        }

        vector3d new_facing_vector;
        vector3d new_turning_velocity;
        if (angular_velocity_limit == 0.0f && angular_acceleration_limit == 0.0f)
        {
            new_facing_vector = creature->facing;
            new_turning_velocity = *global_zero_vector3d;
        }
        else
        {
            creature_get_facing_vector(creature_index, &new_facing_vector);
            new_turning_velocity = creature->turning_velocity;
            angular_accelerate_to_position(
                &new_facing_vector,
                &creature->facing,
                game_tick_length(),
                &new_turning_velocity,
                angular_velocity_limit,
                angular_acceleration_limit,
                false);
        }

        {
            vector3d pitch_turning_velocity = *global_zero_vector3d;
            vector3d up;
            vector3d forward;
            vector3d left;
            vector3d new_up;
            vector3d old_forward;
            vector3d old_left;

            object_get_orientation(creature_index, NULL, &up);
            real_vector3d_build_axes_from_vectors(&new_facing_vector, &creature->up, &forward, &left, &new_up);
            real_vector3d_build_axes_from_vectors(&new_facing_vector, &up, &old_forward, &old_left, &up);

            if (angle_between_vectors3d(&new_up, &up) > angular_velocity_limit * game_tick_length())
            {
                angular_accelerate_to_position(
                    &up,
                    &new_up,
                    game_tick_length(),
                    &pitch_turning_velocity,
                    angular_velocity_limit,
                    2.0f * angular_acceleration_limit,
                    false);
                real_vector3d_build_axes_from_vectors(&new_facing_vector, &up, &old_forward, &old_left, &up);
            }
            else
            {
                up = new_up;
            }

            {
                real_point3d position = creature->object.relative_position;
                object_type_fix_transform(creature_index, &position, &forward, &up);

                vassert_tag_debug_untracked_jul_11_2011(
                    410,
                    valid_real_vector3d_axes2(&forward, &up),
                    c_string_builder(
                        "%s, %s: assert_valid_real_vector3d_axes2(%f, %f, %f / %f, %f, %f)",
                        "&forward",
                        "&up",
                        forward.i,
                        forward.j,
                        forward.k,
                        up.i,
                        up.j,
                        up.k));

                float up_delta = dot_product3d(&up, &creature->object.up);
                float forward_delta = dot_product3d(&forward, &creature->object.forward);

                if (up_delta < 1.0f - k_creature_facing_epsilon || forward_delta < 1.0f - k_creature_facing_epsilon)
                {
                    creature->object.up = up;
                    creature->object.forward = forward;
                    object_set_requires_motion(creature_index);
                }
            }

            creature->turning_velocity = new_turning_velocity;
        }

        creature_verify_vectors(creature_index, "post-turning");
    }
}

void creature_update_movement_desires(
    long creature_index,
    s_animation_control_data * animation_control,
    e_physics_animation_state animation_state)
{
    s_creature_ground_datum const * creature = static_cast<s_creature_ground_datum const *>(
        object_get_and_verify_type(creature_index, k_object_mask_creature));
    s_creature_ground_motor_state const * motor_state = static_cast<s_creature_ground_motor_state const *>(
        object_header_block_get(creature_index, &creature->motor_state));

    assert_tag_debug_untracked_jul_11_2011(445, animation_control);

    if (motor_state->allow_movement_animation)
    {
        bool handled = false;

        if (creature->flags.test(_creature_airborne_bit) &&
            (creature->physics.get_mode() == c_character_physics_component::_mode_ground ||
                creature->physics.get_mode() == c_character_physics_component::_mode_dead) &&
            creature->object.parent_object_index == NONE)
        {
            if (creature->object.linear_velocity.k > 0.0f)
            {
                animation_control->set_state_desired(k_creature_animation_state_leap_airborne);
            }
            else
            {
                animation_control->set_state_desired(k_creature_animation_state_airborne);
            }
            handled = true;
        }

        if (!handled)
        {
            switch (animation_state)
            {
                case _physics_animation_state_none:
                    break;
                case _physics_animation_state_idle:
                case _physics_animation_state_move_front:
                case _physics_animation_state_move_back:
                case _physics_animation_state_move_left:
                case _physics_animation_state_move_right:
                    animation_control->set_physics_state_desired(animation_state);
                    break;
            }
        }
    }
}

e_motor_program creature_ground_move(long creature_index)
{
    s_creature_ground_datum * creature = static_cast<s_creature_ground_datum *>(
        object_get_and_verify_type(creature_index, k_object_mask_creature));
    e_motor_program result = _motor_program_none;
    s_character_physics_move_output_datum physics_output;
    bool physics_valid = motor_system_creature_move(creature_index, &physics_output);

    if (creature->object.havok_component_index != NONE)
    {
        s_creature_ground_motor_state * motor_state = static_cast<s_creature_ground_motor_state *>(
            object_header_block_get(creature_index, &creature->motor_state));
        s_creature_ground_definition const * creature_definition = static_cast<s_creature_ground_definition const *>(
            tag_get(CREATURE_DEFINITION_TAG, creature->object.definition_index));
        bool jumped = creature_move_update_jumping(creature_index);

        if (physics_valid)
        {
            if (creature->flags.test(_creature_airborne_bit))
            {
                if (!TEST_BIT(physics_output.flags, s_character_physics_move_output_datum::_no_contact_with_ground_bit))
                {
                    float const min_airborne_time = k_creature_minimum_airborne_time *
                        (creature_definition->physics.physics_flags.test(s_character_physics_definition::_climb_any_surface_bit)
                            ? k_creature_climb_any_surface_stickyness_scale
                            : 1.0f);

                    if (game_ticks_to_seconds(static_cast<float>(motor_state->airborne_ticks)) > min_airborne_time)
                    {
                        creature->flags.set(_creature_airborne_bit, false);
                    }
                }
            }
            else if (jumped)
            {
                creature->flags.set(_creature_airborne_bit, true);
            }
            else if (TEST_BIT(physics_output.flags, s_character_physics_move_output_datum::_no_contact_with_ground_bit))
            {
                float const min_ground_time = k_creature_minimum_on_ground_time *
                    (creature_definition->physics.physics_flags.test(s_character_physics_definition::_climb_any_surface_bit)
                        ? k_creature_climb_any_surface_stickyness_scale
                        : 1.0f);

                motor_state->off_ground_ticks = static_cast<unsigned char>(MIN(motor_state->off_ground_ticks + 1, 254));

                if (game_ticks_to_seconds(static_cast<float>(motor_state->off_ground_ticks)) > min_ground_time)
                {
                    creature->flags.set(_creature_airborne_bit, true);
                }
            }
            else
            {
                motor_state->off_ground_ticks = 0;
            }

            if (creature->flags.test(_creature_airborne_bit))
            {
                motor_state->airborne_ticks = static_cast<unsigned char>(MIN(motor_state->airborne_ticks + 1, 254));
                motor_state->off_ground_ticks = 0;
            }
            else
            {
                motor_state->airborne_ticks = 0;
            }
        }
    }

    return result;
}

bool creature_move_update_jumping(long creature_index)
{
    bool jumped = false;
    s_creature_ground_datum const * creature = static_cast<s_creature_ground_datum const *>(
        object_get_and_verify_type(creature_index, k_object_mask_creature));

    if ((creature->animation_flags & FLAG(k_creature_animation_flag_jump_bit)) != 0 &&
        !creature->flags.test(_creature_airborne_bit) &&
        creature->ai_type != NONE)
    {
        vector3d translational_velocity;

        if (ai_creature_aim_jump(creature_index, &translational_velocity))
        {
            object_set_velocities(creature_index, &translational_velocity, NULL);
            jumped = true;
        }
    }

    return jumped;
}

bool creature_ground_in_airborne_state(long creature_index)
{
    s_creature_ground_datum const * creature = static_cast<s_creature_ground_datum const *>(
        object_get_and_verify_type(creature_index, k_object_mask_creature));
    return creature->flags.test(_creature_airborne_bit);
}
