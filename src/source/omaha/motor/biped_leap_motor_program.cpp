/* ---------- headers */

#include "omaha\motor\biped_leap_motor_program.h"
const float k_cosine45 = k_one_over_root2;

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\animations\mixing_board\mixing_board_slider.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\items\projectiles.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\motor\motor_animation.h"
#include "omaha\motor\motor_request.h"
#include "omaha\motor\motor_system.h"
#include "omaha\motor\motor_system_biped.h"
#include "omaha\motor\mover.h"
#include "omaha\objects\object_early_movers.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\character_physics.h"
#include "omaha\physics\character_physics_mode_ground.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\render_debug.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\biped_definitions.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"

/* ---------- definitions */

#define BIPED_LEAP_UNIT_VIEW(b) (reinterpret_cast<s_biped_leap_unit_view *>(b))
#define BIPED_LEAP_PHYSICS(b) (reinterpret_cast<c_character_physics_component *>((b)->biped.physics_storage))

/* ---------- constants */

static long const k_biped_leap_task_count = 3;

/* ---------- prototypes */

static void project_world_matrix_to_up_vector(vector3d const * up_vector, real_matrix4x3 const * world_matrix, real_matrix4x3 * ground_matrix);
static e_motor_result biped_leap_submit(long biped_index, c_motor_request_base const * request);
static bool biped_leap_activate(long biped_index);
static float compute_biped_leap_completion_ratio(c_biped_leap_state const * leap_state, real_matrix4x3 const * object_world_matrix, float biped_radius);
static bool leap_orientation_update(long biped_index);
static void leap_animation_update(long biped_index, s_animation_control_data * animation_control);
static bool biped_leap_update(long object_index);
static void handle_leap_motor_program_exit(long biped_index, vector3d const * new_up_vector, float interpolation_time);
static e_motor_program biped_leap_move(long biped_index);
static bool biped_leap_in_airborne_state(long biped_index);
static void leaping_biped_ground_plane_fix_transform_to_physics(long biped_index, real_matrix4x3 * world_matrix);
static void leaping_biped_ground_plane_fix_transform_from_physics(long biped_index, real_matrix4x3 * world_matrix);
static void leaping_preprocess_node_orientations(long biped_index, c_big_flags_typed_no_init<long, 256> const * node_mask, long node_orientation_count, real_orientation * node_orientations);

/* ---------- globals */

extern float const k_standard_interpolation_time;

s_motor_task_definition g_biped_leap_task =
{
    _motor_task_leap,
    const_cast<char *>("biped_leap"),
    biped_leap_submit,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL
};

bool g_leap_force_start_rotation = false;
bool g_leap_force_end_rotation = false;
bool g_leap_force_flight_start_rotation = false;
bool g_leap_force_flight_end_rotation = false;
float g_leap_flight_path_scale = 1.0f;
float g_leap_departure_power = 3.0f;
float g_leap_departure_scale = 0.6f;
float g_leap_arrival_power = 3.0f;
float g_leap_arrival_scale = 1.0f;
float g_leap_twist_power = 0.5f;
float g_leap_cannonball_power = 0.333f;
float g_leap_cannonball_scale = 0.4f;
float g_leap_idle_power = 3.0f;
float g_leap_idle_scale = 0.5f;
float g_leap_overlay_power = 2.0f;
float g_leap_overlay_scale = 1.0f;

float g_leap_interpolation_limit = k_standard_interpolation_time / 4.0f;

static s_motor_task_definition * biped_leap_task_list[k_biped_leap_task_count] =
{
    &g_ping_task,
    &g_unit_die_task,
    &g_biped_leap_recovery_task
};

c_motor_program_definition biped_leap_program_definition(
    biped_leap_activate,
    NULL,
    NULL,
    generic_motor_program_submit,
    biped_leap_update,
    biped_leap_move,
    NULL,
    biped_leap_task_list,
    static_cast<short>(NUMBEROF(biped_leap_task_list)),
    biped_leap_in_airborne_state,
    NULL,
    NULL,
    leaping_biped_ground_plane_fix_transform_to_physics,
    leaping_biped_ground_plane_fix_transform_from_physics,
    leaping_preprocess_node_orientations,
    NULL,
    NULL,
    biped_leap_render_debug);

/* ---------- public code */

