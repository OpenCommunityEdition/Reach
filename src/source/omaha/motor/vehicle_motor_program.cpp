/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\vehicle_motor_program.cpp"

#include "omaha\motor\vehicle_motor_program.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\animations\animation_definitions.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_performance_throttle_definitions.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"
#include "omaha\models\render_models.h"
#include "omaha\motor\motor_animation.h"
#include "omaha\motor\motor_system.h"
#include "omaha\motor\mover.h"
#include "omaha\objects\damage.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\object_scheduler.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float k_driver_max_downward_force = 1.0f;
float k_driver_max_upward_force = 3.0f;
float k_driver_downward_velocity_scale = 20.0f;
float k_driver_upward_velocity_scale = 35.0f;
float k_driver_ground_velocity_falloff = 0.9f;
float k_driver_airborne_velocity_falloff = 0.25f;

static s_motor_task_definition g_vehicle_default_task =
{
    _motor_task_default,
    "vehicle_default",
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    vehicle_program_default_finished
};

static s_motor_task_definition g_vehicle_surge_task =
{
    static_cast<e_motor_task>(_motor_task_vehicle_surge),
    "vehicle_surge",
    vehicle_surge_submit,
    NULL,
    vehicle_surge_update,
    NULL,
    NULL,
    vehicle_surge_finished
};

static s_motor_task_definition g_unit_phase_task =
{
    static_cast<e_motor_task>(_motor_task_unit_phase),
    "unit_phase",
    unit_phase_submit,
    NULL,
    unit_phase_update,
    NULL,
    NULL,
    NULL
};

static s_motor_task_definition g_vehicle_flip_task =
{
    static_cast<e_motor_task>(_motor_task_vehicle_flip),
    "vehicle_flip",
    vehicle_flip_submit,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL
};

static s_motor_task_definition g_vehicle_animated_trick_task =
{
    static_cast<e_motor_task>(_motor_task_vehicle_animated_trick),
    "vehicle animated trick",
    vehicle_animated_trick_submit,
    NULL,
    NULL,
    NULL,
    NULL,
    vehicle_animated_trick_finished
};

static s_motor_task_definition g_vehicle_animation_task =
{
    static_cast<e_motor_task>(_motor_task_vehicle_animation),
    "vehicle_animation",
    vehicle_animation_task_submit,
    NULL,
    NULL,
    NULL,
    NULL,
    vehicle_animation_finished
};

static s_motor_task_definition * g_vehicle_task_list[] =
{
    &g_vehicle_default_task,
    &g_weapon_animation_task,
    &g_vehicle_flip_task,
    &g_ping_task,
    &g_unit_enter_task,
    &g_unit_exit_task,
    &g_melee_task,
    &g_vehicle_surge_task,
    &g_unit_phase_task,
    &g_vehicle_animation_task,
    &g_vehicle_animated_trick_task,
};

c_motor_program_definition vehicle_program_definition(
    vehicle_program_activate,
    NULL,
    NULL,
    generic_motor_program_submit,
    vehicle_program_update,
    vehicle_program_move,
    vehicle_program_handle_deleted_object,
    g_vehicle_task_list,
    NUMBEROF(g_vehicle_task_list),
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL);

/* ---------- public code */

bool vehicle_program_default_finished(long mover_index, c_motor_task * task)
{
    return false;
}

e_motor_result vehicle_surge_submit(long mover_index, c_motor_request_base const * request)
{
    e_motor_result result = _motor_failed;
    c_motor_request_vehicle_surge const * surge;
    float surge_duration = 0.0f;
    surge = static_cast<c_motor_request_vehicle_surge const *>(
        request->cast_to(static_cast<e_motor_task>(_motor_task_vehicle_surge)));
    vassert_tag_debug_untracked_jul_11_2011(91, surge!=NULL, "surge!=NULL");

    surge_duration = surge->duration;
    if (motor_task_allow(mover_index, request->m_action, 0x0F))
    {
        c_motor_task * task = motor_task_new(
            mover_index,
            _motor_resource_state,
            0,
            0x0F,
            request->m_task,
            request->m_action);
        if (task != NULL)
        {
            s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
                object_get_and_verify_type(mover_index, _object_type_mask_vehicle));
            s_vehicle_motor_state * state = static_cast<s_vehicle_motor_state *>(
                object_header_block_get(mover_index, &vehicle->motor_state));
            state->surging = true;
            reinterpret_cast<s_vehicle_motor_task_layout *>(task)->remaining_ticks =
                static_cast<short>(game_seconds_to_ticks_round(surge_duration));
            result = _motor_persistent;
        }
    }
    return result;
}

bool vehicle_surge_update(long mover_index, c_motor_task * task)
{
    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(mover_index, _object_type_mask_vehicle));
    bool result = true;
    vehicle->control_flags.set(static_cast<e_unit_control_flags>(_unit_control_vehicle_surge_bit), true);
    if (static_cast<unsigned short>(--reinterpret_cast<s_vehicle_motor_task_layout *>(task)->remaining_ticks) >= 0x8000u)
    {
        result = false;
    }
    return result;
}

bool vehicle_surge_finished(long mover_index, c_motor_task * task)
{
    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(mover_index, _object_type_mask_vehicle));
    s_vehicle_motor_state * state = static_cast<s_vehicle_motor_state *>(
        object_header_block_get(mover_index, &vehicle->motor_state));
    state->surging = false;
    return true;
}

