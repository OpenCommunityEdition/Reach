/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\action_system.cpp"

#include "omaha\motor\action_system_internal.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\player_training.h"
#include "omaha\interface\first_person_weapons.h"
#include "omaha\math\real_math.h"
#include "omaha\motor\motor_system.h"
#include "omaha\motor\mover.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\structures\instanced_geometry_definitions.h"

#include <string.h>

/* ---------- constants */

#define assert_valid_real_vector3d_axes2_line(line, forward, up) \
    do { \
        if (!valid_real_vector3d_axes2((forward), (up)) && \
            !assert_handle( \
                c_string_builder( \
                    "%s, %s: assert_valid_real_vector3d_axes2(%f, %f, %f / %f, %f, %f)", \
                    #forward, #up, \
                    (forward)->i, (forward)->j, (forward)->k, \
                    (up)->i, (up)->j, (up)->k), \
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, \
                (line))) \
        { \
            do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); \
        } \
    } while (0)

static float const k_fire_timer_length = 0.3f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- private variables */

static s_action_definition * g_action_definitions[k_action_count] =
{
    &g_new_unit_action_ping,
    &g_new_unit_custom_animation,
    &g_unit_stop_custom_animation,
    &g_unit_action_sync,
    &g_new_unit_action_assassinate,
    &g_get_infected,
    &g_new_unit_action_resurrect,
    &g_new_unit_action_ping,
    &g_new_unit_action_ping,
    &g_creature_infect,
    &g_action_posture,
    &g_action_posture_exit,
    &g_new_unit_action_vehicle_exit,
    &g_new_unit_action_vehicle_exit_and_detach,
    &g_new_unit_action_vehicle_ejection,
    &g_new_unit_action_vehicle_board,
    &g_new_unit_action_vehicle_entry,
    &g_new_unit_action_vehicle_animated_trick,
    &g_action_equipment,
    &g_unit_action_equipment_animation,
    &g_new_unit_action_player_dodge,
    &g_new_unit_action_vehicle_exit_immediate,
    &g_new_unit_action_vehicle_flip,
    &g_new_unit_action_climb_attach,
    &g_new_unit_action_climb_detach,
    &g_new_unit_action_bunker_close,
    &g_new_unit_action_bunker_open,
    NULL,
    &g_new_unit_action_takeoff,
    &g_new_unit_action_perch,
    &g_unit_action_perch_jump,
    &g_new_unit_action_land,
    &g_new_unit_action_jump,
    &g_unit_action_animated_jump,
    &g_new_unit_action_leap_anticipation,
    &g_new_unit_action_leap,
    &g_new_unit_action_leap_recovery,
    &g_new_unit_action_emit_ai,
    &g_new_unit_action_berserk,
    &g_new_unit_action_flurry,
    &g_new_unit_action_deploy_turret,
    &g_new_unit_action_smash,
    &g_new_unit_action_vault,
    &g_new_unit_action_hoist,
    &g_new_unit_action_ai_impulse,
    &g_new_unit_action_melee_ai,
    &g_new_unit_action_weapon_pickup,
    &g_new_unit_action_weapon_trade,
    &g_new_unit_action_weapon_drop,
    &g_new_unit_action_weapon_drop,
    &g_action_surge,
    &g_action_phase,
    &g_action_stow,
    &g_action_draw,
    &g_new_unit_action_juke,
    &g_new_unit_action_kamikaze,
    &g_new_unit_action_weapon_switch,
    &g_new_unit_action_weapon_switch,
    &g_new_unit_action_grenade,
    &g_unit_action_grenade_pickup,
    &g_unit_action_equipment_pickup,
    &g_unit_action_equipment_drop,
    &g_new_unit_action_melee_player,
    &g_new_unit_action_weapon_reload,
    &g_new_unit_action_weapon_reload,
    &g_new_unit_action_weapon_reload,
    &g_new_unit_action_weapon_reload,
    &g_new_unit_action_weapon_vent,
    &g_new_unit_action_weapon_vent,
    &g_unit_action_use_health_station,
    &g_new_unit_action_ping,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction,
    &g_new_unit_action_weapon_reaction
};

/* ---------- globals */

/* ---------- globals */