bool leap_build_trajectory(
    long biped_index,
    real_point3d const * destination,
    vector3d const * destination_normal,
    float const * forced_speed,
    vector3d * aim_vector_ref,
    float * velocity_ref,
    short * ticks_ref,
    float * total_distance)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    ::biped_definition const * biped_definition = static_cast<::biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->object.definition_index));
    float radius = biped_definition->biped.physics.collision_radius;
    float gravity_scale = 1.0f;
    bool trajectory_found = false;
    gravity_scale = biped_get_gravity_scale(biped_index);
    float jump_speed;

    if (forced_speed != NULL)
    {
        jump_speed = *forced_speed;
    }
    else if (BIPED_LEAP_UNIT_VIEW(biped)->actor_index != NONE)
    {
        jump_speed = actor_get_max_jump_speed(BIPED_LEAP_UNIT_VIEW(biped)->actor_index, NULL);
    }
    else
    {
        jump_speed = biped_definition->biped.jump_velocity;
    }

    real_point3d biped_origin;
    object_get_origin(biped_index, &biped_origin);
    point_from_line3d(&biped_origin, &biped->object.up, radius, &biped_origin);

    real_point3d arrival_point;
    point_from_line3d(destination, destination_normal, radius, &arrival_point);

    float ballistic_fraction = biped_definition->biped.leaping_data.leap_arc_value;
    if (destination_normal->k < -k_quarter_circle)
    {
        ballistic_fraction = 0.0f;
    }

    float desired_velocity;
    float time;
    float minimum_speed;
    vector3d aim_vector;
    if (projectile_aim_ballistic(jump_speed, gravity_scale, object_get_location(biped_index), &biped_origin, &arrival_point, &minimum_speed, &ballistic_fraction, NULL, false, &aim_vector, &desired_velocity, &time, total_distance, NULL, NULL))
    {
        trajectory_found = true;
    }
    else if (projectile_aim_ballistic(minimum_speed + 0.1f, gravity_scale, &biped_origin, &arrival_point, NULL, NULL, NULL, false, &aim_vector, &desired_velocity, &time, total_distance, NULL, NULL))
    {
        trajectory_found = true;
    }

    if (trajectory_found)
    {
        if (aim_vector_ref != NULL)
        {
            *aim_vector_ref = aim_vector;
        }

        if (velocity_ref != NULL)
        {
            *velocity_ref = desired_velocity;
        }

        if (ticks_ref != NULL)
        {
            *ticks_ref = static_cast<short>(game_seconds_to_ticks_round(time));
        }
    }

    return trajectory_found;
}

bool leap_execute(long biped_index, c_biped_leap_state const * leap_state)
{
    vector3d final_velocity = leap_state->recent_velocity;
    vector3d local_velocity;
    vector3d local_angular_velocity;

    if (object_get_early_mover_local_space_velocity(biped_index, &local_velocity, &local_angular_velocity, false, true))
    {
        subtract_vectors3d(&final_velocity, &local_velocity, &final_velocity);
    }

    object_set_velocities(biped_index, &final_velocity, NULL);

    return true;
}

void biped_leap_render_debug(long biped_index)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    ::biped_definition const * biped_definition = static_cast<::biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->object.definition_index));
    c_biped_leap_state * leap_state = static_cast<c_biped_leap_state *>(object_header_block_get(biped_index, &biped->mover.motor_state));

    mover_render_debug_internal(biped_index);

    if (leap_state->valid_destination)
    {
        real_matrix4x3 starting_matrix = leap_state->world_starting_matrix;
        real_matrix4x3 ending_matrix = leap_state->world_destination_matrix;
        real_matrix4x3 flight_begin_matrix = starting_matrix;
        real_matrix4x3 flight_end_matrix = ending_matrix;

        float pill_radius = biped_definition->biped.physics.collision_radius;
        point_from_line3d(&starting_matrix.position, &starting_matrix.up, -pill_radius, &starting_matrix.position);
        point_from_line3d(&ending_matrix.position, &ending_matrix.up, -pill_radius, &ending_matrix.position);

        matrix3x3_rotation_from_quaternion(&starting_matrix.matrix3x3, &leap_state->world_space_starting_quaternion);
        matrix3x3_rotation_from_quaternion(&ending_matrix.matrix3x3, &leap_state->world_space_destination_quaternion);
        matrix3x3_rotation_from_quaternion(&flight_begin_matrix.matrix3x3, &leap_state->world_space_flight_start_quaternion);
        matrix3x3_rotation_from_quaternion(&flight_end_matrix.matrix3x3, &leap_state->world_space_flight_end_quaternion);

        render_debug_line(true, &flight_begin_matrix.position, &flight_end_matrix.position, global_real_argb_green);
        render_debug_matrix(true, &starting_matrix, 0.55f);
        render_debug_matrix(true, &ending_matrix, 0.55f);
        render_debug_matrix(true, &flight_begin_matrix, 0.55f);
        render_debug_matrix(true, &flight_end_matrix, 0.55f);

        real_matrix4x3 world_matrix;
        object_get_world_matrix(biped_index, &world_matrix);

        real_matrix4x3 offset_matrix;
        matrix4x3_from_orientation(&offset_matrix, &leap_state->object_space_leap_orientation);

        real_matrix4x3 current_leap_matrix;
        matrix4x3_multiply(&world_matrix, &offset_matrix, &current_leap_matrix);
        render_debug_matrix(true, &current_leap_matrix, 0.55f);

        real_point3d object_origin;
        object_get_origin(biped_index, &object_origin);

        char value_string[128];
        csnzprintf(
            value_string,
            sizeof(value_string),
            "flight= %3.02f|ndepart= %3.02f|ntwist= %3.02f|narrive= %3.02f",
            leap_state->flight_path_travel_ratio,
            leap_state->departure_rotation_scale,
            leap_state->flight_rotation_scale,
            leap_state->arrival_rotation_scale);
        render_debug_string_at_point(&object_origin, value_string, global_real_argb_green);
    }
}