e_motor_result unit_phase_submit(long mover_index, c_motor_request_base const * request)
{
    e_motor_result result = _motor_failed;
    c_motor_request_unit_phase const * phase_request = static_cast<c_motor_request_unit_phase const *>(
        request->cast_to(static_cast<e_motor_task>(_motor_task_unit_phase)));
    vassert_tag_debug_untracked_jul_11_2011(169, phase_request != NULL, "request");

    if (motor_task_allow(mover_index, phase_request->m_action, 0x0F))
    {
        c_motor_task * task = motor_task_new(
            mover_index,
            _motor_resource_state,
            0,
            0x0F,
            phase_request->m_task,
            phase_request->m_action);
        if (task != NULL)
        {
            s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
                object_get_and_verify_type(mover_index, _object_type_mask_unit));
            c_motor_program_state * program_state = static_cast<c_motor_program_state *>(
                object_header_block_get(mover_index, &vehicle->motor_state));
            if (program_state->set_program(mover_index, _motor_program_unit_phase))
            {
                s_vehicle_motor_state * state = static_cast<s_vehicle_motor_state *>(
                    object_header_block_get(mover_index, &vehicle->motor_state));
                state->phase_ticks = static_cast<short>(game_seconds_to_ticks_round(phase_request->duration));
                state->phase_vector = phase_request->vector;
                state->phase_active = true;
            }
            result = _motor_persistent;
        }
    }
    return result;
}

bool unit_phase_update(long mover_index, c_motor_task * task)
{
    return mover_get_motor_program(mover_index) == _motor_program_unit_phase;
}

e_motor_result vehicle_flip_submit(long mover_index, c_motor_request_base const * request)
{
    c_motor_request_vehicle_flip const * flip_request;
    e_motor_result result = _motor_failed;
    s_vehicle_motor_unit_layout * unit = static_cast<s_vehicle_motor_unit_layout *>(
        object_get_and_verify_type(mover_index, _object_type_mask_unit));
    flip_request = static_cast<c_motor_request_vehicle_flip const *>(
        request->cast_to(static_cast<e_motor_task>(_motor_task_vehicle_flip)));
    vassert_tag_debug_untracked_jul_11_2011(251, flip_request != NULL, "request");

    if (unit->object_identifier.get_type() == _object_type_vehicle)
    {
        s_vehicle_motor_unit_layout * vehicle = unit;
        if (vehicle_is_flipped(mover_index))
        {
            s_vehicle_motor_unit_layout * flipping_unit = NULL;
            long flipping_unit_index = flip_request->flipping_unit_index;
            if (flipping_unit_index != NONE)
            {
                flipping_unit = static_cast<s_vehicle_motor_unit_layout *>(
                    object_get_and_verify_type(flipping_unit_index, _object_type_mask_unit));
                flipping_unit->flipping_vehicle_index = mover_index;
                flipping_unit->flipping_time = game_time_get();
            }

            object_wake(mover_index);
            if (fabs(reinterpret_cast<vehicle_datum *>(vehicle)->forward.k) > k_one_over_root2)
            {
                vehicle->flip_direction = static_cast<unsigned char>(
                    (reinterpret_cast<vehicle_datum *>(vehicle)->forward.k < 0.0f ? 1 : 0) + _vehicle_flip_direction_forward);
            }
            else if (flipping_unit_index != NONE)
            {
                real_matrix4x3 vehicle_matrix;
                real_matrix4x3 flipper_matrix;
                vector3d offset;
                vector_from_points3d(
                    &object_get_world_matrix(flipping_unit_index, &flipper_matrix)->position,
                    &object_get_world_matrix(mover_index, &vehicle_matrix)->position,
                    &offset);
                cross_product3d(global_up3d, &offset, &offset);
                vehicle->flip_direction = static_cast<unsigned char>(
                    (dot_product3d(&offset, &reinterpret_cast<vehicle_datum *>(vehicle)->forward) > 0.0f ? 1 : 0) + _vehicle_flip_direction_right);
            }
            else
            {
                vehicle->flip_direction = _vehicle_flip_direction_right;
            }

            vehicle->vehicle_flags.set(static_cast<e_vehicle_flags>(_vehicle_flipping_bit), true);
            vehicle->flip_started = false;

            {
                s_damage_owner damage_owner;
                damage_compute_damage_owner_from_object_index(flipping_unit_index, &damage_owner);
                object_set_damage_owner(mover_index, &damage_owner, false);
            }
            result = _motor_immediate;
        }
    }
    return result;
}

e_motor_result vehicle_animated_trick_submit(long mover_index, c_motor_request_base const * request)
{
    c_motor_request_vehicle_animated_trick const * vehicle_animated_trick_request;
    s_vehicle_motor_datum_layout * vehicle;
    s_vehicle_motor_state * motor_state;
    e_motor_result result = _motor_failed;
    vehicle_animated_trick_request =
        static_cast<c_motor_request_vehicle_animated_trick const *>(
            request->cast_to(static_cast<e_motor_task>(_motor_task_vehicle_animated_trick)));
    vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(mover_index, _object_type_mask_vehicle));
    motor_state = static_cast<s_vehicle_motor_state *>(
        object_header_block_get(mover_index, &vehicle->motor_state));
    if (motor_task_start_animation(
            mover_index,
            vehicle_animated_trick_request->m_task,
            vehicle_animated_trick_request->m_action,
            vehicle_animated_trick_request->animation_name,
            0.0f,
            true) != NULL)
    {
        motor_state->animating_state = 1;
        result = _motor_persistent;
    }
    return result;
}

bool vehicle_animated_trick_finished(long mover_index, c_motor_task * task)
{
    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(mover_index, _object_type_mask_vehicle));
    s_vehicle_motor_state * state = static_cast<s_vehicle_motor_state *>(
        object_header_block_get(mover_index, &vehicle->motor_state));
    state->animating_state = 0;
    return true;
}

e_motor_result vehicle_animation_task_submit(long mover_index, c_motor_request_base const * request)
{
    s_vehicle_motor_datum_layout * vehicle;
    s_vehicle_motor_state * motor_state;
    c_motor_request_vehicle_animation const * animation_request;
    e_motor_result result = _motor_failed;
    vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(mover_index, _object_type_mask_vehicle));
    motor_state = static_cast<s_vehicle_motor_state *>(
        object_header_block_get(mover_index, &vehicle->motor_state));
    animation_request =
        static_cast<c_motor_request_vehicle_animation const *>(
            request->cast_to(static_cast<e_motor_task>(_motor_task_vehicle_animation)));
    vassert_tag_debug_untracked_jul_11_2011(388, animation_request != NULL, "request");

    if (motor_task_start_animation(
            mover_index,
            static_cast<e_motor_task>(_motor_task_vehicle_animation),
            animation_request->m_action,
            animation_request->state_name,
            animation_request->animation_name,
            k_unit_animation_current_weapon_config,
            animation_request->playback_time,
            animation_request->force()) != NULL)
    {
        motor_state->animating_state = 1;
        result = _motor_persistent;
    }
    return result;
}

