#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\target_tracking.cpp"

/* ---------- headers */

#include "omaha\objects\target_tracking.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game_time.h"
#include "omaha\models\model_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render_debug.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

extern s_tag_reference_definition global_sound_and_looping_sound_reference;

static s_tag_struct_legacy_vtable tracking_type_block_struct_definition_vtable;
static s_tag_struct_manual_fixup_definition tracking_type_block_struct_definition_manual_fixup;
static s_tag_struct_legacy_vtable global_target_tracking_parameters_block_struct_definition_vtable;
static s_tag_struct_manual_fixup_definition global_target_tracking_parameters_block_struct_definition_manual_fixup;

static c_legacy_tag_struct_vtable_shim tracking_type_block_struct_definition_vtable_shim(
    &tracking_type_block_struct_definition_vtable,
    &tracking_type_block_struct_definition_manual_fixup);

static c_legacy_tag_struct_vtable_shim global_target_tracking_parameters_block_struct_definition_vtable_shim(
    &global_target_tracking_parameters_block_struct_definition_vtable,
    &global_target_tracking_parameters_block_struct_definition_manual_fixup);

static s_tag_field tracking_type_fields[] =
{
    { _field_string_id, "tracking type^" },
    { _field_terminator }
};

static s_tag_struct_definition tracking_type_block_struct_definition =
{
    "tracking_type_block", "tracking_type_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 540,
    { { 0x1E369AD6, 0x88C043A0, 0xAA0A675A, 0xE3762650 } },
    tracking_type_fields, sizeof(long), "sizeof(string_id)", 0, NONE, NONE,
    NULL, 0, NULL, 0, NULL, false, &tracking_type_block_struct_definition_vtable_shim
};

static s_tag_block_definition tracking_type_block =
{
    "tracking_type_block", "tracking_type_block", 16, "16", &tracking_type_block_struct_definition
};

static s_tag_field global_target_tracking_parameters_fields[] =
{
    { _field_block, "tracking types#specify the kinds of targets this tracking system can lock on", &tracking_type_block },
    { _field_real, "acquire time:s" },
    { _field_real, "grace time:s" },
    { _field_real, "decay time:s" },
    { _field_tag_reference, "tracking sound", &global_sound_and_looping_sound_reference },
    { _field_tag_reference, "locked sound", &global_sound_and_looping_sound_reference },
    { _field_terminator }
};

s_tag_struct_definition global_target_tracking_parameters_block_struct_definition =
{
    "global_target_tracking_parameters_block", "global_target_tracking_parameters_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 552,
    { { 0x5C0DCDA7, 0x2D9244BA, 0x940BE4EB, 0x94D50B22 } },
    global_target_tracking_parameters_fields, sizeof(s_target_tracking_parameters), "sizeof(s_target_tracking_parameters)", 0, NONE, NONE,
    NULL, 0, NULL, 0, NULL, false, &global_target_tracking_parameters_block_struct_definition_vtable_shim
};

s_tag_block_definition global_target_tracking_parameters_block =
{
    "global_target_tracking_parameters_block", "global_target_tracking_parameters_block", 1, "1", &global_target_tracking_parameters_block_struct_definition
};

/* ---------- public code */

void c_tracked_target::initialize(void)
{
    m_target.reset();
    m_state = _state_none;
    m_total_ticks = 0.0f;
    m_ticks_remaining = 0;
    m_grace_ticks = 0;
    m_locked = false;
}

bool c_tracked_target::update(c_aim_target_object const * target, s_target_tracking_parameters const * parameters, e_new_target_behavior behavior)
{
    if (!m_target.is_valid() || !m_target.is_trackable() ||
        static_cast<object_datum const *>(object_get(m_target.get_object_index()))->object.damage_flags.test(_object_dead_bit))
    {
        initialize();
    }

    e_state previous_state;
    do
    {
        previous_state = m_state;
        update_internal(target, parameters, behavior);
    }
    while (previous_state != m_state);

    return target_matches(target);
}

bool c_tracked_target::set_from_weapon_fire_event(c_aim_target_simulation_entity const * target, s_target_tracking_parameters const * parameters)
{
    bool success = target->setup(&m_target);
    if (success)
    {
        m_state = _state_locked;
        m_locked = true;
        m_total_ticks = 0.0f;
        m_ticks_remaining = 0;
        m_grace_ticks = static_cast<short>(game_seconds_to_ticks_round(parameters->grace_time));
    }
    else
    {
        initialize();
    }
    return success;
}

bool c_tracked_target::is_locked(void) const
{
    return m_locked;
}

float c_tracked_target::get_locking_theta(void) const
{
    float theta = 0.0f;
    if (m_target.is_valid())
    {
        switch (m_state)
        {
        case _state_none:
            break;
        case _state_acquiring:
            theta = m_ticks_remaining / m_total_ticks;
            break;
        case _state_locked:
            theta = 1.0f;
            break;
        case _state_decaying:
            theta = m_ticks_remaining / m_total_ticks;
            break;
        }
    }
    return theta;
}

