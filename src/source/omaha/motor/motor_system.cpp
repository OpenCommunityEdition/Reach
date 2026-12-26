/* ---------- headers */

#include "omaha\motor\motor_system.h"

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\animations\mixing_board\channels\animation_channel.h"
#include "omaha\motor\motor_system_internal.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"

/* ---------- constants */

#define k_motor_system_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\motor_system.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_debug_motor_system = false;

char * g_motor_resource_names[] =
{
    const_cast<char *>("state"),
    const_cast<char *>("overlay"),
    const_cast<char *>("primary_impulse"),
    const_cast<char *>("secondary_impulse"),
};

/* ---------- public code */

bool motor_system_update(long mover_index)
{
    object_datum * mover = static_cast<object_datum *>(object_get_and_verify_type(mover_index, _object_type_mask_mover));
    c_motor_program_state * program_state = static_cast<c_motor_program_state *>(object_header_block_get(mover_index, &mover->mover.motor_state));
    bool result = false;

    if (program_state->definition_get() != 0)
    {
        assert_decomp(program_state->definition_get()->update, k_motor_system_file, 73);

        result |= motor_task_update(mover_index);
        result |= action_update(mover_index);
        result |= program_state->definition_get()->update(mover_index);
        result |= motor_system_object_post_update(mover_index);
    }

    return result;
}

e_motor_result motor_system_submit(long object_index, c_motor_request_base const * request)
{
    assert_decomp(!objects_move_multithreading_enabled || !objects_move_in_progress(), k_motor_system_file, 95);

    object_datum * mover = static_cast<object_datum *>(object_get_and_verify_type(object_index, _object_type_mask_mover));
    c_motor_program_state * program_state = static_cast<c_motor_program_state *>(object_header_block_get(object_index, &mover->mover.motor_state));
    e_motor_result result = _motor_failed;

    if (VALID_INDEX(program_state->m_program_type, k_motor_program_type_count))
    {
        c_motor_program_definition * program = program_state->definition_get();

        assert_decomp(request->valid(), k_motor_system_file, 104);

        if (program != 0 && program->submit != 0)
        {
            result = program->submit(object_index, request);
            if (result == _motor_persistent)
            {
                assert_decomp(motor_task_find(object_index, request->m_task) != NULL, k_motor_system_file, 113);
            }
        }
    }

    return result;
}

bool c_motor_request_base::valid(void) const
{
    return m_valid;
}

bool motor_task_update(long mover_index)
{
    assert_decomp(!objects_move_multithreading_enabled || !objects_move_in_progress(), k_motor_system_file, 125);

    bool awake = false;

    for (short resource_index = 0; resource_index < k_motor_resource_count; resource_index++)
    {
        c_motor_task * task = motor_task_get(mover_index, static_cast<e_motor_resource>(resource_index));

        if (task != 0 && task->valid())
        {
            bool is_default = task->m_task == _motor_task_default;
            c_motor_program_definition * program_definition = debug_motor_program_definition_get(task->m_program);
            s_motor_task_definition * task_definition = program_definition->find_task_definition(static_cast<e_motor_task>(task->m_task));

            awake |= !is_default;

            if (task_definition != 0)
            {
                if (task_definition->update != 0 && !task_definition->update(mover_index, task))
                {
                    c_animation_channel * channel = motor_animation_task_get_channel(mover_index, task);

                    motor_system_finished(mover_index, task, channel);
                }
            }
            else if (!is_default)
            {
                generate_event(
                    _event_critical,
                    "game:motor: Object %s is executing a task of type %d (motor_system_constants.cpp) that it does not understand. POTENTIAL BUG!",
                    (mover_index != NONE) ? object_describe(mover_index) : "UNKNOWN",
                    task->m_task);
            }
        }
    }

    return awake;
}

void motor_system_animation_event(long mover_index, c_motor_task * task, t_animation_frame_event_flags event_flags)
{
    if (task != 0 && task->valid())
    {
        c_motor_program_definition * program_definition = debug_motor_program_definition_get(task->m_program);
        s_motor_task_definition * task_definition = program_definition->find_task_definition(static_cast<e_motor_task>(task->m_task));

        if (task_definition != 0 && task_definition->motor_event != 0)
        {
            task_definition->motor_event(mover_index, task, _motor_event_animation_event);
        }

        if (task->m_action != _action_none)
        {
            s_action_definition const * action_definition = action_get_definition(task->m_action);

            if (action_definition->action_event != 0)
            {
                action_definition->action_event(mover_index, task->m_action, event_flags);
            }
        }
    }
}

