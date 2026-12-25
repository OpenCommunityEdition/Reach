#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\boat_effects.cpp"

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\particle_emitter.h"
#include "omaha\effects\particle_emitter_boat_hull_shapes.h"
#include "omaha\effects\particle_system.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\boat_effects.h"
#include "omaha\physics\impacts.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_objects_static_lighting.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool debug_objects_vehicle_effects = false;
static s_particle_spawn_data g_particle_spawn_data;

/* ---------- public code */

void s_particle_spawn_data::reset(void)
{
    path_length_fraction = NONE;
    marker_name = k_string_id_invalid;
    interpolant = 0.0f;
    start_surface = NULL;
    end_surface = NULL;
}

bool s_particle_spawn_data::is_valid(void)
{
    return path_length_fraction != NONE && marker_name != k_string_id_invalid && start_surface != NULL && end_surface != NULL;
}

s_water_effects_state * water_effects_get(long object_index)
{
    s_water_effects_state * result = NULL;
    long water_impact_index = impacts_get_object_water_impact_index(object_index);

    if (water_impact_index != NONE)
    {
        result = DATUM_GET(g_impact_data, c_impact, water_impact_index)->get_water_effects()->get();
    }

    return result;
}

bool emitter_has_boat_effects(c_particle_emitter_definition const * definition)
{
    bool is_boat_hull_shape = definition->get_emission_shape() == _emission_shape_boat_hull;
    bool has_shape_tag = definition->m_custom_shape.index != NONE;

    return is_boat_hull_shape && has_shape_tag;
}

bool boat_effects_particle_spawn_has_begun(c_particle_emitter_definition const * definition, c_particle_system const * particle_system)
{
    long object_index = particle_system->get_object_index();

    if (object_try_and_get_and_verify_type(object_index, NONE) != NULL && definition->m_custom_shape.index != NONE)
    {
        g_particle_spawn_data.path_length_fraction = particle_system->real_internal_random_range(0.0f, 1.0f);

        s_particle_emitter_boat_hull_shape_data * hull_shape = s_particle_emitter_boat_hull_shape_data::get(definition->m_custom_shape.index);
        g_particle_spawn_data.distribution = static_cast<e_boat_hull_shape_distribution>(hull_shape->distribution);

        if (hull_shape->marker_groups.count > 0)
        {
            long marker_group_index = particle_system->internal_random() % hull_shape->marker_groups.count;
            s_particle_emitter_boat_hull_shape_data::s_marker_group * marker_group = hull_shape->get_marker_group(marker_group_index);

            g_particle_spawn_data.marker_name = marker_group->marker_name;
        }
        else
        {
            g_particle_spawn_data.marker_name = 0;
        }

        switch (g_particle_spawn_data.distribution)
        {
        case _boat_hull_shape_distribution_vertices:
            water_effects_compute_particle_location_from_path_length_fraction_vertices(
                object_index,
                g_particle_spawn_data.marker_name,
                &g_particle_spawn_data.interpolant,
                &g_particle_spawn_data.start_surface,
                &g_particle_spawn_data.end_surface);
            break;
        case _boat_hull_shape_distribution_midpoints:
            water_effects_compute_particle_location_from_path_length_fraction_midpoints(
                object_index,
                g_particle_spawn_data.marker_name,
                &g_particle_spawn_data.interpolant,
                &g_particle_spawn_data.start_surface,
                &g_particle_spawn_data.end_surface);
            break;
        default:
            assert_tag_debug_untracked_jul_11_2011(184, false);
            break;
        }
    }

    return g_particle_spawn_data.is_valid();
}

s_particle_emitter_boat_hull_shape_data * s_particle_emitter_boat_hull_shape_data::get(long definition_index)
{
    return static_cast<s_particle_emitter_boat_hull_shape_data *>(tag_get(PARTICLE_EMITTER_BOAT_HULL_SHAPE_TAG, definition_index));
}

s_particle_emitter_boat_hull_shape_data::s_marker_group * s_particle_emitter_boat_hull_shape_data::get_marker_group(long marker_group_index)
{
    return static_cast<s_marker_group *>(tag_block_get_element_with_size(&marker_groups, marker_group_index, sizeof(s_marker_group)));
}