/* ---------- private code */

#line 67 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\biped_leap_motor_program.cpp"
static void project_world_matrix_to_up_vector(vector3d const * up_vector, real_matrix4x3 const * world_matrix, real_matrix4x3 * ground_matrix)
{
    assert(up_vector);
    assert(world_matrix);
    assert(ground_matrix);

    ground_matrix->position = world_matrix->position;
    ground_matrix->scale = world_matrix->scale;

    real_vector3d_build_axes_from_vectors_using_up(&world_matrix->forward, up_vector, &ground_matrix->forward, &ground_matrix->left, &ground_matrix->up);
}

#line 213 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\biped_leap_motor_program.cpp"
static e_motor_result biped_leap_submit(long biped_index, c_motor_request_base const * request_base)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    c_motor_program_state * motor_state = static_cast<c_motor_program_state *>(object_header_block_get(biped_index, &biped->mover.motor_state));
    e_motor_result result = _motor_failed;
    c_motor_request_leap const * request = static_cast<c_motor_request_leap const *>(request_base->cast_to(_motor_task_leap));
#line 220
    assert(request);

    if (biped->object.havok_component_index != NONE
        && BIPED_LEAP_PHYSICS(biped)->get_mode() == c_character_physics_component::_mode_ground
        && motor_state->set_program(biped_index, _motor_program_biped_leap))
    {
        ::biped_definition const * biped_definition = static_cast<::biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->object.definition_index));
        c_biped_leap_state * leap_state = static_cast<c_biped_leap_state *>(object_header_block_get(biped_index, &biped->mover.motor_state));

        real_matrix4x3 world_starting_matrix;
        object_get_world_matrix(biped_index, &world_starting_matrix);

        real_matrix4x3 world_destination_matrix;
        {
            vector3d leap_vector;
            vector_from_points3d(&world_starting_matrix.position, &request->destination, &leap_vector);

            vector3d left_vector;
            cross_product3d(&request->destination_normal, &leap_vector, &left_vector);

            if (normalize3d(&left_vector) == 0.0f)
            {
                cross_product3d(&request->destination_normal, &world_starting_matrix.forward, &left_vector);

                if (normalize3d(&left_vector) == 0.0f)
                {
                    cross_product3d(&request->destination_normal, &world_starting_matrix.left, &left_vector);
                    normalize3d(&left_vector);
                }
            }

            vector3d forward_vector;
            cross_product3d(&left_vector, &request->destination_normal, &forward_vector);

            matrix4x3_from_point_and_vectors(&world_destination_matrix, &request->destination, &forward_vector, &request->destination_normal);
        }

        vector3d leap_heading;
        float leap_speed;

        leap_state->valid_destination = false;

        if (leap_build_trajectory(biped_index, &world_destination_matrix.position, &world_destination_matrix.up, NULL, &leap_heading, &leap_speed, NULL, NULL))
        {
            leap_state->valid_destination = true;
            leap_state->use_opposite_roll = false;

            float pill_radius = biped_definition->biped.physics.collision_radius;
            point_from_line3d(&world_starting_matrix.position, &world_starting_matrix.up, pill_radius, &world_starting_matrix.position);
            point_from_line3d(&world_destination_matrix.position, &world_destination_matrix.up, pill_radius, &world_destination_matrix.position);

            normalize3d(&leap_heading);
            scale_vector3d(&leap_heading, leap_speed, &leap_state->recent_velocity);

            vector3d direct_heading;
            vector_from_points3d(&world_starting_matrix.position, &world_destination_matrix.position, &direct_heading);
            normalize3d(&direct_heading);

            matrix3x3 flight_start_rotation;
            real_vector3d_build_axes_from_vectors(&direct_heading, &world_starting_matrix.up, &flight_start_rotation.forward, &flight_start_rotation.left, &flight_start_rotation.up);

            matrix3x3 flight_end_rotation;
            real_vector3d_build_axes_from_vectors(&direct_heading, &world_destination_matrix.forward, &flight_end_rotation.forward, &flight_end_rotation.left, &flight_end_rotation.up);

            float arrival_dot_destination = dot_product3d(&flight_end_rotation.up, &world_destination_matrix.up);
            if (arrival_dot_destination < -0.25f)
            {
                real_vector3d_build_axes_from_vectors(&direct_heading, &world_destination_matrix.up, &flight_end_rotation.forward, &flight_end_rotation.left, &flight_end_rotation.up);
                world_destination_matrix.matrix3x3 = flight_end_rotation;
                project_world_matrix_to_up_vector(&request->destination_normal, &world_destination_matrix, &world_destination_matrix);
            }

            leap_state->world_starting_matrix = world_starting_matrix;
            leap_state->world_destination_matrix = world_destination_matrix;

            matrix3x3_rotation_to_quaternion(&world_destination_matrix.matrix3x3, &leap_state->world_space_destination_quaternion);
            matrix3x3_rotation_to_quaternion(&world_starting_matrix.matrix3x3, &leap_state->world_space_starting_quaternion);
            matrix3x3_rotation_to_quaternion(&flight_start_rotation, &leap_state->world_space_flight_start_quaternion);
            matrix3x3_rotation_to_quaternion(&flight_end_rotation, &leap_state->world_space_flight_end_quaternion);

            real32_quaternion mid_leap_quaternion;
            quaternions_interpolate_and_normalize(&leap_state->world_space_flight_start_quaternion, &leap_state->world_space_flight_end_quaternion, 0.5f, &mid_leap_quaternion);

            matrix3x3 mid_leap_matrix;
            matrix3x3_rotation_from_quaternion(&mid_leap_matrix, &mid_leap_quaternion);

            float mid_leap_dot = dot_product3d(&mid_leap_matrix.up, global_up3d);
            if (mid_leap_dot < 0.0f)
            {
                float desired_roll = angle_between_vectors3d(&flight_start_rotation.up, &flight_end_rotation.up);
                if (desired_roll > k_half_circle * 0.8f)
                {
                    real32_quaternion mid_long_leap_quaternion;
                    quaternions_interpolate_long_and_normalize(&leap_state->world_space_flight_start_quaternion, &leap_state->world_space_flight_end_quaternion, 0.5f, &mid_long_leap_quaternion);

                    matrix3x3 mid_long_leap_matrix;
                    matrix3x3_rotation_from_quaternion(&mid_long_leap_matrix, &mid_long_leap_quaternion);

                    float mid_long_leap_dot = dot_product3d(&mid_long_leap_matrix.up, global_up3d);
                    if (mid_long_leap_dot > 0.0f)
                    {
                        leap_state->use_opposite_roll = true;
                    }
                }
            }

            leap_execute(biped_index, leap_state);

            result = _motor_immediate;
        }
        else
        {
            motor_state->set_program(biped_index, _motor_program_biped_airborne);
        }
    }

    return result;
}