s_action_usage g_action_usage_definitions[k_action_count] =
{
    { "_action_death_ping", 25, 0x09 },
    { "_action_custom_animation", 20, 0x09 },
    { "_action_stop_custom_animation", 20, 0x00 },
    { "_action_sync_container", 20, 0x28 },
    { "_action_assassinate", 20, 0x09 },
    { "_action_get_infected", 19, 0x08 },
    { "_action_resurrect", 19, 0x08 },
    { "_action_hard_ping", 18, 0x09 },
    { "_action_ping", 18, 0x01 },
    { "_action_infect", 15, 0x08 },
    { "_action_posture", 12, 0x08 },
    { "_action_posture_exit", 12, 0x08 },
    { "_action_vehicle_exit", 10, 0x08 },
    { "_action_vehicle_exit_and_detach", 10, 0x08 },
    { "_action_vehicle_ejection", 10, 0x08 },
    { "_action_vehicle_board", 10, 0x08 },
    { "_action_vehicle_enter", 9, 0x08 },
    { "_action_vehicle_animated_trick", 9, 0x08 },
    { "_action_equipment", 8, 0x0C },
    { "_action_equipment_animation", 7, 0x08 },
    { "_action_player_dodge", 7, 0x08 },
    { "_action_vehicle_exit_immediate", 6, 0x08 },
    { "_action_vehicle_flip", 6, 0x08 },
    { "_action_climb_attach", 6, 0x08 },
    { "_action_climb_detach", 6, 0x08 },
    { "_action_bunker_close", 6, 0x08 },
    { "_action_bunker_open", 6, 0x08 },
    { "action_token", 6, 0x08 },
    { "_action_takeoff", 6, 0x08 },
    { "_action_perch", 6, 0x08 },
    { "_action_perch_jump", 6, 0x08 },
    { "_action_land", 6, 0x08 },
    { "_action_jump", 6, 0x08 },
    { "_action_animated_jump", 6, 0x08 },
    { "_action_leap_anticipation", 6, 0x08 },
    { "_action_leap", 6, 0x08 },
    { "_action_leap_recovery", 6, 0x08 },
    { "_action_emit_ai", 6, 0x08 },
    { "_action_berserk", 6, 0x08 },
    { "_action_flurry", 6, 0x08 },
    { "_action_deploy_turret", 6, 0x08 },
    { "_action_smash", 6, 0x08 },
    { "_action_vault", 6, 0x08 },
    { "_action_hoist", 6, 0x08 },
    { "_action_ai_impulse", 6, 0x08 },
    { "_action_melee_ai", 6, 0x08 },
    { "_action_weapon_pickup", 6, 0x08 },
    { "_action_weapon_trade", 6, 0x08 },
    { "_action_primary_weapon_drop", 6, 0x00 },
    { "_action_secondary_weapon_drop", 6, 0x00 },
    { "_action_surge", 6, 0x08 },
    { "_action_phase", 6, 0x08 },
    { "_action_stow", 6, 0x08 },
    { "_action_draw", 6, 0x08 },
    { "_action_juke", 6, 0x08 },
    { "_action_kamikaze", 5, 0x0C },
    { "_action_primary_weapon_switch", 5, 0x08 },
    { "_action_secondary_weapon_switch", 5, 0x08 },
    { "_action_grenade", 4, 0x0C },
    { "_action_grenade_pickup", 4, 0x08 },
    { "_action_equipment_pickup", 4, 0x08 },
    { "_action_equipment_drop", 4, 0x08 },
    { "_action_melee_player", 3, 0x3F },
    { "_action_primary_weapon_primary_reload", 3, 0x1D },
    { "_action_primary_weapon_secondary_reload", 3, 0x1D },
    { "_action_secondary_weapon_primary_reload", 3, 0x1D },
    { "_action_secondary_weapon_secondary_reload", 3, 0x1D },
    { "_action_primary_weapon_vent", 3, 0x1D },
    { "_action_secondary_weapon_vent", 3, 0x1D },
    { "_action_use_health_station", 3, 0x08 },
    { "_action_soft_ping", 2, 0x01 },
    { "_action_primary_weapon_primary_recoil", 2, 0x00 },
    { "_action_primary_weapon_secondary_recoil", 2, 0x00 },
    { "_action_primary_weapon_primary_chamber", 2, 0x00 },
    { "_action_primary_weapon_secondary_chamber", 2, 0x00 },
    { "_action_primary_weapon_primary_charged", 2, 0x00 },
    { "_action_primary_weapon_secondary_charged", 2, 0x00 },
    { "_action_secondary_weapon_primary_recoil", 2, 0x00 },
    { "_action_secondary_weapon_secondary_recoil", 2, 0x00 },
    { "_action_secondary_weapon_primary_chamber", 2, 0x00 },
    { "_action_secondary_weapon_secondary_chamber", 2, 0x00 },
    { "_action_secondary_weapon_primary_charged", 2, 0x00 },
    { "_action_secondary_weapon_secondary_charged", 2, 0x00 },
    { "_action_primary_weapon_overheat_enter", 2, 0x00 },
    { "_action_primary_weapon_overheat_loop", 2, 0x00 },
    { "_action_primary_weapon_overheat_exit", 2, 0x00 },
    { "_action_secondary_weapon_overheat_enter", 2, 0x00 },
    { "_action_secondary_weapon_overheat_loop", 2, 0x00 },
    { "_action_secondary_weapon_overheat_exit", 2, 0x00 },
};