void water_effects_compute_particle_location_from_path_length_fraction_vertices(long object_index, long marker_name, float * interpolant, s_water_effects_hull_surface_state const ** start_surface, s_water_effects_hull_surface_state const ** end_surface)
{
    s_water_effects_state const * state = water_effects_get(object_index);

    *interpolant = 0.0f;
    *start_surface = NULL;
    *end_surface = NULL;

    if (state != NULL)
    {
        float underwater_path_length = 0.0f;
        float total_path_length = 0.0f;
        float underwater_fraction = 0.0f;

        water_effects_compute_underwater_path_length_vertices(object_index, marker_name, &total_path_length, &underwater_path_length);

        if (total_path_length > 0.0f)
        {
            underwater_fraction = underwater_path_length / total_path_length;
        }

        if (underwater_path_length > 0.0f)
        {
            float distance_traveled = 0.0f;
            s_water_effects_hull_surface_state const * previous_marker = NULL;
            float particle_fraction = g_particle_spawn_data.path_length_fraction;
            long count = state->hull_surfaces.count();
            real_point3d root_origin;
            vector3d object_displacement;
            real_matrix4x3 object_matrix;

            object_get_origin_interpolated(object_get_ultimate_parent(object_index), &root_origin);
            vector_from_points3d(&root_origin, global_origin3d, &object_displacement);
            object_get_world_matrix_interpolated(object_index, &object_matrix);

            for (long index = 0; index < count; index++)
            {
                s_water_effects_hull_surface_state const * surface = &state->hull_surfaces[index];
                bool marker_matches = surface->marker_name == marker_name;
                bool intersects_water = surface->submerged_fraction > 0.0f && surface->submerged_fraction < 1.0f;

                if (marker_matches && intersects_water)
                {
                    if (previous_marker != NULL)
                    {
                        float marker_distance = distance3d(&surface->position, &previous_marker->position);
                        float segment_start_fraction = distance_traveled / underwater_path_length;

                        if (segment_start_fraction <= particle_fraction && (distance_traveled + marker_distance) / underwater_path_length >= particle_fraction)
                        {
                            assert_tag_debug_untracked_jul_11_2011(355, marker_distance>0.0f);

                            *interpolant = (particle_fraction - segment_start_fraction) * (underwater_path_length / marker_distance);
                            *start_surface = previous_marker;
                            *end_surface = surface;
                            break;
                        }

                        distance_traveled += marker_distance;
                    }

                    previous_marker = surface;
                }
            }
        }
    }
}

void water_effects_compute_underwater_path_length_vertices(long object_index, long marker_name, float * total_path_length, float * underwater_path_length)
{
    *total_path_length = 0.0f;
    *underwater_path_length = 0.0f;

    s_water_effects_state const * state = water_effects_get(object_index);

    if (state != NULL)
    {
        long surface_count = state->hull_surfaces.count();
        s_water_effects_hull_surface_state const * last_surface = NULL;
        s_water_effects_hull_surface_state const * last_underwater_surface = NULL;
        s_water_effects_hull_surface_state const * surface = NULL;

        for (long index = 0; index < surface_count; index++)
        {
            surface = &state->hull_surfaces[index];

            if (surface->marker_name == marker_name)
            {
                if (last_surface != NULL)
                {
                    *total_path_length += distance3d(&surface->position, &last_surface->position);
                }

                if (surface->submerged_fraction > 0.0f && surface->submerged_fraction < 1.0f)
                {
                    if (last_underwater_surface != NULL)
                    {
                        *underwater_path_length += distance3d(&surface->position, &last_underwater_surface->position);

                        if (debug_objects && debug_objects_vehicle_effects)
                        {
                            render_debug_line(false, &surface->position, &last_underwater_surface->position, global_real_argb_grey);
                        }
                    }

                    if (debug_objects && debug_objects_vehicle_effects)
                    {
                        render_debug_point(false, &surface->position, 0.05f, global_real_argb_red);
                    }

                    last_underwater_surface = surface;
                }

                last_surface = surface;
            }
        }
    }
}