c_aim_target_object const * c_tracked_target::get_target(void) const
{
    return &m_target;
}

void c_tracked_target::render_debug(void) const
{
    if (m_state != _state_none)
    {
        c_static_string<128> description;
        real_point3d debug_point;
        c_aim_target_object const * aim_target = get_target();
        bool aim_target_valid = aim_target && aim_target->is_valid();
        bool has_model = aim_target_valid && aim_target->has_model();
        s_model_target const * model_target = has_model ? aim_target->get_model_target() : NULL;

        if (m_state == _state_acquiring)
        {
            description.print("acquiring|ntime:  %0.2f|ngrace: %0.2f|nobj: %s|ntarget: %s",
                game_ticks_to_seconds(m_ticks_remaining), game_ticks_to_seconds(m_grace_ticks),
                aim_target_valid ? object_describe(aim_target->get_object_index()) : "none",
                model_target ? string_id_get_string_const(model_target->marker_name) : "none");
        }
        else if (m_state == _state_locked)
        {
            description.print("locked|ngrace: %0.2f|nobj: %s|ntarget: %s",
                game_ticks_to_seconds(m_grace_ticks),
                aim_target_valid ? object_describe(aim_target->get_object_index()) : "none",
                model_target ? string_id_get_string_const(model_target->marker_name) : "none");
        }
        else if (m_state == _state_decaying)
        {
            description.print("decaying|ntime:  %0.2f|ngrace: %0.2f|nobj: %s|ntarget: %s",
                game_ticks_to_seconds(m_ticks_remaining), game_ticks_to_seconds(m_grace_ticks),
                aim_target_valid ? object_describe(aim_target->get_object_index()) : "none",
                model_target ? string_id_get_string_const(model_target->marker_name) : "none");
        }

        description.append_print("|ntheta: %0.2f", get_locking_theta());
        if (m_target.is_valid())
        {
            m_target.get_target_point(&debug_point);
            render_debug_string_at_point(&debug_point, description, is_locked() ? global_real_argb_red : global_real_argb_cyan);
        }
    }
}

void c_tracked_target::update_internal(c_aim_target_object const * target, s_target_tracking_parameters const * parameters, e_new_target_behavior behavior)
{
    if (behavior == _new_target_replace && target->is_valid() && !target_matches(target))
    {
        m_state = _state_acquiring;
        m_target = *target;
        m_ticks_remaining = static_cast<short>(game_seconds_to_ticks_round(parameters->acquire_time));
        m_grace_ticks = static_cast<short>(game_seconds_to_ticks_round(parameters->grace_time));
        m_total_ticks = static_cast<float>(m_ticks_remaining);
    }
    else if (m_state == _state_none)
    {
        if (behavior != _new_target_ignore && target->is_valid())
        {
            m_state = _state_acquiring;
            m_target = *target;
            m_ticks_remaining = static_cast<short>(game_seconds_to_ticks_round(parameters->acquire_time));
            m_grace_ticks = static_cast<short>(game_seconds_to_ticks_round(parameters->grace_time));
            m_total_ticks = static_cast<float>(m_ticks_remaining);
        }
    }
    else if (m_state == _state_acquiring)
    {
        if (target_matches(target))
        {
            m_grace_ticks = static_cast<short>(game_seconds_to_ticks_round(parameters->grace_time));
            m_target = *target;
            if (m_ticks_remaining <= 0)
            {
                m_state = _state_locked;
                m_locked = true;
            }
            else
            {
                --m_ticks_remaining;
            }
        }
        else if (m_grace_ticks <= 0)
        {
            initialize();
        }
        else
        {
            --m_grace_ticks;
        }
    }
    else if (m_state == _state_locked)
    {
        if (target_matches(target))
        {
            m_grace_ticks = static_cast<short>(game_seconds_to_ticks_round(parameters->grace_time));
            m_target = *target;
        }
        else if (m_grace_ticks <= 0)
        {
            m_state = _state_decaying;
            m_ticks_remaining = static_cast<short>(game_seconds_to_ticks_round(parameters->decay_time));
            m_total_ticks = static_cast<float>(m_ticks_remaining);
        }
        else
        {
            --m_grace_ticks;
        }
    }
    else if (m_state == _state_decaying)
    {
        if (target_matches(target))
        {
            m_grace_ticks = static_cast<short>(game_seconds_to_ticks_round(parameters->grace_time));
            if (m_ticks_remaining >= game_seconds_to_ticks_round(parameters->decay_time))
                m_state = _state_locked;
            ++m_ticks_remaining;
        }
        else if (m_grace_ticks <= 0)
        {
            if (m_ticks_remaining <= 0)
                initialize();
            else
                --m_ticks_remaining;
        }
        else
        {
            --m_grace_ticks;
        }
    }
}