static bool biped_leap_activate(long biped_index)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    c_biped_leap_state * leap_state = static_cast<c_biped_leap_state *>(object_header_block_get(biped_index, &biped->mover.motor_state));

    if (BIPED_LEAP_PHYSICS(biped)->get_mode() != c_character_physics_component::_mode_ground)
    {
        biped_enter_ground_physics(biped_index);
    }

    leap_state->valid_destination = false;
    leap_state->use_opposite_roll = false;
    leap_state->object_space_leap_orientation = *global_identity_orientation;

    return true;
}

#line 415 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\biped_leap_motor_program.cpp"
static float compute_biped_leap_completion_ratio(c_biped_leap_state const * leap_state, real_matrix4x3 const * object_world_matrix, float biped_radius)
{
    assert(leap_state);
    assert(object_world_matrix);

    float ratio = 0.0f;

    if (leap_state->valid_destination)
    {
        real_point3d starting_position = leap_state->world_starting_matrix.position;
        real_point3d end_pos = leap_state->world_destination_matrix.position;

        real_point3d current_pos;
        point_from_line3d(&object_world_matrix->position, &object_world_matrix->up, biped_radius, &current_pos);

        vector3d world_space_heading;
        vector_from_points3d(&starting_position, &end_pos, &world_space_heading);

        float world_distance = normalize3d(&world_space_heading);

        world_distance = MAX(k_real_epsilon * 2.0f, world_distance);

        vector3d world_space_traveled;
        vector_from_points3d(&starting_position, &current_pos, &world_space_traveled);

        float distance_traveled = dot_product3d(&world_space_heading, &world_space_traveled);

        ratio = PIN(distance_traveled / world_distance, 0.0f, 1.0f);
    }

    return ratio;
}