void motor_system_event(long mover_index, c_motor_task * task, e_motor_event event_type)
{
    if (task != 0 && task->valid())
    {
        c_motor_program_definition * program_definition = debug_motor_program_definition_get(task->m_program);
        s_motor_task_definition * task_definition = program_definition->find_task_definition(static_cast<e_motor_task>(task->m_task));

        if (task_definition != 0 && task_definition->motor_event != 0)
        {
            task_definition->motor_event(mover_index, task, event_type);
        }
    }
}

void motor_system_end_all_tasks(long mover_index)
{
    for (e_motor_resource resource_index = _motor_resource_state; resource_index < k_motor_resource_count; resource_index++)
    {
        c_animation_channel * animation_channel = motor_animation_resource_get_channel(mover_index, resource_index);
        c_motor_task * motor_task = motor_task_get(mover_index, resource_index);

        if (motor_task != 0 && motor_task->valid())
        {
            motor_system_finished(mover_index, motor_task, animation_channel);
        }
    }
}

e_motor_resource operator++(e_motor_resource & value, int)
{
    e_motor_resource old_value = value;
    value = static_cast<e_motor_resource>(value + 1);
    return old_value;
}

bool motor_system_finished(long mover_index, c_motor_task * task, c_animation_channel * channel)
{
    assert_decomp(task, k_motor_system_file, 229);
    assert_decomp(!objects_move_multithreading_enabled || !objects_move_in_progress(), k_motor_system_file, 230);

    c_motor_program_definition * program_definition = debug_motor_program_definition_get(task->m_program);
    s_motor_task_definition * task_definition = program_definition->find_task_definition(static_cast<e_motor_task>(task->m_task));
    // Preserve the pre-callback task for debugging if the handler clears it.
    c_motor_task saved_task = *task;
    bool finished = !task->program_default();

    if (channel->playback_complete() && !task->m_allow_playback_complete)
    {
        finished = false;
    }

    if (task_definition != 0 && task_definition->finished != 0)
    {
        bool task_finished = task_definition->finished(mover_index, task);
        if (finished)
        {
            finished = task_finished;
        }
    }

    if (finished)
    {
        if (channel != 0 && channel->valid() && !channel->get_state_flags().test(_animation_state_flag_bit_3))
        {
            channel->set_playback_complete();
        }

        e_action action = task->m_action;

        task->clear();

        if (action != _action_none)
        {
            action_finished(mover_index, action);
        }
    }

    return finished;
}

t_animation_state_flags const & c_animation_channel::get_state_flags(void) const
{
    return m_state_flags;
}

void motor_system_interrupted(long mover_index, c_motor_task * task, bool clear_animation_channel)
{
    assert_decomp(!objects_move_multithreading_enabled || !objects_move_in_progress(), k_motor_system_file, 293);

    if (!task->interrupted())
    {
        c_motor_program_definition * program_definition = debug_motor_program_definition_get(task->m_program);
        s_motor_task_definition * task_definition = program_definition->find_task_definition(static_cast<e_motor_task>(task->m_task));

        task->interrupt();

        if (task_definition != 0 && task_definition->interrupted != 0)
        {
            task_definition->interrupted(mover_index, task);
        }

        if (task->m_action != _action_none)
        {
            s_action_definition const * action_definition = action_get_definition(task->m_action);

            if (action_definition->interrupt != 0)
            {
                action_definition->interrupt(mover_index, task->m_action);
            }
        }

        if (clear_animation_channel)
        {
            c_animation_channel * channel = motor_animation_task_get_channel(mover_index, task);

            channel->reset();
        }

        task->clear();
    }
    else
    {
        generate_event(_event_warning, "motor_system: mover index 0x%08X has nested interruptions", mover_index);

        if (clear_animation_channel)
        {
            c_animation_channel * channel = motor_animation_task_get_channel(mover_index, task);

            channel->reset();
        }
    }
}

bool motor_system_object_post_update(long object_index)
{
    assert_decomp(!objects_move_multithreading_enabled || !objects_move_in_progress(), k_motor_system_file, 349);

    s_motor_object_datum * object = static_cast<s_motor_object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFF));
    bool awake = false;

    if (object->object.havok_component_index != NONE)
    {
        if (object->object.physics_flags.test(_object_physics_at_rest_bit))
        {
            c_animation_manager * animation_manager = static_cast<c_animation_manager *>(object_header_block_get(object_index, &object->object.animation));

            if (animation_manager != 0 && animation_manager->valid() && animation_manager->active_channel_playing())
            {
                awake = true;
            }
        }
        else
        {
            awake = true;
        }

        if (awake)
        {
            object->last_motion_time = game_time_get();
            object_set_requires_motion(object_index);
        }
    }

    return awake;
}

