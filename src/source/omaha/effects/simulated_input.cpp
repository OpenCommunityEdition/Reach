#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\simulated_input.cpp"

/* ---------- headers */

#include <string.h>

#include "omaha\effects\simulated_input.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\camera\director.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\random_math.h"
#include "omaha\objects\objects.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

__declspec(thread) s_simulated_input_global_data * simulated_input_globals;

t_restricted_allocation_manager<
    k_game_state_update_region,
    NULL,
    NULL,
    __tls_set_g_simulated_input_globals_allocator> g_simulated_input_globals_allocator;

static s_tag_struct_legacy_vtable const simulated_input_stick_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const simulated_input_stick_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim simulated_input_stick_struct_vtable_shim(
    &simulated_input_stick_struct_legacy_vtable,
    &simulated_input_stick_struct_manual_fixup);

static s_tag_struct_legacy_vtable const simulated_input_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const simulated_input_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim simulated_input_struct_definition_vtable_shim(
    &simulated_input_struct_definition_legacy_vtable,
    &simulated_input_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_simulated_input_vtable = {};
s_tag_group_stream_definition legacy_simulated_input_stream_definition;
s_tag_group_sync_definition legacy_simulated_input_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_simulated_input_vtable_shim(
    &legacy_simulated_input_vtable,
    &legacy_simulated_input_stream_definition,
    &legacy_simulated_input_xsync_declaration);

/* ---------- public code */

void __tls_set_g_simulated_input_globals_allocator(void * new_address)
{
    simulated_input_globals = static_cast<s_simulated_input_global_data *>(new_address);
}

void simulated_input_initialize(void)
{
    simulated_input_globals = static_cast<s_simulated_input_global_data *>(
        g_simulated_input_globals_allocator.reserve_memory(
            "simulated_input",
            NULL,
            sizeof(s_simulated_input_global_data),
            0));
}

void simulated_input_dispose(void)
{
}

void simulated_input_initialize_for_new_map(void)
{
    memset(simulated_input_globals, 0, sizeof(s_simulated_input_global_data));
    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        simulated_input_clear(player_index);
    }
}

void simulated_input_dispose_from_old_map(void)
{
}

void simulated_input_update(float dt)
{
    if (game_in_progress())
    {
        c_data_iterator<player_datum> player_iterator;
        player_iterator.begin(player_data);
        while (player_iterator.next())
        {
            long player_index = player_iterator.get_absolute_index();
            s_simulated_input_player_datum * simulated_input_player = simulated_input_get(player_index);
            for (long impulse_index = 0; impulse_index < k_maximum_simulated_input_count; impulse_index++)
            {
                if (simulated_input_player->impulses[impulse_index].definition_index != NONE)
                {
                    s_simulated_input_definition const * definition =
                        static_cast<s_simulated_input_definition const *>(
                            tag_get(
                                SIMULATED_INPUT_DEFINITION_TAG,
                                simulated_input_player->impulses[impulse_index].definition_index));
                    simulated_input_player->elapsed_times[impulse_index] += dt;
                    float duration = MAX(definition->move.duration, definition->look.duration);
                    if (simulated_input_player->elapsed_times[impulse_index] < duration)
                    {
                        simulated_input_player->impulses[impulse_index].area_control.update();
                    }
                    else
                    {
                        simulated_input_clear_impulse(player_index, impulse_index);
                    }
                }
            }
        }
    }
}

s_simulated_input_player_datum * simulated_input_get(long datum_index)
{
#line 58
    assert_tag_debug_untracked_jul_11_2011(58, simulated_input_globals);
#line 59
    assert_tag_debug_untracked_jul_11_2011(59, VALID_INDEX(datum_index, k_maximum_players));
    return &simulated_input_globals->players[datum_index];
}