/* ---------- public code */

bool action_update(long mover_index)
{
    bool awake = false;
    for (short resource_index = 0; resource_index < k_motor_resource_count; resource_index++)
    {
        c_motor_task * task = motor_task_get(mover_index, static_cast<e_motor_resource>(resource_index));
        if (task != NULL && task->valid())
        {
            if (task->m_action != _action_none)
            {
                assert_tag_debug_untracked_jul_11_2011(106, VALID_INDEX(task->m_action, NUMBEROF(g_action_definitions)));
                s_action_definition const * action_definition = g_action_definitions[task->m_action];
                assert_tag_debug_untracked_jul_11_2011(109, action_definition);
                if (action_definition->update != NULL)
                {
                    if (action_definition->update(mover_index, task->m_action))
                    {
                        awake = true;
                    }
                    else
                    {
                        task->m_action = _action_none;
                    }
                }
            }
        }
    }
    return awake;
}

bool action_submit(long mover_index, e_action action_type)
{
    action_request request;
    memset(&request, 0, sizeof(request));
    request.type = action_type;
    return action_submit(mover_index, &request);
}

bool action_submit(long mover_index, action_request const * request)
{
    static long profile_index = profiler_add_new_definition("action_submit", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 147);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    bool result = true;
    assert_tag_debug_untracked_jul_11_2011(152, request);
    assert_tag_debug_untracked_jul_11_2011(153, request->type>=0 && request->type<k_action_count);

    s_action_definition const * action_definition = g_action_definitions[request->type];
    if (action_definition != NULL && action_definition->submit != NULL)
    {
        object_wake(mover_index);
        result = action_definition->submit(mover_index, request);
        if (FLAG(object_get_type(mover_index)) & _object_type_mask_unit)
        {
            action_unit_datum const * unit = static_cast<action_unit_datum const *>(object_get_and_verify_type(mover_index, _object_type_mask_unit));
            if (unit->unit.player_index != NONE)
            {
                player_training_unit_submitted_action(unit->unit.player_index, mover_index, request->type, result);
            }
        }
    }
    return result;
}

void action_finished(long mover_index, e_action action_type)
{
    assert_tag_debug_untracked_jul_11_2011(180, VALID_INDEX(action_type, NUMBEROF(g_action_definitions)));
    s_action_definition const * action_definition = g_action_definitions[action_type];
    if (action_definition->finished != NULL)
    {
        action_definition->finished(mover_index, action_type);
    }
}

void action_interrupt(long mover_index, e_action action_type)
{
    c_motor_task * task = motor_task_find_by_action(mover_index, action_type);
    if (task != NULL)
    {
        motor_system_interrupted(mover_index, task, true);
    }
}

s_action_definition const * action_get_definition(e_action action_type)
{
    assert_tag_debug_untracked_jul_11_2011(205, (action_type >= 0) && (action_type < k_action_count));
    return g_action_definitions[action_type];
}

void unit_action_handle_deleted_object(long unit_index, long deleted_object_index)
{
    action_unit_datum * unit = static_cast<action_unit_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
    s_action_state * action_state = static_cast<s_action_state *>(object_header_block_get(unit_index, &unit->mover.action_state_storage));
    if (action_state->throw_object_index == deleted_object_index)
    {
        action_state->throw_object_index = NONE;
        action_state->throw_type_index = NONE;
    }
    if (action_state->smash_object_index == deleted_object_index)
    {
        action_state->smash_object_index = NONE;
    }
}

bool action_executing(long mover_index, e_action action_type)
{
    bool found = false;
    for (short resource_index = 0; resource_index < k_motor_resource_count; resource_index++)
    {
        c_motor_task const * task = motor_task_get_const(mover_index, static_cast<e_motor_resource>(resource_index));
        if (task != NULL && task->valid() && task->m_action == action_type)
        {
            found = true;
            break;
        }
    }
    return found;
}

long unit_action_get_grenade_throw_state(long unit_index)
{
    action_unit_datum * unit = static_cast<action_unit_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
    s_action_state * action_state = static_cast<s_action_state *>(object_header_block_get(unit_index, &unit->mover.action_state_storage));
    return action_state->throw_state;
}