static bool leap_orientation_update(long biped_index)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    ::biped_definition const * biped_definition = static_cast<::biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->object.definition_index));
    c_biped_leap_state * leap_state = static_cast<c_biped_leap_state *>(object_header_block_get(biped_index, &biped->mover.motor_state));

    if (leap_state->valid_destination)
    {
        real_matrix4x3 object_world_matrix;
        object_get_world_matrix(biped_index, &object_world_matrix);

        float pill_radius = biped_definition->biped.physics.collision_radius;
        float flight_path_travel_ratio = compute_biped_leap_completion_ratio(leap_state, &object_world_matrix, pill_radius);
        float scaled_flight_ratio = PIN(flight_path_travel_ratio * g_leap_flight_path_scale, 0.0f, 1.0f);

        leap_state->flight_path_travel_ratio = scaled_flight_ratio;
        leap_state->flight_rotation_scale = 0.0f;
        leap_state->arrival_rotation_scale = 0.0f;
        leap_state->departure_rotation_scale = PIN(g_leap_departure_scale, 0.0f, 1.0f);

        if (scaled_flight_ratio > 0.0f)
        {
            float scaled_value = scaled_flight_ratio - 0.5f;
            scaled_value *= 2.0f;
            scaled_value = fabs(scaled_value);
            scaled_value = PIN(scaled_value, 0.0f, 1.0f);

            if (scaled_flight_ratio < 0.5f)
            {
                leap_state->arrival_rotation_scale = 0.0f;
                leap_state->departure_rotation_scale = pow(scaled_value, g_leap_departure_power);
                leap_state->departure_rotation_scale = PIN(leap_state->departure_rotation_scale * g_leap_departure_scale, 0.0f, 1.0f);
            }
            else
            {
                leap_state->departure_rotation_scale = 0.0f;
                leap_state->arrival_rotation_scale = pow(scaled_value, g_leap_arrival_power);
                leap_state->arrival_rotation_scale = PIN(leap_state->arrival_rotation_scale * g_leap_arrival_scale, 0.0f, 1.0f);
            }

            leap_state->flight_rotation_scale = pow(scaled_flight_ratio, g_leap_twist_power);
        }

        real32_quaternion desired_flight_quaternion = *global_identity_quaternion;

        if (g_leap_force_start_rotation)
        {
            desired_flight_quaternion = leap_state->world_space_starting_quaternion;
        }
        else if (g_leap_force_end_rotation)
        {
            desired_flight_quaternion = leap_state->world_space_destination_quaternion;
        }
        else if (g_leap_force_flight_start_rotation)
        {
            desired_flight_quaternion = leap_state->world_space_flight_start_quaternion;
        }
        else if (g_leap_force_flight_end_rotation)
        {
            desired_flight_quaternion = leap_state->world_space_flight_end_quaternion;
        }
        else
        {
            if (leap_state->use_opposite_roll)
            {
                quaternions_interpolate_long_and_normalize(&leap_state->world_space_flight_start_quaternion, &leap_state->world_space_flight_end_quaternion, leap_state->flight_rotation_scale, &desired_flight_quaternion);
            }
            else
            {
                quaternions_interpolate_and_normalize(&leap_state->world_space_flight_start_quaternion, &leap_state->world_space_flight_end_quaternion, leap_state->flight_rotation_scale, &desired_flight_quaternion);
            }

            if (leap_state->departure_rotation_scale > 0.0f)
            {
                quaternions_interpolate_and_normalize(&desired_flight_quaternion, &leap_state->world_space_starting_quaternion, leap_state->departure_rotation_scale, &desired_flight_quaternion);
            }

            if (leap_state->arrival_rotation_scale > 0.0f)
            {
                quaternions_interpolate_and_normalize(&desired_flight_quaternion, &leap_state->world_space_destination_quaternion, leap_state->arrival_rotation_scale, &desired_flight_quaternion);
            }
        }

        real_matrix4x3 inv_object_world_matrix;
        matrix4x3_inverse(&object_world_matrix, &inv_object_world_matrix);

        real_matrix4x3 offset_world_matrix;
        matrix3x3_rotation_from_quaternion(&offset_world_matrix.matrix3x3, &desired_flight_quaternion);
        point_from_line3d(&object_world_matrix.position, &object_world_matrix.up, pill_radius, &offset_world_matrix.position);
        offset_world_matrix.scale = object_world_matrix.scale;

        real_matrix4x3 delta_world_matrix;
        matrix4x3_multiply(&inv_object_world_matrix, &offset_world_matrix, &delta_world_matrix);
        matrix4x3_to_orientation(&delta_world_matrix, &leap_state->object_space_leap_orientation);
    }

    return true;
}