bool c_tracked_target::target_matches(c_aim_target_object const * target) const
{
    return target->is_valid() && target->get_object_index() == m_target.get_object_index();
}

void c_target_tracking_system::initialize(void)
{
    for (long target_index = 0; target_index < k_tracked_targets; ++target_index)
        tracked_targets[target_index].initialize();
    locked_target_index = NONE;
}

void c_target_tracking_system::update(c_aim_target_object const * target, s_target_tracking_parameters const * parameters)
{
    bool target_found = false;
    // The retail update records both match and lock status on each pass.
    bool target_locked = false;
    locked_target_index = NONE;
    for (long target_index = 0; target_index < k_tracked_targets; ++target_index)
    {
        if (tracked_targets[target_index].is_locked())
            locked_target_index = target_index;
        if (tracked_targets[target_index].target_matches(target))
        {
            target_found = true;
            target_locked = target_index == locked_target_index;
        }
    }

    for (long target_index = 0; target_index < k_tracked_targets; ++target_index)
    {
        e_new_target_behavior behavior = target_found ? _new_target_ignore :
            ((locked_target_index != NONE && locked_target_index != target_index) ? _new_target_replace : _new_target_acquire);
        tracked_targets[target_index].update(target, parameters, behavior);

        if (tracked_targets[target_index].is_locked())
        {
            if (locked_target_index != NONE && locked_target_index != target_index)
                tracked_targets[locked_target_index].initialize();
            locked_target_index = target_index;
        }

        if (tracked_targets[target_index].target_matches(target))
        {
            target_found = true;
            target_locked = target_index == locked_target_index;
        }
    }

    if (locked_target_index != NONE && !tracked_targets[locked_target_index].is_locked())
        locked_target_index = NONE;
    verify_targets();
}

bool c_target_tracking_system::set_from_weapon_fire_event(c_aim_target_simulation_entity const * target, s_target_tracking_parameters const * parameters)
{
    bool success = false;
    tracked_targets[1].initialize();
    success = tracked_targets[0].set_from_weapon_fire_event(target, parameters);
    if (success)
        locked_target_index = 0;
    return success;
}

bool c_target_tracking_system::is_tracking(void) const
{
    long target_index = get_best_target_index(NULL);
    return target_index != NONE && tracked_targets[target_index].get_locking_theta() > 0.0f;
}

bool c_target_tracking_system::is_locked(void) const
{
    bool locked = false;
    if (locked_target_index != NONE && tracked_targets[locked_target_index].get_target()->is_valid())
        locked = true;
    return locked;
}

float c_target_tracking_system::get_locking_theta(void) const
{
    float theta;
    get_best_target_index(&theta);
    return theta;
}

c_aim_target_object const * c_target_tracking_system::get_target(void) const
{
    long target_index = get_best_target_index(NULL);
    assert_tag_debug_untracked_jul_11_2011(441, VALID_INDEX(target_index, k_tracked_targets));
    return tracked_targets[target_index].get_target();
}

void c_target_tracking_system::render_debug(void) const
{
    tracked_targets[0].render_debug();
    tracked_targets[1].render_debug();
}

void c_target_tracking_system::verify_targets(void) const
{
    for (long a = 0; a < k_tracked_targets; ++a)
    {
        for (long b = a + 1; b < k_tracked_targets; ++b)
        {
            assert_tag_debug_untracked_jul_11_2011(461, !tracked_targets[a].target_matches(tracked_targets[b].get_target()));
        }
        if (tracked_targets[a].is_locked())
            assert_tag_debug_untracked_jul_11_2011(467, locked_target_index==a);
    }

    assert_tag_debug_untracked_jul_11_2011(472, locked_target_index==NONE || tracked_targets[locked_target_index].is_locked());
}

long c_target_tracking_system::get_best_target_index(float * theta) const
{
    long best_index = NONE;
    float best_locking_theta = 0.0f;
    for (long target_index = 0; target_index < k_tracked_targets; ++target_index)
    {
        if (tracked_targets[target_index].get_target()->is_valid())
        {
            float locking_theta = tracked_targets[target_index].get_locking_theta();
            if (locking_theta >= best_locking_theta)
            {
                best_index = target_index;
                best_locking_theta = locking_theta;
            }
        }
    }
    if (theta)
        *theta = best_locking_theta;
    return best_index;
}

bool target_tracking_system_has_tracking_type(s_target_tracking_parameters const * parameters, long tracking_type)
{
    bool found = false;
    for (long index = 0; index < parameters->tracking_types.count; ++index)
    {
        long type = *static_cast<long const *>(tag_block_get_element_with_size(&parameters->tracking_types, index, sizeof(long)));
        if (tracking_type == type)
        {
            found = true;
            break;
        }
    }
    return found;
}