void water_effects_compute_particle_location_from_path_length_fraction_midpoints(long object_index, long marker_name, float * interpolant, s_water_effects_hull_surface_state const ** start_surface, s_water_effects_hull_surface_state const ** end_surface)
{
    s_water_effects_state const * state = water_effects_get(object_index);

    *interpolant = 0.0f;
    *start_surface = NULL;
    *end_surface = NULL;

    if (state != NULL)
    {
        float total_path_length = 0.0f;
        float underwater_path_length = 0.0f;
        float underwater_fraction = 0.0f;

        water_effects_compute_underwater_path_length_midpoints(object_index, marker_name, &total_path_length, &underwater_path_length);

        if (total_path_length > 0.0f)
        {
            underwater_fraction = underwater_path_length / total_path_length;
        }

        if (underwater_path_length > 0.0f)
        {
            float distance_traveled = 0.0f;
            float particle_fraction = g_particle_spawn_data.path_length_fraction;
            long count = state->hull_surfaces.count();
            real_point3d root_origin;
            vector3d object_displacement;
            real_matrix4x3 object_matrix;

            object_get_origin_interpolated(object_get_ultimate_parent(object_index), &root_origin);
            vector_from_points3d(&root_origin, global_origin3d, &object_displacement);
            object_get_world_matrix_interpolated(object_index, &object_matrix);

            for (long index = 0; index < count; index++)
            {
                s_water_effects_hull_surface_state const * hull_surface = &state->hull_surfaces[index];
                bool marker_matches = hull_surface->marker_name == g_particle_spawn_data.marker_name;
                bool intersects_water = hull_surface->submerged_fraction > 0.0f && hull_surface->submerged_fraction < 1.0f;

                if (marker_matches && intersects_water)
                {
                    float marker_distance = 2.0f * hull_surface->radius;
                    float segment_start_fraction = distance_traveled / underwater_path_length;

                    if (segment_start_fraction <= particle_fraction && (distance_traveled + marker_distance) / underwater_path_length >= particle_fraction)
                    {
                        assert_tag_debug_untracked_jul_11_2011(431, marker_distance>0.0f);

                        *interpolant = (particle_fraction - segment_start_fraction) * (underwater_path_length / marker_distance);
                        *start_surface = hull_surface;
                        *end_surface = hull_surface;
                        break;
                    }

                    distance_traveled += marker_distance;
                }
            }
        }
    }
}

void water_effects_compute_underwater_path_length_midpoints(long object_index, long marker_name, float * total_path_length, float * underwater_path_length)
{
    *total_path_length = 0.0f;
    *underwater_path_length = 0.0f;

    s_water_effects_state const * state = water_effects_get(object_index);

    if (state != NULL)
    {
        for (long index = 0; index < state->hull_surfaces.count(); index++)
        {
            s_water_effects_hull_surface_state const * surface = &state->hull_surfaces[index];

            if (surface->marker_name == g_particle_spawn_data.marker_name)
            {
                float marker_distance = 2.0f * surface->radius;

                *total_path_length += marker_distance;

                if (surface->submerged_fraction > 0.0f && surface->submerged_fraction < 1.0f)
                {
                    *underwater_path_length += marker_distance;

                    if (debug_objects && debug_objects_vehicle_effects)
                    {
                        vector3d tangent;

                        cross_product3d(&surface->up, &surface->normal, &tangent);

                        if (normalize3d(&tangent) != 0.0f)
                        {
                            render_debug_vector(false, &surface->position, &tangent, surface->radius, global_real_argb_green);
                            render_debug_vector(false, &surface->position, &tangent, -surface->radius, global_real_argb_green);
                        }
                    }
                }
            }
        }
    }
}