void simulated_input_player_impulse(
    long unit_index,
    long definition_index,
    long damage_owner_unit_index,
    vector3d const * direction,
    float scale,
    s_area_control_datum const * area_control)
{
#line 325
    assert_tag_debug_untracked_jul_11_2011(325, unit_index!=NONE);
    if (definition_index != NONE && !game_is_playback())
    {
        unit_datum const * unit = static_cast<unit_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        long player_index = unit->unit.player_index;
        e_input_user_index user_index = k_input_user_none;
        if (player_index != NONE && (user_index = player_mapping_get_input_user(player_index)) != k_input_user_none)
        {
            long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
            s_simulated_input_player_datum * player_data = simulated_input_get(absolute_player_index);
            s_simulated_input_definition const * definition =
                static_cast<s_simulated_input_definition const *>(tag_get(SIMULATED_INPUT_DEFINITION_TAG, definition_index));
            long slot_index = simulated_input_find_available_impulse_index(absolute_player_index);

            float move_angle = _real_random_range(
                get_local_random_seed_address(),
                NULL,
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                346,
                definition->move.minimum_angle * k_degrees_to_radians,
                definition->move.maximum_angle * k_degrees_to_radians);
            float look_angle = _real_random_range(
                get_local_random_seed_address(),
                NULL,
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                349,
                definition->look.minimum_angle * k_degrees_to_radians,
                definition->look.maximum_angle * k_degrees_to_radians);

            e_simulated_input_mapping_type move_mapping = static_cast<e_simulated_input_mapping_type>(definition->move.mapping_type);
            e_simulated_input_mapping_type look_mapping = static_cast<e_simulated_input_mapping_type>(definition->look.mapping_type);

            vector3d damage_direction;
#line 356
            assert_tag_debug_untracked_jul_11_2011(356, object_try_and_get(damage_owner_unit_index));
            simulated_input_compute_base_direction(
                definition_index,
                definition->move.direction_type,
                unit_index,
                damage_owner_unit_index,
                direction,
                &damage_direction);
            move_angle += simulated_input_compute_desired_input_stick_angle(user_index, &damage_direction, move_mapping);

#line 367
            assert_tag_debug_untracked_jul_11_2011(367, object_try_and_get(damage_owner_unit_index));
            simulated_input_compute_base_direction(
                definition_index,
                definition->look.direction_type,
                unit_index,
                damage_owner_unit_index,
                direction,
                &damage_direction);
            look_angle += simulated_input_compute_desired_input_stick_angle(user_index, &damage_direction, look_mapping);

            player_data->impulses[slot_index].definition_index = definition_index;
            player_data->impulses[slot_index].scale = scale;
            set_real_vector2d(&player_data->impulses[slot_index].move_direction, cosine(move_angle), sine(move_angle));
            set_real_vector2d(&player_data->impulses[slot_index].look_direction, cosine(look_angle), sine(look_angle));
            player_data->elapsed_times[slot_index] = 0.0f;
            if (area_control != NULL)
            {
                player_data->impulses[slot_index].area_control = *area_control;
            }
            else
            {
                player_data->impulses[slot_index].area_control.clear();
            }
        }
    }
}

long simulated_input_find_available_impulse_index(long player_datum_index)
{
    s_simulated_input_player_datum * player_datum = simulated_input_get(player_datum_index);
    long oldest_index = 0;
    float longest_time = player_datum->elapsed_times[0];
    for (unsigned long impulse_index = 1; impulse_index < k_maximum_simulated_input_count; impulse_index++)
    {
        if (player_datum->elapsed_times[impulse_index] > longest_time)
        {
            oldest_index = impulse_index;
            longest_time = player_datum->elapsed_times[impulse_index];
        }
    }
    return oldest_index;
}

