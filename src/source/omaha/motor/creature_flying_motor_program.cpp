/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\creature_flying_motor_program.cpp"

#include "omaha\motor\creature_flying_motor_program.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\creatures\creature_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"
#include "omaha\motor\motor_animation.h"
#include "omaha\motor\motor_system_creature.h"
#include "omaha\profiler\profiler.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_creature_animation_mode_default = 282,
    k_creature_animation_flag_force_state_bit = 0,
    k_creature_animation_flag_skip_override_bit = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_motor_task_definition * creature_flying_task_list[] =
{
    &g_creature_default_task
};

c_motor_program_definition creature_flying_program_definition(
    creature_flying_activate,
    NULL,
    creature_flying_delete_program,
    generic_motor_program_submit,
    creature_flying_update,
    creature_flying_move,
    NULL,
    creature_flying_task_list,
    NUMBEROF(creature_flying_task_list),
    creature_flying_in_airborne_state,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL);

/* ---------- public code */

bool creature_flying_activate(long creature_index)
{
    s_creature_flying_state * creature = static_cast<s_creature_flying_state *>(
        object_get_and_verify_type(creature_index, FLAG(_object_type_creature)));
    creature->physics.set_mode(c_character_physics_component::_mode_flying);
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
    creature->flags.set(_creature_airborne_bit, true);
    return true;
}

void creature_flying_delete_program(long creature_index)
{
}

bool creature_flying_update(long creature_index)
{
    static long profile_index = profiler_add_new_definition("creature_flying_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 112);
    c_profile_instance timer(profile_index);
    if (g_profiler_collection_enabled)
    {
        timer.begin();
    }

    bool updated;
    s_creature_motor_definition const * creature_attributes;
    s_animation_control_data animation_controls;
    animation_controls.set_defaults();

    s_creature_flying_state * flying_creature = static_cast<s_creature_flying_state *>(
        object_get_and_verify_type(creature_index, FLAG(_object_type_creature)));
    creature_attributes = static_cast<s_creature_motor_definition const *>(
        tag_get(CREATURE_DEFINITION_TAG, flying_creature->object.definition_index));
    bool creature_is_killed = flying_creature->object.damage_flags.test(_object_dead_bit);
    updated = false;

    creature_verify_vectors(creature_index, "creature-update-begin");

    if (creature_is_killed && flying_creature->physics.get_mode() != c_character_physics_component::_mode_dead)
    {
        flying_creature->physics.set_mode(c_character_physics_component::_mode_dead);
    }

    if (flying_creature->object.havok_component_index != NONE)
    {
        updated |= creature_update_animation_desires(creature_index, &animation_controls);

        if (flying_creature->object.parent_object_index == NONE && !creature_is_killed)
        {
            creature_verify_vectors(creature_index, "pre-turning");
            character_physics_flying_update_turning(
                creature_index,
                &creature_attributes->physics.flying,
                game_tick_length(),
                &flying_creature->facing,
                &flying_creature->throttle,
                0.9f,
                &flying_creature->bank);
        }

        s_character_physics_update_input_datum physics_input;
        s_character_physics_update_output_datum physics_output;
        if (motor_system_creature_physics_update(creature_index, &physics_input, &physics_output))
        {
            flying_creature->object.forward = physics_output.forward;
            flying_creature->object.up = physics_output.up;
            vassert_tag_debug_untracked_jul_11_2011(
                158,
                valid_real_vector3d_axes2(&flying_creature->object.forward, &flying_creature->object.up),
                c_string_builder(
                    "%s creature given a bad forward and up (%f,%f,%f)x(%f,%f,%f)",
                    tag_get_name(flying_creature->object.definition_index),
                    flying_creature->object.forward.i,
                    flying_creature->object.forward.j,
                    flying_creature->object.forward.k,
                    flying_creature->object.up.i,
                    flying_creature->object.up.j,
                    flying_creature->object.up.k));
            flying_creature->physics.snap_facing(&flying_creature->object.forward, &flying_creature->object.up, &physics_input);
        }
    }

    creature_verify_vectors(creature_index, "pre-animation");

    s_animation_state_change_settings state_change;
    s_state_changes_requested state_changes;
    motor_animation_build_state_change_settings_from_control_data(
        creature_index,
        &animation_controls,
        &state_changes,
        &state_change);
    updated |= motor_program_execute_state_change_settings(
        creature_index,
        &state_change,
        animation_controls.state_is_urgent);
    return updated;
}

bool creature_update_animation_desires(long creature_index, s_animation_control_data * animation_control)
{
    s_creature_flying_state * creature = static_cast<s_creature_flying_state *>(
        object_get_and_verify_type(creature_index, FLAG(_object_type_creature)));
    c_animation_manager * animation_manager = static_cast<c_animation_manager *>(
        object_header_block_get(creature_index, &creature->object.animation));
    bool updated = false;

    assert_tag_debug_untracked_jul_11_2011(74, animation_control);

    animation_control->mode_desired = k_creature_animation_mode_default;
    animation_control->set_state_desired(k_creature_animation_mode_default);

    if (creature->object.damage_flags.test(_object_dead_bit))
    {
    }
    else
    {
        animation_control->mode_desired = creature->desired_animation_mode;
        animation_control->set_state_desired(creature->desired_animation_state);

        if ((creature->animation_flags & FLAG(k_creature_animation_flag_force_state_bit)) != 0)
        {
            creature->flags.set(_creature_use_animation_state_bit, true);
        }
        else if (creature->flags.test(_creature_use_animation_state_bit) &&
            (creature->animation_flags & FLAG(k_creature_animation_flag_skip_override_bit)) == 0)
        {
            animation_control->set_state_desired(
                animation_manager->get_state_name(),
                animation_manager->get_physics_animation_state());
        }

        updated = true;
    }

    return updated;
}

void s_animation_control_data::set_state_desired(long state, e_physics_animation_state physics_state)
{
    if (physics_state != _physics_animation_state_none)
    {
        set_physics_state_desired(static_cast<e_physics_animation_state>(
            *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(this) + 0x34)));
    }
    else
    {
        set_state_desired(state);
    }
}

void s_animation_control_data::set_physics_state_desired(e_physics_animation_state state)
{
    *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(this) + 0x34) = state;
    *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(this) + 0x30) =
        get_default_animation_state_from_physics_animation_state(state);
}

e_motor_program creature_flying_move(long creature_index)
{
    s_character_physics_move_output_datum physics_output;
    motor_system_creature_move(creature_index, &physics_output);
    return _motor_program_none;
}

bool creature_flying_in_airborne_state(long creature_index)
{
    return true;
}