bool action_allow_interruption(e_action new_action, e_action old_action, c_action_interruption_context_flags const * context)
{
    bool result = true;
    if (old_action == _action_none)
    {
        result = true;
    }
    else if (new_action == _action_none)
    {
        result = false;
    }
    else if (new_action < k_action_count && old_action < k_action_count)
    {
        assert_tag_debug_untracked_jul_11_2011(279, VALID_INDEX(old_action, NUMBEROF(g_action_usage_definitions)));
        assert_tag_debug_untracked_jul_11_2011(280, VALID_INDEX(new_action, NUMBEROF(g_action_usage_definitions)));
        s_action_usage const * old_usage = &g_action_usage_definitions[old_action];
        s_action_usage const * new_usage = &g_action_usage_definitions[new_action];
        if (TEST_BIT(old_usage->flags, _action_usage_any_priority_interrupts_after_keyframe_bit)
            && context->test(_action_interruption_context_animation_allow_interruption_keyframe_past_bit))
        {
            result = true;
        }
        else if (old_usage->priority > new_usage->priority)
        {
            result = false;
        }
        else if (old_usage->priority < new_usage->priority)
        {
            result = true;
        }
        else if (new_action == old_action
            && TEST_BIT(new_usage->flags, _action_usage_interrupts_self_bit))
        {
            result = true;
        }
        else if (TEST_BIT(new_usage->flags, _action_usage_interrupts_same_priority_bit))
        {
            if (TEST_BIT(old_usage->flags, _action_usage_same_priority_only_interrupts_before_damage_keyframe_bit)
                && context->test(_action_interruption_context_animation_damage_keyframe_past_bit))
            {
                result = false;
            }
            else
            {
                result = true;
            }
        }
        else
        {
            result = false;
        }
    }
    return result;
}

void unit_align_facing(long unit_index, vector3d const * alignment_vector)
{
    if (!mover_has_variable_camera_up(unit_index))
    {
        unit_align_facing2d(unit_index, reinterpret_cast<vector2d const *>(alignment_vector));
    }
    else
    {
        action_unit_datum * unit = static_cast<action_unit_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        vector3d left;
        vector3d forward;
        cross_product3d(&unit->object.up, alignment_vector, &left);
        cross_product3d(&left, &unit->object.up, &forward);
        if (normalize3d(&forward) > 0.0f)
        {
            unit->object.forward = forward;
        }
        assert_valid_real_vector3d_axes2_line(350, &unit->object.forward, &unit->object.up);
    }
}

void unit_align_facing2d(long unit_index, vector2d const * alignment_vector)
{
    action_unit_datum * unit = static_cast<action_unit_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
    if (unit->object.parent_object_index == NONE)
    {
        vector2d normalized_alignment = *alignment_vector;
        if (normalize2d(&normalized_alignment) > 0.0f)
        {
            set_real_vector3d(&unit->object.forward, normalized_alignment.i, normalized_alignment.j, 0.0f);
            unit->object.up = *global_up3d;
            assert_valid_real_vector3d_axes2_line(367, &unit->object.forward, &unit->object.up);
        }
    }
}

void unit_align_facing_to_aiming(long unit_index)
{
    action_unit_datum const * unit = static_cast<action_unit_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
    unit_align_facing(unit_index, &unit->unit.aiming_vector);
}

void unit_handle_message_from_weapon(long unit_index, long weapon_index, e_unit_messages unit_message, long weapon_slot)
{
    assert_tag_debug_untracked_jul_11_2011(389, unit_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(390, weapon_index != NONE);

    switch (unit_message)
    {
    case _unit_message_weapon_primary_fire:
    case _unit_message_weapon_secondary_fire:
    case _unit_message_weapon_primary_misfire:
    case _unit_message_weapon_secondary_misfire:
        {
            action_unit_datum * unit = static_cast<action_unit_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
            if (weapon_slot == 0)
            {
                unit->unit.primary_fire_timer = static_cast<unsigned char>(game_seconds_to_ticks_round(k_fire_timer_length));
            }
            else
            {
                unit->unit.secondary_fire_timer = static_cast<unsigned char>(game_seconds_to_ticks_round(k_fire_timer_length));
            }
        }
        break;
    case _unit_message_weapon_overheating:
        action_submit(unit_index, weapon_slot == 0 ? _action_primary_weapon_overheat_enter : _action_secondary_weapon_overheat_enter);
        break;
    case _unit_message_weapon_overheated_exit:
        action_submit(unit_index, weapon_slot == 0 ? _action_primary_weapon_overheat_exit : _action_secondary_weapon_overheat_exit);
        break;
    default:
        break;
    }

    first_person_weapon_handle_message(unit_index, weapon_index, unit_message, weapon_slot);
}

/* ---------- private code */