static void leap_animation_update(long biped_index, s_animation_control_data * animation_control)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    c_biped_leap_state * leap_state = static_cast<c_biped_leap_state *>(object_header_block_get(biped_index, &biped->mover.motor_state));

    if (leap_state->valid_destination)
    {
        real_matrix4x3 object_world_matrix;
        object_get_world_matrix(biped_index, &object_world_matrix);

        animation_control->mode_desired = _unit_base_seat_climb;
        animation_control->set_state_desired(_unit_state_airborne_open);
        animation_control->blend_state[0] = _unit_state_airborne_closed;
        animation_control->blend_state[1] = _unit_state_idle;

        float reach_weight = leap_state->flight_path_travel_ratio - 0.5f;
        reach_weight *= 2.0f;
        reach_weight = fabs(reach_weight);
        reach_weight = 1.0f - reach_weight;
        reach_weight = pow(reach_weight, g_leap_cannonball_power);
        reach_weight = PIN(reach_weight * g_leap_cannonball_scale, 0.0f, 1.0f);

        float leap_landing_weight = leap_state->flight_path_travel_ratio - 0.5f;
        leap_landing_weight *= 2.0f;
        leap_landing_weight = PIN(leap_landing_weight, 0.0f, 1.0f);
        leap_landing_weight = pow(leap_landing_weight, g_leap_idle_power);
        leap_landing_weight = PIN(leap_landing_weight * g_leap_idle_scale, 0.0f, 1.0f);

        animation_control->blend_weight[0] = reach_weight * (1.0f - leap_landing_weight);
        animation_control->blend_weight[1] = leap_landing_weight;

        ::biped_definition const * biped_definition = static_cast<::biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->object.definition_index));
        float pill_radius = biped_definition->biped.physics.collision_radius;

        real_point3d world_center;
        point_from_line3d(&object_world_matrix.position, &object_world_matrix.up, pill_radius, &world_center);

        real_matrix4x3 starting_matrix = leap_state->world_starting_matrix;
        real_matrix4x3 ending_matrix = leap_state->world_destination_matrix;

        point_from_line3d(&starting_matrix.position, &starting_matrix.up, -pill_radius, &starting_matrix.position);
        point_from_line3d(&ending_matrix.position, &ending_matrix.up, -pill_radius, &ending_matrix.position);

        vector3d reach_vector;
        if (leap_state->flight_path_travel_ratio < 0.5f)
        {
            vector_from_points3d(&world_center, &starting_matrix.position, &reach_vector);
        }
        else
        {
            vector_from_points3d(&world_center, &ending_matrix.position, &reach_vector);
        }

        float distance_to_landing = normalize3d(&reach_vector);

        float reach_limit_scale = 1.0f;
        if (pill_radius > k_real_epsilon)
        {
            reach_limit_scale = PIN(distance_to_landing, 0.0f, pill_radius);
            reach_limit_scale /= pill_radius;
        }

        BIPED_LEAP_UNIT_VIEW(biped)->desired_aiming_vector = reach_vector;
        BIPED_LEAP_UNIT_VIEW(biped)->aiming_vector = BIPED_LEAP_UNIT_VIEW(biped)->desired_aiming_vector;
        BIPED_LEAP_UNIT_VIEW(biped)->desired_looking_vector = reach_vector;
        BIPED_LEAP_UNIT_VIEW(biped)->looking_vector = BIPED_LEAP_UNIT_VIEW(biped)->desired_looking_vector;
        BIPED_LEAP_UNIT_VIEW(biped)->desired_facing_vector = biped->object.forward;

        float look_weight = leap_state->flight_path_travel_ratio - 0.5f;
        look_weight *= 2.0f;
        look_weight = fabs(look_weight);
        look_weight = pow(look_weight, g_leap_overlay_power);
        look_weight = PIN(look_weight * g_leap_overlay_scale * reach_limit_scale, 0.0f, 1.0f);

        c_animation_manager * animation_manager = static_cast<c_animation_manager *>(object_header_block_get(biped_index, &biped->object.animation));
        c_mixing_board_slider * aiming_slider = animation_manager->get_mixing_board_slider(_unit_slider_aim_screen);
        c_mixing_board_slider * weapon_slider = animation_manager->get_mixing_board_slider(_unit_slider_lower_weapon);

        weapon_slider->snap_to_target(_slider_target_off);
        aiming_slider->snap_to_position(look_weight);
    }
}