bool vehicle_animation_finished(long mover_index, c_motor_task * task)
{
    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(mover_index, _object_type_mask_vehicle));
    s_vehicle_motor_state * state = static_cast<s_vehicle_motor_state *>(
        object_header_block_get(mover_index, &vehicle->motor_state));
    state->animating_state = 0;
    return true;
}

bool vehicle_program_activate(long vehicle_index)
{
    vassert_tag_debug_untracked_jul_11_2011(440, object_get_type(vehicle_index) == _object_type_vehicle, "object_get_type(vehicle_index) == _object_type_vehicle");
    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    // The activation path fetches and stores the vehicle definition without reading the result.
    void const * vehicle_definition = tag_get('vehi', vehicle->definition_index);
    motor_task_set_mode_and_state(
        vehicle_index,
        _motor_task_default,
        _action_none,
        1,
        12,
        0.0f,
        1,
        k_animation_state_change_zero_flags,
        k_animation_playback_default_looping_flags,
        false);
    return true;
}

bool vehicle_program_update(long vehicle_index)
{
    static long profile_index = profiler_add_new_definition("vehicle_program_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1036);
    c_profile_instance profile_instance(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    s_animation_control_data animation_controls;
    animation_controls.set_defaults();

    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    s_vehicle_motor_definition_layout const * vehicle_definition =
        static_cast<s_vehicle_motor_definition_layout const *>(tag_get('vehi', vehicle->definition_index));
    bool physics_disabled = vehicle_physics_disabled(vehicle_index);
    bool updated = false;

    if (vehicle->physics_flags.test(static_cast<e_object_physics_flags>(14)) &&
        vehicle->havok_component_index != NONE)
    {
        c_havok_component * havok_component = get_havok_component(vehicle->havok_component_index);
        bool update_active = (vehicle->control_flags.test(static_cast<e_unit_control_flags>(19)) ||
            vehicle->physics_flags.test(static_cast<e_object_physics_flags>(13))) ? true : false;
        havok_component->update_phantoms(update_active);
        havok_component->update_phantom_physics_version();
        if (update_active)
        {
            updated = true;
        }
    }

    if (!vehicle->physics_flags.test(static_cast<e_object_physics_flags>(10)))
    {
        vehicle->last_active_time = game_time_get();
        updated = true;
    }

    if (!physics_disabled && vehicle->physics_flags.test(static_cast<e_object_physics_flags>(8)))
    {
        vehicle->type_component.update_control(vehicle_index);
        updated |= vehicle_update_flipping(vehicle_index);
        updated |= vehicle_update_wheelie_popping_force(vehicle_index);

        if (!vehicle_is_actively_controlled_turret(vehicle_index) &&
            vehicle->physics_flags.test(static_cast<e_object_physics_flags>(10)) &&
            !vehicle_should_override_deactivation(vehicle_index))
        {
            if (vehicle->vehicle_flags.test(static_cast<e_vehicle_flags>(7)) &&
                vehicle->havok_component_index != NONE)
            {
                c_havok_component * havok_component = get_havok_component(vehicle->havok_component_index);
                real_rectangle3d phantom_bounds;
                if (havok_vehicle_physics_calculate_phantom_aabb(vehicle_index, NULL, &phantom_bounds))
                {
                    havok_component->move_aabb_phantom(&phantom_bounds);
                    update_suspension(vehicle_index, false);
                    object_update_function_interpolation_immediate(vehicle_index);
                    object_reset_interpolation(vehicle_index);
                }
            }
            if (vehicle_definition_get_default_type(vehicle->definition_index) != _vehicle_type_turret)
            {
                compute_airborne_ticks(vehicle_index, NULL);
            }
        }
        else
        {
            s_havok_vehicle_physics_instance physics_instance;
            if (vehicle->physics_flags.test(static_cast<e_object_physics_flags>(10)) &&
                vehicle_should_override_deactivation(vehicle_index))
            {
                object_set_at_rest(vehicle_index, false);
            }
            updated = true;

            vector3d linear_velocity;
            object_get_velocities(vehicle_index, &linear_velocity, NULL);
            s_vehicle_motor_state * state = static_cast<s_vehicle_motor_state *>(
                object_header_block_get(vehicle_index, &vehicle->motor_state));
            if (state->surging)
            {
                vehicle->throttle = *global_zero_vector3d;
                unit_get_facing_vector(vehicle_index, &vehicle->desired_facing_vector);
            }
            if (havok_vehicle_physics_instance_new(
                    &physics_instance,
                    vehicle_index,
                    vehicle->type_component.is_e_braking(vehicle_index),
                    true))
            {
                reinterpret_cast<bool *>(&physics_instance)[0xB8] = vehicle->control_flags.test(_unit_control_bit_30);
                reinterpret_cast<bool *>(&physics_instance)[0xB7] = vehicle->control_flags.test(static_cast<e_unit_control_flags>(35));
                if (!vehicle->vehicle_flags.test(static_cast<e_vehicle_flags>(2)))
                {
                    vehicle->type_component.update_physics(vehicle_index, &physics_instance);
                    if (debug_objects && debug_objects_vehicle_physics)
                    {
                        havok_vehicle_physics_render_debug(&physics_instance);
                    }
                }
                create_vehicle_specific_effects(vehicle_index);

                update_suspension(vehicle_index, true);
                compute_airborne_ticks(vehicle_index, &physics_instance);

                long i;
                s_vehicle_motor_physics_definition_layout const * vehicle_physics = &vehicle_definition->physics;
                float total_hover_height = 0.0f;
                vassert_tag_debug_untracked_jul_11_2011(
                    1165,
                    vehicle_physics->anti_gravity_point_count >= 0 && vehicle_physics->anti_gravity_point_count <= NUMBEROF(physics_instance.anti_gravity_points),
                    "VALID_COUNT(physics->anti_gravity_points.count, NUMBEROF(physics_instance.anti_gravity_points))");
                for (i = 0; i < vehicle_physics->anti_gravity_point_count; i++)
                {
                    s_vehicle_motor_physics_anti_gravity_point_layout const * point = &physics_instance.anti_gravity_points[i];
                    total_hover_height += point->antigrav_height_fraction;
                }
                vehicle->hover_height_fraction = (vehicle_physics->anti_gravity_point_count != 0)
                    ? (total_hover_height / static_cast<float>(vehicle_physics->anti_gravity_point_count))
                    : 0.0f;
            }
        }

        if (!game_is_predicted() &&
            !game_is_multiplayer() &&
            vehicle->type_component.kills_riders_at_terminal_velocity(vehicle_index))
        {
            bool rider_safe = vehicle->unit_flags.test(static_cast<e_unit_flags>(7));
            s_vehicle_globals_player_layout const * player_globals =
                static_cast<s_vehicle_globals_player_layout const *>(
                    tag_block_get_element_with_size(
                        &reinterpret_cast<s_vehicle_game_globals_layout *>(scenario_get_game_globals())->player_information,
                        0,
                        sizeof(s_vehicle_globals_player_layout)));
            vector3d linear_velocity;
            object_get_velocities(vehicle_index, &linear_velocity, NULL);
            if (!rider_safe &&
                player_globals->falling_damage_effect != NONE &&
                player_globals->terminal_velocity > 0.0f &&
                linear_velocity.k < -player_globals->terminal_velocity)
            {
                c_multi_unit_passenger_iterator iterator;
                // Both passenger passes share this second terminal velocity check.
                if (!rider_safe && linear_velocity.k < -player_globals->terminal_velocity)
                {
                    iterator.begin(vehicle_index);
                    while (iterator.next())
                    {
                        s_vehicle_motor_datum_layout * passenger = static_cast<s_vehicle_motor_datum_layout *>(
                            object_get_and_verify_type(iterator.m_passenger_unit_index, _object_type_mask_unit));
                        if (passenger->unit_flags.test(static_cast<e_unit_flags>(7)))
                        {
                            rider_safe = true;
                            break;
                        }
                    }

                    if (!rider_safe)
                    {
                        iterator.begin(vehicle_index);
                        while (iterator.next())
                        {
                            s_vehicle_motor_datum_layout * passenger = static_cast<s_vehicle_motor_datum_layout *>(
                                object_get_and_verify_type(iterator.m_passenger_unit_index, 0xFFFFFFFFUL));
                            if (((1 << passenger->object_identifier.get_type()) & 1) != 0 &&
                                !passenger->damage_flags.test(static_cast<e_object_damage_flags>(7)))
                            {
                                s_damage_data damage_data;
                                damage_data_new(&damage_data, player_globals->falling_damage_effect);
                                damage_reporting_info_build(
                                    &damage_data.reporting,
                                    static_cast<e_damage_reporting_type>(41),
                                    static_cast<e_damage_reporting_modifier>(0));
                                SET_FLAG(reinterpret_cast<unsigned long *>(&damage_data)[1], 2, true);
                                damage_compute_damage_owner_from_object_index(iterator.m_passenger_unit_index, &damage_data.damage_owner);
                                object_cause_damage_simple(&damage_data, iterator.m_passenger_unit_index, static_cast<e_predictability>(5));
                            }
                        }
                    }
                }
            }
        }

        vehicle->unit_flags.set(static_cast<e_unit_flags>(20), vehicle->control_flags.test(static_cast<e_unit_control_flags>(0)));
        if (vehicle->unit_flags.test(static_cast<e_unit_flags>(20)))
        {
            if (vehicle->crouch_amount < 1.0f)
            {
                vehicle->crouch_amount += game_tick_length() * vehicle_definition->crouch_transition_rate;
                vehicle->crouch_amount = (vehicle->crouch_amount > 1.0f) ? 1.0f : vehicle->crouch_amount;
                updated = true;
            }
        }
        else
        {
            if (vehicle->crouch_amount > 0.0f)
            {
                vehicle->crouch_amount -= game_tick_length() * vehicle_definition->crouch_transition_rate;
                vehicle->crouch_amount = (vehicle->crouch_amount > 0.0f) ? vehicle->crouch_amount : 0.0f;
                updated = true;
            }
        }

        {
            float function_value;
            if (object_get_function_value(vehicle_index, 524, vehicle->definition_index, &function_value))
            {
                bool is_e_braking = vehicle->type_component.is_e_braking(vehicle_index);
                bool should_be_active = (function_value >= vehicle_definition->brake_light_threshold) ? true : false;
                bool lights_changed;
                if (is_e_braking)
                {
                    lights_changed = (should_be_active != vehicle->vehicle_flags.test(static_cast<e_vehicle_flags>(1)));
                }
                else
                {
                    lights_changed = (should_be_active != vehicle->vehicle_flags.test(static_cast<e_vehicle_flags>(0)));
                }
                if (lights_changed)
                {
                    short mask = should_be_active ? static_cast<unsigned short>(0xFFFF) : 0;
                    if (is_e_braking)
                    {
                        for (long i = 0; i < vehicle_definition->physics.friction_points_block.count; i++)
                        {
                            s_friction_point_definition_layout const * friction_point_definition =
                                static_cast<s_friction_point_definition_layout const *>(
                                    tag_block_get_element_with_size(
                                        &vehicle_definition->physics.friction_points_block,
                                        i,
                                        sizeof(s_friction_point_definition_layout)));
                            if (friction_point_definition->flags.test(_friction_point_definition_destroy_bit) &&
                                friction_point_definition->destroyed_runtime_region_index != NONE)
                            {
                                vassert_tag_debug_untracked_jul_11_2011(
                                    1309,
                                    friction_point_definition->destroyed_runtime_region_index >= 0 &&
                                        friction_point_definition->destroyed_runtime_region_index < 16,
                                    "VALID_INDEX(friction_point_definition->destroyed_runtime_region_index, MAXIMUM_REGIONS_PER_MODEL)");
                                SET_FLAG(mask, friction_point_definition->destroyed_runtime_region_index, false);
                            }
                        }
                    }
                    object_set_model_state_property_per_region(vehicle_index, NONE, 0, mask, false);
                    if (is_e_braking)
                    {
                        vehicle->vehicle_flags.set(static_cast<e_vehicle_flags>(1), should_be_active);
                        vehicle->vehicle_flags.set(static_cast<e_vehicle_flags>(0), false);
                    }
                    else
                    {
                        vehicle->vehicle_flags.set(static_cast<e_vehicle_flags>(1), false);
                        vehicle->vehicle_flags.set(static_cast<e_vehicle_flags>(0), should_be_active);
                    }
                }
            }
        }
    }

    {
        bool animate = false;
        if (vehicle->parent_object_index != NONE)
        {
            // Attached vehicles get motion from their parent.
        }
        else if (vehicle->havok_component_index == NONE)
        {
            animate = true;
        }
        else if (!vehicle->physics_flags.test(static_cast<e_object_physics_flags>(10)))
        {
            animate = true;
        }
        if (unit_animation_is_active(vehicle_index))
        {
            if (motor_animation_get_state(vehicle_index) == 12)
            {
                // This state can remain at rest.
            }
            else
            {
                animate = true;
            }
        }

        if (animate)
        {
            updated = true;
            object_set_requires_motion(vehicle_index);
        }
    }

    animation_controls.set_defaults();
    animation_controls.mode_desired = 282;
    s_animation_state_change_settings state_change_settings;
    s_state_changes_requested requested_changes;
    motor_animation_build_state_change_settings_from_control_data(
        vehicle_index,
        &animation_controls,
        &requested_changes,
        &state_change_settings);
    motor_program_execute_state_change_settings(
        vehicle_index,
        &state_change_settings,
        animation_controls.state_is_urgent);

    return updated;
}

bool vehicle_update_wheelie_popping_force(long vehicle_index)
{
    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    s_vehicle_motor_definition_layout const * vehicle_definition =
        static_cast<s_vehicle_motor_definition_layout const *>(tag_get('vehi', vehicle->definition_index));
    bool wheelie_updated = false;

    if (vehicle_definition->flags.test(_vehicle_definition_pop_wheelies_bit) &&
        vehicle->havok_component_index != NONE)
    {
        float pitch_velocity = 0.0f;
        if (vehicle->motion_control_unit_index != NONE)
        {
            s_vehicle_motor_driver_layout * driver = static_cast<s_vehicle_motor_driver_layout *>(
                object_get_and_verify_type(vehicle->motion_control_unit_index, _object_type_mask_unit));
            pitch_velocity = -(driver->throttle_i - vehicle->wheelie_previous_value) * game_tick_length();
            vehicle->wheelie_previous_value = driver->throttle_i;
        }

        bool is_airborne = vehicle->airborne_ticks > 0;
        // Both pitch checks in the original retain the ground contact test.
        if (!is_airborne)
        {
            if (!is_airborne && pitch_velocity > k_real_epsilon)
            {
                if (vehicle->wheelie_velocity < -k_real_epsilon)
                {
                    vehicle->wheelie_velocity += pitch_velocity * k_driver_upward_velocity_scale;
                    vehicle->wheelie_velocity = PIN(vehicle->wheelie_velocity, -k_driver_max_downward_force, k_driver_max_upward_force);
                }
            }
            else if (!is_airborne && pitch_velocity < -k_real_epsilon)
            {
                vehicle->wheelie_velocity += pitch_velocity * k_driver_downward_velocity_scale;
                vehicle->wheelie_velocity = PIN(vehicle->wheelie_velocity, -k_driver_max_downward_force, k_driver_max_upward_force);
            }
            else
            {
                vehicle->wheelie_velocity *= k_driver_ground_velocity_falloff;
            }
        }
        else
        {
            vehicle->wheelie_velocity *= k_driver_airborne_velocity_falloff;
        }

        if (fabs(vehicle->wheelie_velocity - 0.0f) >= k_real_epsilon)
        {
            c_havok_component * havok_component = get_havok_component(vehicle->havok_component_index);
            if (havok_component->get_rigid_body_count() > 0)
            {
                vector3d velocity;
                havok_component->get_rigid_body_linear_velocity(0, &velocity);
                point_from_line3d(
                    reinterpret_cast<real_point3d const *>(&velocity),
                    &vehicle->up,
                    vehicle->wheelie_velocity,
                    reinterpret_cast<real_point3d *>(&velocity));
                havok_component->set_rigid_body_linear_velocity(0, &velocity);
            }
            wheelie_updated = true;
        }
    }
    return wheelie_updated;
}

bool vehicle_update_flipping(long vehicle_index)
{
    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    s_vehicle_motor_definition_layout const * vehicle_definition =
        static_cast<s_vehicle_motor_definition_layout const *>(tag_get('vehi', vehicle->definition_index));
    bool is_flipping = false;

    if (vehicle->vehicle_flags.test(static_cast<e_vehicle_flags>(_vehicle_flipping_bit)) &&
        vehicle->flip_direction != _vehicle_flip_direction_none &&
        vehicle->flip_ticks < game_seconds_to_ticks_round(2.0f) &&
        vehicle->up.k <= 0.9f &&
        vehicle->havok_component_index != NONE)
    {
        c_havok_component * havok_component = get_havok_component(vehicle->havok_component_index);
        if (havok_component->get_object_postion_controlling_rigid_body_index() != NONE)
        {
            vector3d axis;
            float flip_rate = static_cast<float>(
                (vehicle->flip_direction == _vehicle_flip_direction_left ||
                 vehicle->flip_direction == _vehicle_flip_direction_backward) ? 0.3 : -0.3);
            real_point3d center_of_mass = *global_origin3d;
            float aggregate_mass = 0.0f;

            if (vehicle->flip_direction == _vehicle_flip_direction_backward ||
                vehicle->flip_direction == _vehicle_flip_direction_forward)
            {
                cross_product3d(&vehicle->forward, &vehicle->up, &axis);
            }
            else
            {
                axis = vehicle->forward;
            }

            flip_rate *= PIN(
                (-2.0f * vehicle->up.k) / game_tick_length(),
                vehicle_definition->flip_rate_min,
                vehicle_definition->flip_rate_max);

            if (vehicle->flip_direction == _vehicle_flip_direction_left ||
                vehicle->flip_direction == _vehicle_flip_direction_right)
            {
                vector3d side;
                cross_product3d(&vehicle->forward, &vehicle->up, &side);
                point_from_line3d(
                    reinterpret_cast<real_point3d const *>(&axis),
                    &side,
                    -vehicle->forward.k,
                    reinterpret_cast<real_point3d *>(&axis));
            }

            for (long i = 0; i < havok_component->get_rigid_body_count(); i++)
            {
                long mass = static_cast<long>(havok_component->get_rigid_body_mass(i));
                real_point3d body_center_of_mass;
                havok_component->get_rigid_body_center_of_mass(i, &body_center_of_mass);
                point_from_line3d(
                    &center_of_mass,
                    reinterpret_cast<vector3d const *>(&body_center_of_mass),
                    static_cast<float>(mass),
                    &center_of_mass);
                aggregate_mass += static_cast<float>(mass);
            }
            scale_vector3d(
                reinterpret_cast<vector3d const *>(&center_of_mass),
                1.0f / aggregate_mass,
                reinterpret_cast<vector3d *>(&center_of_mass));

            for (long i = 0; i < havok_component->get_rigid_body_count(); i++)
            {
                vector3d angular_velocity;
                vector3d linear_velocity;
                havok_component->get_rigid_body_angular_velocity(i, &angular_velocity);
                havok_component->get_rigid_body_linear_velocity(i, &linear_velocity);
                scale_vector3d(&axis, flip_rate, &angular_velocity);
                real_point3d body_center_of_mass;
                havok_component->get_rigid_body_center_of_mass(i, &body_center_of_mass);
                vector3d relative_position;
                vector_from_points3d(&center_of_mass, &body_center_of_mass, &relative_position);
                vector3d direction = relative_position;
                float distance = normalize3d(&direction);
                if (distance != 0.0f)
                {
                    vector3d tangent;
                    cross_product3d(&axis, &direction, &tangent);
                    float tangent_speed = flip_rate * distance;
                    point_from_line3d(
                        reinterpret_cast<real_point3d const *>(global_zero_vector3d),
                        &tangent,
                        tangent_speed,
                        reinterpret_cast<real_point3d *>(&linear_velocity));
                }
                switch (vehicle_get_type(vehicle_index))
                {
                case _vehicle_type_human_tank:
                    scale_vector3d(
                        &vehicle->forward,
                        dot_product3d(&vehicle->forward, &linear_velocity),
                        &linear_velocity);
                    break;
                }
                object_set_at_rest(vehicle_index, false);
                havok_component->set_rigid_body_angular_velocity(i, &angular_velocity);
                havok_component->set_rigid_body_linear_velocity(i, &linear_velocity);
                static_cast<s_vehicle_motor_datum_layout *>(
                    object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle))->type_component.set_velocity_notify(
                        vehicle_index, &linear_velocity, &angular_velocity);
            }
        }
        vehicle->flip_ticks++;
        is_flipping = true;
    }
    else
    {
        vehicle->flip_ticks = 0;
        vehicle->flip_direction = _vehicle_flip_direction_none;
        vehicle->vehicle_flags.set(static_cast<e_vehicle_flags>(_vehicle_flipping_bit), false);
    }
    return is_flipping;
}

void create_vehicle_specific_effects(long vehicle_index)
{
    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    vehicle->type_component.create_effects(vehicle_index);
}

bool update_suspension(long vehicle_index, bool active)
{
    static long profile_index = profiler_add_new_definition("update_suspension", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 751);
    long frequency;
    s_game_performance_throttle_profile const * throttle;
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    s_vehicle_motor_physics_definition_layout const * physics_definition;
    long suspension_state_count;
    bool sound_played = false;
    {
        s_vehicle_motor_datum_layout * vehicle_data = static_cast<s_vehicle_motor_datum_layout *>(
            object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
        s_vehicle_motor_definition_layout const * vehicle_definition =
            static_cast<s_vehicle_motor_definition_layout const *>(tag_get('vehi', vehicle_data->definition_index));
        physics_definition = &vehicle_definition->physics;
        c_animation_manager * animation = static_cast<c_animation_manager *>(
            object_header_block_get(vehicle_index, &vehicle_data->animation_manager));
        long const k_default_frequency = 4;
        frequency = k_default_frequency;
        throttle = game_performance_throttle_profile_get();
        s_vehicle_suspension_state * suspensions = static_cast<s_vehicle_suspension_state *>(
            object_header_block_get_with_count(vehicle_index, &vehicle_data->suspensions, sizeof(s_vehicle_suspension_state), &suspension_state_count));
        frequency = (throttle != NULL)
            ? MAX(throttle->vehicle_suspension_update_frequency, frequency)
            : frequency;
        bool refresh_plane = (physics_definition->suspension_point_count == 0 ||
            object_scheduler_update_phase_index(
                vehicle_index,
                static_cast<e_object_scheduler_task>(1),
                frequency,
                static_cast<float>(physics_definition->suspension_point_count) * 0.5f));

        {
            suspension_animation_iterator iterator;
            float maximum_compression_delta = 0.0f;
            long region_count;
            {
                object_region_information * region_info;
                object_get_region_information(vehicle_index, &region_count, NULL, &region_info);
                bool any_changed = false;

                while (animation->find_next_vehicle_suspension(&iterator))
                {
                    float target_compression;
                    float new_compression;
                    s_vehicle_suspension_state * current_suspension = &suspensions[iterator.suspension_index];
                    float previous_compression = current_suspension->compression;
                    object_marker marker;
                    short count = object_get_markers_by_string_id(vehicle_index, iterator.region_name, &marker, 1);
                    vassert_tag_debug_untracked_jul_11_2011(
                        790,
                        iterator.suspension_index >= 0 && iterator.suspension_index < suspension_state_count,
                        "VALID_INDEX(iterator.suspension_index, suspension_count)");

                    if (count == 1 && iterator.region_name != 0)
                    {
                        bool destroyed = false;
                        for (long i = 0; i < physics_definition->friction_points_block.count; i++)
                        {
                            s_friction_point_definition_layout const * friction_point_definition =
                                static_cast<s_friction_point_definition_layout const *>(
                                    tag_block_get_element_with_size(&physics_definition->friction_points_block, i, sizeof(s_friction_point_definition_layout)));
                            if (friction_point_definition->destroyed_region_name == iterator.destroyed_region_name &&
                                friction_point_definition->destroyed_runtime_region_index != NONE)
                            {
                                vassert_tag_debug_untracked_jul_11_2011(
                                    804,
                                    friction_point_definition->destroyed_runtime_region_index >= 0 &&
                                        friction_point_definition->destroyed_runtime_region_index < region_count,
                                    "VALID_INDEX(friction_point_definition->destroyed_runtime_region_index, region_count)");
                                if (region_info[friction_point_definition->destroyed_runtime_region_index].region_state >=
                                    friction_point_definition->destroyed_state)
                                {
                                    destroyed = true;
                                }
                                break;
                            }
                        }

                        {
                            vector3d direction;
                            float full_extension;
                            real_point3d ray_origin;
                            {
                                float suspension_offset;
                                float compressed_distance;
                                suspension_offset = (destroyed ? iterator.destroyed_offset : iterator.offset) * vehicle_data->scale;
                                full_extension = destroyed ? iterator.destroyed_compression_distance : iterator.compression_distance;
                                compressed_distance = destroyed ? iterator.destroyed_extension_distance : iterator.extension_distance;

                                ray_origin = marker.matrix.position;
                                direction = vehicle_data->up;
                                point_from_line3d(&ray_origin, &direction, suspension_offset, &ray_origin);
                                scale_vector3d(&direction, -compressed_distance, &direction);

                                float t;
                                // The suspension trace only runs for markers attached to the root node.
                                if (marker.node_index == 0)
                                {
                                    if (vehicle_data->havok_component_index != NONE &&
                                        collision_test_suspension(vehicle_index, &ray_origin, &direction, &current_suspension->cache, &t, !refresh_plane))
                                    {
                                        float travel = compressed_distance - full_extension;
                                        if (fabs(travel - 0.0f) >= k_real_epsilon)
                                        {
                                            target_compression = 1.0f - (compressed_distance * t - full_extension) / travel;
                                            target_compression = PIN(target_compression, 0.0f, 1.0f);
                                        }
                                        else
                                        {
                                            target_compression = 0.0f;
                                        }
                                    }
                                    else
                                    {
                                        target_compression = collision_test_point(_collision_test_for_vehicles_flags, &ray_origin, vehicle_index, NONE) ? 1.0f : 0.0f;
                                    }
                                }
                                if (debug_objects && g_debug_objects_vehicle_suspensions)
                                {
                                    float current_length;
                                    float travel;
                                    {
                                        vector3d travel_vector;
                                        real_point3d current_point;
                                        float compression_length;
                                        float extension_ratio;
                                        char label[32];
                                        real_point3d extended_point;
                                        {
                                            float extension_ratio_clamped = PIN(1.0f - target_compression, 0.0f, 1.0f);
                                            travel = MAX(k_real_epsilon, compressed_distance - full_extension);
                                            compression_length = MAX(k_real_epsilon, compressed_distance);
                                            current_length = compressed_distance - target_compression * travel;
                                            float length_fraction = current_length / compression_length;
                                            extension_ratio = full_extension / compression_length;

                                            real_point3d start_point;
                                            point_from_line3d(&ray_origin, &direction, extension_ratio, &start_point);
                                            point_from_line3d(&ray_origin, &direction, 1.0f, &extended_point);
                                            point_from_line3d(&ray_origin, &direction, length_fraction, &current_point);

                                            render_debug_string_at_point(&marker.matrix.position, string_id_get_string_const(iterator.region_name), global_real_argb_white);
                                            render_debug_sphere(true, &marker.matrix.position, 0.01f, global_real_argb_grey);
                                            render_debug_line(true, &marker.matrix.position, &ray_origin, global_real_argb_grey);
                                            render_debug_sphere(true, &ray_origin, 0.01f, global_real_argb_grey);
                                            render_debug_line(true, &ray_origin, &start_point, global_real_argb_grey);

                                            vector_from_points3d(&start_point, &extended_point, &travel_vector);
                                            render_debug_cylinder(true, &start_point, &travel_vector, 0.3f, global_real_argb_purple);
                                            render_debug_line(true, &start_point, &extended_point, global_real_argb_purple);

                                            vector3d travel_direction = travel_vector;
                                            normalize3d(&travel_direction);
                                            scale_vector3d(&travel_direction, 0.001f, &travel_direction);
                                            render_debug_sphere(true, &current_point, 0.01f, global_real_argb_red);
                                            render_debug_cylinder(true, &current_point, &travel_direction, 0.299f, global_real_argb_red);

                                            csnzprintf(label, sizeof(label), "%0.02f (%i%%)", current_length, static_cast<long>(extension_ratio_clamped * 100.0f));
                                            render_debug_string_at_point(&current_point, label, global_real_argb_red);
                                        }
                                    }
                                }
                            }
                        }

                        maximum_compression_delta = (target_compression - previous_compression > maximum_compression_delta)
                            ? (target_compression - previous_compression)
                            : maximum_compression_delta;
                        new_compression = active
                            ? real_max(0.5f * (target_compression + previous_compression), target_compression)
                            : target_compression;
                        if (fabs(current_suspension->compression - new_compression) >= k_real_epsilon)
                        {
                            any_changed = true;
                            current_suspension->compression = new_compression;
                        }
                    }
                }

                {
                    float min_sound_delta = 0.3f;
                    float max_sound_delta = 0.9f;
                    if (vehicle_definition->suspension_sound != NONE && maximum_compression_delta > min_sound_delta && active)
                    {
                        float sound_scale = (maximum_compression_delta - min_sound_delta) / (max_sound_delta - min_sound_delta);
                        object_impulse_sound_new(
                            vehicle_index,
                            vehicle_definition->suspension_sound,
                            NONE,
                            global_origin3d,
                            global_forward3d,
                            PIN(sound_scale, 0.0f, 1.0f));
                        sound_played = true;
                    }
                }

                if (any_changed)
                {
                    object_set_requires_motion(vehicle_index);
                }
            }
        }
        vehicle_data->vehicle_flags.set(static_cast<e_vehicle_flags>(7), active);
    }
    return sound_played;
}

bool collision_test_suspension(
    long vehicle_index,
    real_point3d const * origin,
    vector3d const * direction,
    s_vehicle_suspension_cache * cache,
    float * out_distance,
    bool use_cached_plane)
{
    bool hit;
    if (!use_cached_plane)
    {
        vector3d scaled_direction;
        scale_vector3d(direction, k_vehicle_suspension_ray_test_overcast_factor, &scaled_direction);
        {
            s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
                object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
            s_havok_ray_test ray_test;
            ray_test.point = *origin;
            ray_test.vector = scaled_direction;
            hit = havok_ray_cast_in_aabb_phantom(vehicle->havok_component_index, &ray_test, true);
            if (hit)
            {
                real_point3d intersection;
                point_from_line3d(&ray_test.point, &ray_test.vector, ray_test.t, &intersection);
                plane3d_from_point_and_normal(
                    &cache->ground_plane,
                    &intersection,
                    &reinterpret_cast<s_vehicle_motor_ray_test_layout *>(&ray_test)->normal);
                *out_distance = ray_test.t * k_vehicle_suspension_ray_test_overcast_factor;
                hit = ray_test.t < k_vehicle_suspension_inverse_ray_test_overcast_factor;
            }
            else
            {
                cache->ground_plane.n = *global_up3d;
                cache->ground_plane.d = -10000.0f;
            }
        }
    }
    else
    {
        hit = vector_intersect_plane3d(origin, direction, &cache->ground_plane, out_distance) && *out_distance >= 0.0f;
    }
    return hit;
}

void compute_airborne_ticks(long vehicle_index, s_havok_vehicle_physics_instance const * instance)
{
    s_vehicle_motor_datum_layout * vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    s_vehicle_motor_definition_layout const * vehicle_definition =
        static_cast<s_vehicle_motor_definition_layout const *>(tag_get('vehi', vehicle->definition_index));
    s_vehicle_motor_physics_definition_layout const * physics = &vehicle_definition->physics;
    bool on_ground = false;

    if (vehicle->airborne_ticks < 255 && vehicle_has_dynamic_rigid_bodies(vehicle_index))
    {
        vehicle->airborne_ticks += 1;
    }

    if (instance != NULL)
    {
        for (long i = 0; i < physics->anti_gravity_point_count; i++)
        {
            s_vehicle_motor_physics_anti_gravity_point_layout const * point = &instance->anti_gravity_points[i];
            if (point->is_in_contact)
            {
                vehicle->airborne_ticks = 0;
                break;
            }
        }
        for (long i = 0; i < physics->friction_point_count; i++)
        {
            s_friction_vehicle_physics_point_datum const * point = &instance->friction_points[i];
            if (point->on_ground)
            {
                on_ground = true;
                break;
            }
        }
        on_ground |= (havok_object_has_contact_points(vehicle_index) || object_is_at_rest(vehicle_index));
    }
    else
    {
        on_ground = true;
    }

    if (on_ground)
    {
        if (vehicle->grounded_ticks < 255)
        {
            vehicle->grounded_ticks += 1;
        }
        vehicle->airborne_ticks = 0;
    }
    else
    {
        vehicle->grounded_ticks = 0;
    }

    if (on_ground && vehicle->type_component.vector_is_upsides_down(vehicle_index, &vehicle->up))
    {
        if (vehicle->flipped_ticks < 255)
        {
            vehicle->flipped_ticks += 1;
        }
    }
    else
    {
        vehicle->flipped_ticks = 0;
    }
}

bool vehicle_has_dynamic_rigid_bodies(long vehicle_index)
{
    bool is_dynamic;
    long ultimate_parent_index = object_get_ultimate_parent(vehicle_index);
    s_vehicle_motor_datum_layout const * parent_object = static_cast<s_vehicle_motor_datum_layout const *>(
        object_get_and_verify_type_const(ultimate_parent_index, 0xFFFFFFFFUL));
    is_dynamic = false;
    if (parent_object->havok_component_index != NONE)
    {
        c_havok_component * havok_component = get_havok_component(parent_object->havok_component_index);
        is_dynamic = havok_component != NULL && havok_component->has_dynamic_rigid_bodies();
    }
    return is_dynamic;
}

bool vehicle_is_actively_controlled_turret(long vehicle_index)
{
    s_vehicle_motor_datum_layout * target_vehicle = static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    bool active = false;
    if (vehicle_definition_get_default_type(target_vehicle->definition_index) == _vehicle_type_turret)
    {
        long current_index = vehicle_index;
        // Retail counts the traversal steps without testing the counter.
        long iteration = 0;
        do
        {
            s_vehicle_motor_unit_layout * unit = static_cast<s_vehicle_motor_unit_layout *>(
                object_get_and_verify_type(current_index, _object_type_mask_unit));
            if (unit->flags.test(static_cast<e_unit_flags>(_unit_flag_actively_controlled_bit)))
            {
                active = true;
                break;
            }
            iteration++;
            current_index = unit->weapon_control_unit_index;
            if (current_index == vehicle_index)
            {
                vassert_tag_debug_untracked_jul_11_2011(1428, 0, "there is a loop in unit.weapon_control_unit_index of this vehicle");
                break;
            }
        }
        while (current_index != NONE);
    }
    return active;
}

e_motor_program vehicle_program_move(long vehicle_index)
{
    static_cast<s_vehicle_motor_datum_layout *>(
        object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle))->type_component.move(vehicle_index);
    return _motor_program_none;
}

void vehicle_program_handle_deleted_object(long vehicle_index, long deleted_object_index)
{
}