bool boat_effects_boat_hull_compute_particle_position_and_velocity(long object_index, float angle, real_point3d * position, vector3d * velocity)
{
    bool result = false;

    if (g_particle_spawn_data.is_valid())
    {
        vector3d normal;
        vector3d right;
        vector3d direction;
        vector3d rotated_direction;

        switch (g_particle_spawn_data.distribution)
        {
        case _boat_hull_shape_distribution_vertices:
            {
                vector3d edge;

                vector_from_points3d(&g_particle_spawn_data.start_surface->position, &g_particle_spawn_data.end_surface->position, &edge);
                point_from_line3d(&g_particle_spawn_data.start_surface->position, &edge, g_particle_spawn_data.interpolant, position);
            }
            break;
        case _boat_hull_shape_distribution_midpoints:
            {
                s_water_effects_hull_surface_state const * surface = g_particle_spawn_data.end_surface;
                vector3d axis;

                cross_product3d(&surface->up, &surface->normal, &axis);

                if (normalize3d(&axis) != 0.0f)
                {
                    point_from_line3d(&surface->position, &axis, surface->radius - g_particle_spawn_data.interpolant * 2.0f * surface->radius, position);
                }
                else
                {
                    *position = surface->position;
                }
            }
            break;
        default:
            assert_tag_debug_untracked_jul_11_2011(544, false);
            break;
        }

        vectors_interpolate(&g_particle_spawn_data.start_surface->normal, &g_particle_spawn_data.end_surface->normal, g_particle_spawn_data.interpolant, &normal);
        cross_product3d(&normal, global_up3d, &right);
        cross_product3d(global_up3d, &right, &direction);
        rotated_direction = direction;
        rotate_vector_about_axis(&rotated_direction, &right, sine(angle), cosine(angle));
        normalize3d(&rotated_direction);
        *velocity = rotated_direction;

        if (debug_objects && debug_objects_vehicle_effects)
        {
            render_debug_point(false, position, 0.05f, global_real_argb_yellow);
            render_debug_vector(false, position, velocity, 0.5f, global_real_argb_white);
        }

        {
            real_matrix4x3 const * node_matrix = object_get_node_matrix(object_index, 0);
            real_matrix4x3 uninterpolated_matrix;

            object_get_uninterpolated_version_of_node_or_marker_transform(object_index, node_matrix, &uninterpolated_matrix);
            position->x -= uninterpolated_matrix.position.x;
            position->y -= uninterpolated_matrix.position.y;
            position->z -= uninterpolated_matrix.position.z;
        }

        result = true;
    }

    g_particle_spawn_data.reset();

    return result;
}

float boat_effects_get_particle_simulation_value(t_particle_state_channel channel)
{
    float value = 0.0f;

    switch (channel)
    {
    case _particle_state_channel_boat_hull_water_flux:
        value = boat_effects_boat_hull_compute_particle_water_flux_interpolant();
        break;
    case _particle_state_channel_boat_hull_speed:
        value = boat_effects_boat_hull_compute_particle_speed();
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(611, "unreachable");
        break;
    }

    return value;
}

float boat_effects_boat_hull_compute_particle_water_flux_interpolant(void)
{
    float water_flux = 0.0f;

    if (g_particle_spawn_data.is_valid())
    {
        float flux0 = g_particle_spawn_data.start_surface->water_flux;
        float flux1 = g_particle_spawn_data.end_surface->water_flux;

        water_flux = flux0 + (flux1 - flux0) * g_particle_spawn_data.interpolant;
    }

    return water_flux;
}

float boat_effects_boat_hull_compute_particle_speed(void)
{
    float speed = 0.0f;

    if (g_particle_spawn_data.is_valid())
    {
        vector3d normal;
        vector3d right;
        vector3d direction;
        vector3d flow_velocity;

        vectors_interpolate(&g_particle_spawn_data.start_surface->normal, &g_particle_spawn_data.end_surface->normal, g_particle_spawn_data.interpolant, &normal);
        cross_product3d(&normal, global_up3d, &right);
        cross_product3d(global_up3d, &right, &direction);
        vectors_interpolate(&g_particle_spawn_data.start_surface->velocity, &g_particle_spawn_data.end_surface->velocity, g_particle_spawn_data.interpolant, &flow_velocity);
        speed = dot_product3d(&flow_velocity, &direction);
    }

    return speed;
}

void boat_effects_get_particle_simulation_values(float * values)
{
    assert_tag_debug_untracked_jul_11_2011(620, values);

    values[_particle_state_channel_boat_hull_water_flux] = boat_effects_boat_hull_compute_particle_water_flux_interpolant();
    values[_particle_state_channel_boat_hull_speed] = boat_effects_boat_hull_compute_particle_speed();
}

/* ---------- private code */

s_particle_spawn_data::s_particle_spawn_data(void)
{
    reset();
}