bool motor_system_program_handles_task(e_motor_program program, e_motor_task task_type)
{
    c_motor_program_definition * program_definition = debug_motor_program_definition_get(program);

    return program_definition->find_task_definition(task_type) != 0;
}

bool motor_system_in_airborne_state(long object_index)
{
    c_motor_program_state * program_state = static_cast<c_motor_program_state *>(object_header_block_get(object_index, &static_cast<object_datum *>(object_get_and_verify_type(object_index, _object_type_mask_mover))->mover.motor_state));
    c_motor_program_definition * program = program_state->definition_get();
    bool result = false;

    if (program->in_airborne_state != 0)
    {
        result = program->in_airborne_state(object_index);
    }

    return result;
}

bool motor_system_stunned(long object_index)
{
    s_motor_object_datum * object = static_cast<s_motor_object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFF));
    bool result = false;

    switch (object->object.m_object_identifier.get_type())
    {
    case _object_type_biped:
        {
            s_motor_object_datum * biped = object;

            result = biped->stun_ticks > 0;
        }
        break;
    }

    return result;
}

short motor_system_relaxation_state(long object_index)
{
    c_motor_program_state * program_state = static_cast<c_motor_program_state *>(object_header_block_get(object_index, &static_cast<object_datum *>(object_get_and_verify_type(object_index, _object_type_mask_mover))->mover.motor_state));
    c_motor_program_definition * program = program_state->definition_get();
    short result = 0;

    if (program->relaxation_state != 0)
    {
        result = program->relaxation_state(object_index);
    }

    return result;
}

bool motor_system_is_super_collidable_ragdoll(long object_index)
{
    c_motor_program_state * program_state = static_cast<c_motor_program_state *>(object_header_block_get(object_index, &static_cast<object_datum *>(object_get_and_verify_type(object_index, _object_type_mask_mover))->mover.motor_state));
    c_motor_program_definition * program = program_state->definition_get();
    bool result = false;

    if (program->is_super_collidable_ragdoll != 0)
    {
        result = program->is_super_collidable_ragdoll(object_index);
    }

    return result;
}

bool motor_system_in_contact_with_ground(long object_index)
{
    s_motor_object_datum const * object = static_cast<s_motor_object_datum const *>(object_get_and_verify_type_const(object_index, 0xFFFFFFFF));
    bool result = false;

    switch (object->object.m_object_identifier.get_type())
    {
    case _object_type_biped:
        {
            s_motor_object_datum const * biped = static_cast<s_motor_object_datum const *>(object_get_and_verify_type_const(object_index, _object_type_mask_biped));

            result = !TEST_BIT(biped->character_physics_flags, _character_physics_no_contact_with_ground_bit);
        }
        break;
    }

    return result;
}

bool c_motor_task::set(e_motor_task task, e_action action, e_motor_program program, short resource_mask)
{
    m_task = task;
    m_action = action;
    m_program = program;
    m_valid = true;
    m_resource_mask = resource_mask;
    m_interrupted = false;
    m_allow_playback_complete = true;

    if (!valid())
    {
        m_valid = false;
    }

    return m_valid;
}

void c_motor_task::clear(void)
{
    m_task = _motor_task_none;
    m_action = _action_none;
    m_program = _motor_program_none;
    m_resource_mask = 0;
    m_allow_playback_complete = true;
    m_interrupted = false;
}

bool c_motor_task::valid(void) const
{
    return m_task != _motor_task_none && m_program != _motor_program_none && m_valid;
}

bool c_motor_task::program_default(void)
{
    return valid() && m_task == _motor_task_default;
}

bool c_motor_task::conflicts(short resource_mask) const
{
    return (resource_mask & m_resource_mask) != 0;
}

bool c_motor_task::restricted_to(short resource_mask) const
{
    return (m_resource_mask & ~resource_mask) == 0;
}

void c_motor_task::interrupt(void)
{
    m_interrupted = true;
}

bool c_motor_task::interrupted(void) const
{
    return m_interrupted;
}

/* ---------- private code */