float simulated_input_compute_desired_input_stick_angle(
    e_input_user_index user_index,
    vector3d const * direction,
    e_simulated_input_mapping_type mapping_type)
{
    long unit_index;
    float stick_angle = 0.0f;
    unit_index = player_mapping_get_unit_by_input_user(user_index);
    if (unit_index != NONE)
    {
        vector3d up_vector = *global_up3d;
        vector3d forward;
        real_point3d view_position;
        vector3d camera_dir;

        director_game_camera_deterministic(unit_index, &view_position, &camera_dir);
        object_get_orientation(unit_index, &forward, &up_vector);

        switch (mapping_type)
        {
            case _simulated_input_mapping_type_top_down:
            {
                vector3d planar_direction = *direction;
                planar_direction.k = 0.0f;
                if (normalize3d(&planar_direction) != 0.0f)
                {
                    euler_angles2d damage_angles;
                    euler_angles2d_from_vector3d(&damage_angles, &planar_direction);
                    euler_angles3d desired_angles;
                    player_control_get_desired_angles(user_index, &desired_angles);
                    stick_angle = (desired_angles.yaw - damage_angles.yaw) + k_half_circle;
                }
                else
                {
                    generate_event(
                        _event_message,
                        "simulated_input: invalid damage dir: (%.3f, %.3f, %.3f)",
                        planar_direction.i,
                        planar_direction.j,
                        planar_direction.k);
                }
                break;
            }
            case _simulated_input_mapping_type_screen_space:
            {
                plane3d camera_plane;
                plane3d_from_point_and_normal(&camera_plane, &view_position, &camera_dir);
                vector3d projected_direction;
                project_vector_onto_plane3d(direction, &camera_plane, &projected_direction);
                if (normalize3d(&projected_direction) != 0.0f)
                {
                    negate_vector3d(&projected_direction, &projected_direction);
                    stick_angle = angle_between_vectors3d(&projected_direction, &up_vector);
                    vector3d camera_left;
                    cross_product3d(&camera_dir, &up_vector, &camera_left);
                    if (dot_product3d(&camera_left, &projected_direction) < 0.0f)
                    {
                        stick_angle = -stick_angle;
                    }
                }
                else
                {
                    generate_event(
                        _event_message,
                        "simulated_input: invalid damage dir: (%.3f, %.3f, %.3f)",
                        projected_direction.i,
                        projected_direction.j,
                        projected_direction.k);
                }
                break;
            }
        }
    }

    generate_event(_event_verbose, "simulated_input: angle: %.3f", stick_angle * k_radians_to_degrees);
    return stick_angle;
}

void simulated_input_compute_base_direction(
    long tag_index,
    short direction_type,
    long victim_unit_index,
    long damage_owner_unit_index,
    vector3d const * hit_vector,
    vector3d * result_direction)
{
#line 248
    assert_tag_debug_untracked_jul_11_2011(248, result_direction);
    switch (direction_type)
    {
        case _simulated_input_direction_type_none:
            *result_direction = *global_zero_vector3d;
            break;

        case _simulated_input_direction_type_hit_vector:
            *result_direction = *hit_vector;
            break;

        case _simulated_input_direction_type_inverse_hit_vector:
        {
            vector3d inverted_hit_vector;
            negate_vector3d(hit_vector, &inverted_hit_vector);
            *result_direction = inverted_hit_vector;
            break;
        }

        case _simulated_input_direction_type_attacker_to_victim:
        {
#line 272
            assert_tag_debug_untracked_jul_11_2011(272, object_try_and_get(damage_owner_unit_index));
            if (damage_owner_unit_index != NONE)
            {
                real_point3d attacker_origin;
                real_point3d victim_origin;
                vector3d direction;
                object_get_origin(damage_owner_unit_index, &attacker_origin);
                object_get_origin(victim_unit_index, &victim_origin);
                vector_from_points3d(&attacker_origin, &victim_origin, &direction);
                *result_direction = direction;
            }
            else
            {
                generate_event(
                    _event_warning,
                    "simulated_input: no attacker found (tag: %s)",
                    tag_name_strip_path(tag_get_name(tag_index)));
            }
            break;
        }

        case _simulated_input_direction_type_victim_to_attacker:
        {
#line 293
            assert_tag_debug_untracked_jul_11_2011(293, object_try_and_get(damage_owner_unit_index));
            if (damage_owner_unit_index != NONE)
            {
                real_point3d attacker_origin;
                real_point3d victim_origin;
                vector3d direction;
                object_get_origin(damage_owner_unit_index, &attacker_origin);
                object_get_origin(victim_unit_index, &victim_origin);
                vector_from_points3d(&victim_origin, &attacker_origin, &direction);
                *result_direction = direction;
            }
            else
            {
                generate_event(
                    _event_warning,
                    "simulated_input: no attacker found (tag: %s)",
                    tag_name_strip_path(tag_get_name(tag_index)));
            }
            break;
        }
    }
}