#line 671 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\biped_leap_motor_program.cpp"
static bool biped_leap_update(long object_index)
{
    static long profile_index = profiler_add_new_definition("biped_leap_update", 0, __FILE__, __LINE__);
    c_profile_instance profile_instance(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    s_animation_control_data animation_control_data;
    animation_control_data.set_defaults();

    long biped_index = object_index;
    object_datum const * biped = static_cast<object_datum const *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    bool awake = false;

    if (biped->object.havok_component_index != NONE && object_get_root_object(biped->object.parent_object_index) == NONE)
    {
        s_character_physics_update_input_datum physics_input;
        s_character_physics_update_output_datum physics_output;

        biped_verify(biped_index, "pre-orientation-update");
        leap_orientation_update(biped_index);
        biped_verify(biped_index, "post-orientation-update");

        if (motor_system_biped_physics_preupdate_moving(biped_index, &physics_input, &physics_output, false, biped_leap_in_airborne_state(biped_index), 0.0f, false, true))
        {
            leap_animation_update(biped_index, &animation_control_data);
            motor_system_biped_physics_postupdate_moving(biped_index, &physics_input, &physics_output, &animation_control_data.crouching);
        }
        awake = true;
    }

    s_animation_state_change_settings change_settings;
    s_state_changes_requested state_changes_found;

    motor_animation_build_state_change_settings_from_control_data(biped_index, &animation_control_data, &state_changes_found, &change_settings);
    change_settings.interpolation_time = (change_settings.interpolation_time > g_leap_interpolation_limit) ? g_leap_interpolation_limit : change_settings.interpolation_time;
    awake |= motor_program_execute_state_change_settings(biped_index, &change_settings, animation_control_data.state_is_urgent);

    return awake;
}

static void handle_leap_motor_program_exit(long biped_index, vector3d const * new_up_vector, float interpolation_time)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    c_biped_leap_state * leap_state = static_cast<c_biped_leap_state *>(object_header_block_get(biped_index, &biped->mover.motor_state));

    real_matrix4x3 world_matrix;
    object_get_world_matrix(biped_index, &world_matrix);

    real_orientation world_orientation;
    matrix4x3_to_orientation(&world_matrix, &world_orientation);
    orientations_multiply(&world_orientation, &leap_state->object_space_leap_orientation, &world_orientation);

    real_matrix4x3 leap_matrix;
    matrix4x3_from_orientation(&leap_matrix, &world_orientation);

    real_matrix4x3 new_world_matrix;
    project_world_matrix_to_up_vector(new_up_vector, &leap_matrix, &new_world_matrix);

    ::biped_definition const * biped_definition = static_cast<::biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->object.definition_index));
    float pill_radius = biped_definition->biped.physics.collision_radius;
    point_from_line3d(&world_matrix.position, &world_matrix.up, pill_radius, &new_world_matrix.position);
    point_from_line3d(&new_world_matrix.position, new_up_vector, -pill_radius, &new_world_matrix.position);

    real_orientation new_orientation;
    matrix4x3_to_orientation(&new_world_matrix, &new_orientation);

    real_orientation inv_new_orientation;
    orientation_inverse(&new_orientation, &inv_new_orientation);
    orientations_multiply(&inv_new_orientation, &world_orientation, &leap_state->object_space_leap_orientation);

    object_set_position(biped_index, &new_world_matrix.position, &new_world_matrix.forward, &new_world_matrix.up, NULL);

    BIPED_LEAP_UNIT_VIEW(biped)->desired_aiming_vector = biped->object.forward;
    BIPED_LEAP_UNIT_VIEW(biped)->aiming_vector = BIPED_LEAP_UNIT_VIEW(biped)->desired_aiming_vector;
    BIPED_LEAP_UNIT_VIEW(biped)->desired_looking_vector = biped->object.forward;
    BIPED_LEAP_UNIT_VIEW(biped)->looking_vector = BIPED_LEAP_UNIT_VIEW(biped)->desired_looking_vector;
    BIPED_LEAP_UNIT_VIEW(biped)->desired_facing_vector = biped->object.forward;

    object_reset_interpolation(biped_index);
    object_start_interpolation(biped_index, interpolation_time);

    leap_state->object_space_leap_orientation = *global_identity_orientation;
}