void simulated_input_clear_impulse(long player_datum_index, long impulse_index)
{
    s_simulated_input_player_datum * simulated_input_player = simulated_input_get(player_datum_index);
#line 411
    assert_tag_debug_untracked_jul_11_2011(411, VALID_INDEX(impulse_index, k_maximum_simulated_input_count));
    simulated_input_player->impulses[impulse_index].definition_index = NONE;
    simulated_input_player->impulses[impulse_index].scale = 1.0f;
    set_real_vector2d(&simulated_input_player->impulses[impulse_index].move_direction, 0.0f, 0.0f);
    set_real_vector2d(&simulated_input_player->impulses[impulse_index].look_direction, 0.0f, 0.0f);
    simulated_input_player->impulses[impulse_index].area_control.clear();
}

void simulated_input_clear(long player_datum_index)
{
    s_simulated_input_player_datum * simulated_input_player = simulated_input_get(player_datum_index);
    memset(simulated_input_player, 0, sizeof(s_simulated_input_player_datum));
    for (long impulse_index = 0; impulse_index < k_maximum_simulated_input_count; impulse_index++)
    {
        simulated_input_clear_impulse(player_datum_index, impulse_index);
    }
}

bool simulated_input_apply(long player_index, float dt, euler_angles2d * aim_angles, vector2d * move_vector)
{
    bool applied = false;
    vector2d desired_move = { 0.0f, 0.0f };
    vector2d desired_look = { 0.0f, 0.0f };

    if (!game_is_playback())
    {
        e_input_user_index input_user_index = player_mapping_get_input_user(player_index);
        long controlled_unit_index = player_mapping_get_unit_by_input_user(input_user_index);
        float zoom_factor = (controlled_unit_index != NONE)
            ? unit_get_zoom_magnification(controlled_unit_index, unit_get_zoom_level(controlled_unit_index))
            : 1.0f;
        float zoom_scale = (zoom_factor > k_real_epsilon)
            ? (1.0f / zoom_factor)
            : 1.0f;
        float frame_scale = dt / game_tick_length();

        if (VALID_INDEX(input_user_index, k_number_of_input_users))
        {
            long player_datum_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
            s_simulated_input_player_datum * simulated_input_player = simulated_input_get(player_datum_index);
            for (long impulse_index = 0; impulse_index < k_maximum_simulated_input_count; impulse_index++)
            {
                if (simulated_input_player->impulses[impulse_index].definition_index != NONE)
                {
                    s_simulated_input_definition const * definition =
                        static_cast<s_simulated_input_definition const *>(
                            tag_get(
                                SIMULATED_INPUT_DEFINITION_TAG,
                                simulated_input_player->impulses[impulse_index].definition_index));
                    float elapsed_time = simulated_input_player->elapsed_times[impulse_index];

                    if (definition->move.duration != 0.0f && elapsed_time < definition->move.duration)
                    {
                        vector2d move_delta = simulated_input_player->impulses[impulse_index].move_direction;
                        float move_magnitude = simulated_input_player->impulses[impulse_index].scale;
                        move_magnitude *= simulated_input_player->impulses[impulse_index].area_control.m_scale;
                        move_magnitude *= definition->move.scale_function.evaluate_scalar(
                            PIN(elapsed_time / definition->move.duration, 0.0f, 1.0f),
                            1.0f);
                        move_magnitude *= zoom_scale;
                        move_magnitude *= frame_scale;
                        scale_vector2d(&move_delta, move_magnitude, &move_delta);
                        add_vectors2d(&desired_move, &move_delta, &desired_move);
                    }

                    if (definition->look.duration != 0.0f && elapsed_time < definition->look.duration)
                    {
                        vector2d look_delta = simulated_input_player->impulses[impulse_index].look_direction;
                        float look_magnitude = simulated_input_player->impulses[impulse_index].scale;
                        look_magnitude *= simulated_input_player->impulses[impulse_index].area_control.m_scale;
                        look_magnitude *= definition->look.scale_function.evaluate_scalar(
                            PIN(elapsed_time / definition->look.duration, 0.0f, 1.0f),
                            1.0f);
                        look_magnitude *= zoom_scale;
                        look_magnitude *= frame_scale;
                        scale_vector2d(&look_delta, look_magnitude, &look_delta);
                        add_vectors2d(&desired_look, &look_delta, &desired_look);
                    }

                    applied = true;
                }
            }
        }
    }

    set_real_euler_angles2d(aim_angles, desired_look.i, desired_look.j);
    set_real_vector2d(move_vector, desired_move.i, desired_move.j);
    return applied;
}