static e_motor_program biped_leap_move(long biped_index)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    c_biped_leap_state * leap_state = static_cast<c_biped_leap_state *>(object_header_block_get(biped_index, &biped->mover.motor_state));
    e_motor_program result = _motor_program_none;

    if (!leap_state->valid_destination)
    {
        handle_leap_motor_program_exit(biped_index, global_up3d, k_standard_interpolation_time);
        result = _motor_program_biped_airborne;
    }
    else
    {
        bool arrived = false;
        bool on_track = true;
        bool physics_valid = false;

        vector3d recent_velocity;
        object_get_velocities(biped_index, &recent_velocity, NULL);

        s_character_physics_move_output_datum physics_output;
        physics_valid = motor_system_biped_move(biped_index, true, false, false, true, &physics_output);

        real_matrix4x3 world_matrix;
        object_get_world_matrix(biped_index, &world_matrix);

        if (physics_valid)
        {
            ::biped_definition const * biped_definition = static_cast<::biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->object.definition_index));
            float pill_radius = biped_definition->biped.physics.collision_radius;
            float arrival_range = pill_radius * 2.0f;

            real_matrix4x3 offset_matrix;
            matrix4x3_from_orientation(&offset_matrix, &leap_state->object_space_leap_orientation);

            real_matrix4x3 current_leap_matrix;
            matrix4x3_multiply(&world_matrix, &offset_matrix, &current_leap_matrix);

            vector3d desired_heading;
            vector_from_points3d(&current_leap_matrix.position, &leap_state->world_destination_matrix.position, &desired_heading);

            float distance = normalize3d(&desired_heading);

            if (!TEST_BIT(physics_output.flags, s_character_physics_move_output_datum::_no_contact_with_ground_bit))
            {
                vector3d const * ground_normal = BIPED_LEAP_PHYSICS(biped)->get_mode_ground()->get_ground_plane();
                float biped_up_dot_contact_up = dot_product3d(&current_leap_matrix.up, ground_normal);

                if (distance < arrival_range && biped_up_dot_contact_up > 0.0f)
                {
                    arrived = true;
                }
                else
                {
                    on_track = false;
                }
            }

            if (!arrived && on_track)
            {
                float const max_dot_threshold = k_cosine45;
                float const min_dot_threshold = 0.26f;
                float angle_threshold = max_dot_threshold;

                vector3d current_heading = leap_state->recent_velocity;
                normalize3d(&current_heading);

                if (distance < arrival_range)
                {
                    angle_threshold = min_dot_threshold + (max_dot_threshold - min_dot_threshold) * (distance / arrival_range);
                }

                if (dot_product3d(&current_heading, &desired_heading) < angle_threshold)
                {
                    on_track = false;
                }
            }
        }

        if (!on_track || !physics_valid)
        {
            handle_leap_motor_program_exit(biped_index, global_up3d, k_standard_interpolation_time);
            result = _motor_program_biped_airborne;
        }
        else if (arrived)
        {
            if (biped->object.havok_component_index != NONE && BIPED_LEAP_PHYSICS(biped)->get_mode() == c_character_physics_component::_mode_ground)
            {
                object_set_velocities(biped_index, global_zero_vector3d, NULL);

                vector3d const * ground_normal = BIPED_LEAP_PHYSICS(biped)->get_mode_ground()->get_ground_plane();
                if (ground_normal->k > 0.71f)
                {
                    result = _motor_program_biped_ground;
                }
                else
                {
                    result = _motor_program_biped_climb;
                }
                handle_leap_motor_program_exit(biped_index, ground_normal, k_standard_interpolation_time / 2.0f);
            }
        }

        leap_state->recent_velocity = recent_velocity;
    }

    return result;
}

static bool biped_leap_in_airborne_state(long biped_index)
{
    (void)biped_index;

    return true;
}

static void leaping_biped_ground_plane_fix_transform_to_physics(long biped_index, real_matrix4x3 * world_matrix)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));

    if (biped->object.havok_component_index != NONE && BIPED_LEAP_PHYSICS(biped)->get_mode() == c_character_physics_component::_mode_ground)
    {
        ::biped_definition const * biped_definition = static_cast<::biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->object.definition_index));
        float pill_radius = biped_definition->biped.physics.collision_radius;

        project_world_matrix_to_up_vector(global_up3d, world_matrix, world_matrix);
        point_from_line3d(&world_matrix->position, &biped->object.up, pill_radius, &world_matrix->position);
        point_from_line3d(&world_matrix->position, global_up3d, -pill_radius, &world_matrix->position);
    }
}

static void leaping_biped_ground_plane_fix_transform_from_physics(long biped_index, real_matrix4x3 * world_matrix)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));

    if (biped->object.havok_component_index != NONE && BIPED_LEAP_PHYSICS(biped)->get_mode() == c_character_physics_component::_mode_ground)
    {
        ::biped_definition const * biped_definition = static_cast<::biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->object.definition_index));
        float pill_radius = biped_definition->biped.physics.collision_radius;

        project_world_matrix_to_up_vector(&biped->object.up, world_matrix, world_matrix);
        point_from_line3d(&world_matrix->position, global_up3d, pill_radius, &world_matrix->position);
        point_from_line3d(&world_matrix->position, &biped->object.up, -pill_radius, &world_matrix->position);
    }
}

static void leaping_preprocess_node_orientations(
    long biped_index,
    c_big_flags_typed_no_init<long, 256> const * node_mask,
    long node_orientation_count,
    real_orientation * node_orientations)
{
    object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));

    if (biped->object.havok_component_index != NONE && BIPED_LEAP_PHYSICS(biped)->get_mode() == c_character_physics_component::_mode_ground)
    {
        c_biped_leap_state * leap_state = static_cast<c_biped_leap_state *>(object_header_block_get(biped_index, &biped->mover.motor_state));

        if (node_orientation_count > 0 && (node_mask == NULL || node_mask->test(0)))
        {
            orientations_multiply(&leap_state->object_space_leap_orientation, node_orientations, node_orientations);
        }
    }
}
