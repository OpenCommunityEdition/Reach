/* ---------- headers */

#include "omaha\visibility\visibility_projections_and_volumes.h"

#include <math.h>
#include <string.h>
#include <xtl.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\math\convex_hulls.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\math\xboxmath_collision.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\render_debug.h"
#include "omaha\structures\structures.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\visibility\\visibility_projections_and_volumes.cpp"

/* ---------- constants */

static long const k_edges_per_cube_count = 12;
static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

/* ---------- public code */

bool visibility_volume_build(visibility_projection const * projection, long projection_index, real_rectangle2d const * frustum_bounds, visibility_volume * volume)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(36, projection);
    assert_tag_debug_untracked_jul_11_2011(37, frustum_bounds);
    assert_tag_debug_untracked_jul_11_2011(38, volume);

    if ((frustum_bounds->x0 < frustum_bounds->x1) && (frustum_bounds->y0 < frustum_bounds->y1))
    {
        volume->frustum_bounds = *frustum_bounds;
        volume->projection_index = static_cast<short>(projection_index);
        assert_tag_debug_untracked_jul_11_2011(44, volume->frustum_bounds.x0<volume->frustum_bounds.x1);
        assert_tag_debug_untracked_jul_11_2011(45, volume->frustum_bounds.y0<volume->frustum_bounds.y1);

        assert_tag_debug_untracked_jul_11_2011(47, projection->far_bounded_flag);

        vassert_tag_debug_untracked_jul_11_2011(50,
            valid_real_vector3d_right_handed_axes3(&projection->basis_to_world.basis[_x], &projection->basis_to_world.basis[_y], &projection->basis_to_world.basis[_z]),
            c_string_builder("%s, %s, %s: assert_valid_real_vector3d_right_handed_axes3(%f, %f, %f / %f, %f, %f / %f, %f, %f)",
                "&projection->basis_to_world.basis[_x]",
                "&projection->basis_to_world.basis[_y]",
                "&projection->basis_to_world.basis[_z]",
                (&projection->basis_to_world.basis[_x])->i, (&projection->basis_to_world.basis[_x])->j, (&projection->basis_to_world.basis[_x])->k,
                (&projection->basis_to_world.basis[_z])->i, (&projection->basis_to_world.basis[_z])->j, (&projection->basis_to_world.basis[_z])->k,
                (&projection->basis_to_world.basis[_y])->i, (&projection->basis_to_world.basis[_y])->j, (&projection->basis_to_world.basis[_y])->k));

        vassert_tag_debug_untracked_jul_11_2011(51,
            valid_real_point3d(&projection->basis_to_world.position),
            c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)",
                "&projection->basis_to_world.position",
                (&projection->basis_to_world.position)->x, (&projection->basis_to_world.position)->y, (&projection->basis_to_world.position)->z));

        assert_tag_debug_untracked_jul_11_2011(52, projection->basis_to_world.scale == 1.0f);

        {
            real_rectangle2d far_bounds;

            real_rectangle2d_scale_about_origin(&volume->frustum_bounds, projection->far_distance, &far_bounds);

            set_real_point3d(&volume->world_vertices[1], far_bounds.x0, far_bounds.y0, -projection->far_distance);
            set_real_point3d(&volume->world_vertices[3], far_bounds.x1, far_bounds.y0, -projection->far_distance);
            set_real_point3d(&volume->world_vertices[0], far_bounds.x0, far_bounds.y1, -projection->far_distance);
            set_real_point3d(&volume->world_vertices[2], far_bounds.x1, far_bounds.y1, -projection->far_distance);
        }

        matrix4x3_transform_points(&projection->basis_to_world, 4, volume->world_vertices, volume->world_vertices);
        volume->world_vertices[4] = projection->basis_to_world.position;

        volume->world_bounds = *global_null_rectangle3d;
        real_rectangle3d_enclose_points(&volume->world_bounds, static_cast<long>(NUMBEROF(volume->world_vertices)), volume->world_vertices);

        set_real_vector3d(&volume->world_planes[0].n, -1.0f, 0.0f, -volume->frustum_bounds.x0);
        normalize3d(&volume->world_planes[0].n);
        volume->world_planes[0].d = 0.0f;
        matrix4x3_transform_plane(&projection->basis_to_world, &volume->world_planes[0], &volume->world_planes[0]);

        set_real_vector3d(&volume->world_planes[1].n, 1.0f, 0.0f, volume->frustum_bounds.x1);
        normalize3d(&volume->world_planes[1].n);
        volume->world_planes[1].d = 0.0f;
        matrix4x3_transform_plane(&projection->basis_to_world, &volume->world_planes[1], &volume->world_planes[1]);

        set_real_vector3d(&volume->world_planes[2].n, 0.0f, -1.0f, -volume->frustum_bounds.y0);
        normalize3d(&volume->world_planes[2].n);
        volume->world_planes[2].d = 0.0f;
        matrix4x3_transform_plane(&projection->basis_to_world, &volume->world_planes[2], &volume->world_planes[2]);

        set_real_vector3d(&volume->world_planes[3].n, 0.0f, 1.0f, volume->frustum_bounds.y1);
        normalize3d(&volume->world_planes[3].n);
        volume->world_planes[3].d = 0.0f;
        matrix4x3_transform_plane(&projection->basis_to_world, &volume->world_planes[3], &volume->world_planes[3]);

        if (projection->near_bounded_flag)
        {
            plane3d_negate(&projection->near_plane, &volume->world_planes[4]);
        }
        else
        {
            set_real_vector3d(&volume->world_planes[4].n, 0.0f, 0.0f, 1.0f);
            volume->world_planes[4].d = 0.0f;
            matrix4x3_transform_plane(&projection->basis_to_world, &volume->world_planes[4], &volume->world_planes[4]);
        }

        set_real_vector3d(&volume->world_planes[5].n, 0.0f, 0.0f, -1.0f);
        volume->world_planes[5].d = projection->far_distance;
        matrix4x3_transform_plane(&projection->basis_to_world, &volume->world_planes[5], &volume->world_planes[5]);

        vector_from_points3d(&volume->world_vertices[4], &volume->world_vertices[0], &volume->world_edge_vectors[0]);
        vector_from_points3d(&volume->world_vertices[4], &volume->world_vertices[1], &volume->world_edge_vectors[1]);
        vector_from_points3d(&volume->world_vertices[4], &volume->world_vertices[2], &volume->world_edge_vectors[2]);
        vector_from_points3d(&volume->world_vertices[4], &volume->world_vertices[3], &volume->world_edge_vectors[3]);

        {
            real_vector3d point_on_plane;
            for (long plane_index = 0; plane_index < static_cast<long>(NUMBEROF(volume->world_planes)); plane_index++)
            {
                scale_vector3d(&volume->world_planes[plane_index].n, volume->world_planes[plane_index].d, &point_on_plane);

                volume->vector_planes[plane_index] = XMVectorSet(
                    volume->world_planes[plane_index].n.i,
                    volume->world_planes[plane_index].n.j,
                    volume->world_planes[plane_index].n.k,
                    -dot_product3d(&point_on_plane, &volume->world_planes[plane_index].n));
            }
        }

        {
            char const * error_reason = NULL;
            if (fabs(plane3d_distance_to_point(&volume->world_planes[0], &volume->world_vertices[1]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[2], &volume->world_vertices[1]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[5], &volume->world_vertices[1]) - 0.0f) >= 0.01f)
            {
                error_reason = "_pyramid_bottom_left world-vertex off planes";
            }
            if (fabs(plane3d_distance_to_point(&volume->world_planes[1], &volume->world_vertices[3]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[2], &volume->world_vertices[3]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[5], &volume->world_vertices[3]) - 0.0f) >= 0.01f)
            {
                error_reason = "_pyramid_bottom_right world-vertex off planes";
            }
            if (fabs(plane3d_distance_to_point(&volume->world_planes[0], &volume->world_vertices[0]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[3], &volume->world_vertices[0]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[5], &volume->world_vertices[0]) - 0.0f) >= 0.01f)
            {
                error_reason = "_pyramid_top_left world-vertex off planes";
            }
            if (fabs(plane3d_distance_to_point(&volume->world_planes[1], &volume->world_vertices[2]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[3], &volume->world_vertices[2]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[5], &volume->world_vertices[2]) - 0.0f) >= 0.01f)
            {
                error_reason = "_pyramid_top_right world-vertex off planes";
            }
            if (fabs(plane3d_distance_to_point(&volume->world_planes[0], &volume->world_vertices[4]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[1], &volume->world_vertices[4]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[2], &volume->world_vertices[4]) - 0.0f) >= 0.01f ||
                fabs(plane3d_distance_to_point(&volume->world_planes[3], &volume->world_vertices[4]) - 0.0f) >= 0.01f)
            {
                error_reason = "_pyramid_tip world-vertex off planes";
            }

            static bool warn = true;
            if (warn && error_reason != NULL)
            {
                generate_event(_event_warning, "visibility_volume_build: geometry error (%s)", error_reason);
                warn = false;
            }
        }

        success = true;
    }

    return success;
}

bool visibility_volumes_intersect(visibility_projection const * light_projection, visibility_volume const * light_volume, visibility_projection const * camera_projection, visibility_volume const * camera_volume, visibility_volume_intersection * output_intersection, bool create_convex_hull)
{
    bool volumes_intersect = false;
    real_point3d points[8];
    long point_count;
    long const k_pyramid_edge_table[8][2] = { { 0, 1 }, { 1, 3 }, { 3, 2 }, { 2, 0 }, { 4, 0 }, { 4, 1 }, { 4, 2 }, { 4, 3 } };
    long edge_count;
    long const k_frustum_edge_table[k_edges_per_cube_count][2] = { { 0, 1 }, { 1, 3 }, { 3, 2 }, { 2, 0 }, { 4, 5 }, { 5, 7 }, { 7, 6 }, { 6, 4 }, { 4, 0 }, { 5, 1 }, { 6, 2 }, { 7, 3 } };
    long const (*edge_table)[2];

    if (camera_volume->plane_index != NONE)
    {
        structure_bsp const * structure = global_structure_bsp_get(camera_volume->plane_bsp_index);
        real_plane3d const * plane = c_collision_bsp_reference(structure).get_bsp3d_reference().get_plane(camera_volume->plane_index);
        long point_index;

        for (point_index = 0; point_index < static_cast<long>(NUMBEROF(camera_volume->world_edge_vectors)); point_index++)
        {
            float intersection_distance = 0.0f;

            vector_intersect_plane3d(&camera_volume->world_vertices[4], &camera_volume->world_edge_vectors[point_index], plane, &intersection_distance);

            points[point_index] = camera_volume->world_vertices[point_index];
            point_from_line3d(&camera_volume->world_vertices[4], &camera_volume->world_edge_vectors[point_index], intersection_distance, &points[point_index + 4]);
        }

        point_count = static_cast<long>(NUMBEROF(points));
        edge_count = k_edges_per_cube_count;
        edge_table = k_frustum_edge_table;
    }
    else
    {
        memcpy(points, camera_volume->world_vertices, sizeof(camera_volume->world_vertices));
        point_count = static_cast<long>(NUMBEROF(camera_volume->world_vertices));
        edge_count = static_cast<long>(NUMBEROF(k_pyramid_edge_table));
        edge_table = k_pyramid_edge_table;
    }

    {
        long const MAXIMUM_CLIPPED_POINTS = 24;
        long input_edge_points_count = 0;
        long edge_index;
        real_point3d input_edge_points[MAXIMUM_CLIPPED_POINTS];
        real_point3d output_projected_clipped_points[MAXIMUM_CLIPPED_POINTS];
        real_rectangle3d projected_volume_bounds;
        float near_plane_offset = MAX(0.0000152588f, light_volume->portal_nearest_z);
        short output_projected_clipped_point_count;

        projected_volume_bounds = *global_null_rectangle3d;

        assert_tag_debug_untracked_jul_11_2011(285, edge_count <= k_edges_per_cube_count);
        for (edge_index = 0; edge_index < edge_count; edge_index++)
        {
            long const * edge = edge_table[edge_index];

            assert_tag_debug_untracked_jul_11_2011(291, input_edge_points_count <= MAXIMUM_CLIPPED_POINTS-2);
            assert_tag_debug_untracked_jul_11_2011(293, VALID_INDEX(edge[0], NUMBEROF(points)));
            assert_tag_debug_untracked_jul_11_2011(294, VALID_INDEX(edge[1], NUMBEROF(points)));
            input_edge_points[input_edge_points_count] = points[edge[0]];
            input_edge_points_count++;
            input_edge_points[input_edge_points_count] = points[edge[1]];
            input_edge_points_count++;
        }

        visibility_project_connected_points_clipped(light_projection, near_plane_offset, input_edge_points, input_edge_points_count, output_projected_clipped_points, &output_projected_clipped_point_count, MAXIMUM_CLIPPED_POINTS, &projected_volume_bounds, true, true, false);

        output_intersection->intersection_bounds = *global_null_rectangle3d;
        output_intersection->lit_bounds = *global_null_rectangle3d;
        output_intersection->projected_points_convex_hull_count = 0;
        if (output_projected_clipped_point_count >= 4 && real_rectangle2d_compute_intersection(reinterpret_cast<real_rectangle2d const *>(&projected_volume_bounds), &light_volume->frustum_bounds, reinterpret_cast<real_rectangle2d *>(&output_intersection->intersection_bounds)))
        {
            volumes_intersect = true;

            assert_tag_debug_untracked_jul_11_2011(312, projected_volume_bounds.z0 <= projected_volume_bounds.z1);
            if (create_convex_hull)
            {
                output_intersection->projected_points_convex_hull_count = static_cast<short>(convex_hull2d_create_from_points3d(output_projected_clipped_point_count, output_projected_clipped_points, output_intersection->project_points_convex_hull));
            }

            output_intersection->intersection_bounds.z0 = projected_volume_bounds.z0;
            output_intersection->intersection_bounds.z1 = projected_volume_bounds.z1;
        }
    }

    return volumes_intersect;
}

bool visibility_region_test_sphere(s_visibility_region const * region, long region_cluster_index, real_point3d const * bounding_center, float bounding_radius, bool * fully_contained)
{
    visibility_cluster const * cluster = visibility_region_get_cluster(region, region_cluster_index);
    bool intersection = false;
    bool local_fully_contained = false;

    assert_tag_debug_untracked_jul_11_2011(350, VALID_COUNT(region->projection_count, NUMBEROF(cluster->volume_counts)));

    long projection_index;
    long cluster_volume_index;
    for (projection_index = 0; projection_index < region->projection_count; projection_index++)
    {
        for (cluster_volume_index = 0; cluster_volume_index < cluster->volume_counts[projection_index] && !local_fully_contained; cluster_volume_index++)
        {
            visibility_volume const * volume = visibility_region_get_cluster_volume(region, cluster, projection_index, cluster_volume_index);
            long intersection_test = visibility_volume_test_sphere(volume, bounding_center, bounding_radius);

            intersection |= intersection_test != 0;
            local_fully_contained |= intersection_test == 2;
        }
    }

    *fully_contained = local_fully_contained;
    return intersection;
}

bool visibility_region_test_box(s_visibility_region const * region, long region_cluster_index, real_rectangle3d const * bounding_box, bool test_frustum_against_cube)
{
    visibility_cluster const * cluster = visibility_region_get_cluster(region, region_cluster_index);
    bool intersection = false;

    assert_tag_debug_untracked_jul_11_2011(380, VALID_COUNT(region->projection_count, NUMBEROF(cluster->volume_counts)));

    long cluster_volume_index;
    long projection_index;
    for (projection_index = 0; projection_index < region->projection_count; projection_index++)
    {
        for (cluster_volume_index = 0; cluster_volume_index < cluster->volume_counts[projection_index]; cluster_volume_index++)
        {
            visibility_volume const * volume = visibility_region_get_cluster_volume(region, cluster, projection_index, cluster_volume_index);

            if (visibility_volume_test_box(volume, bounding_box, test_frustum_against_cube) != 0)
            {
                intersection = true;
                break;
            }
        }
    }

    return intersection;
}

bool visibility_project_sphere(visibility_projection const * projection, real_point3d const * center, float radius, real_rectangle3d * projected_bounds)
{
    real_point3d basis_space_center;
    bool projection_valid = true;
    float const k_max_bounds = 10000.0f;

    assert_tag_debug_untracked_jul_11_2011(408, projection);
    assert_tag_debug_untracked_jul_11_2011(409, center);
    assert_tag_debug_untracked_jul_11_2011(410, projected_bounds);

    matrix4x3_transform_point(&projection->world_to_basis, center, &basis_space_center);

    if (basis_space_center.z > radius)
    {
        projection_valid = false;
    }
    else
    {
        long dimension_index;
        real_rectangle3d sphere_bound;

        for (dimension_index = 0; dimension_index < 2; dimension_index++)
        {
            float dist_2d = sqrt((basis_space_center.n[dimension_index]) * (basis_space_center.n[dimension_index]) + (basis_space_center.z) * (basis_space_center.z));

            if (dist_2d <= radius)
            {
                sphere_bound.m[dimension_index][0] = -k_max_bounds;
                sphere_bound.m[dimension_index][1] = k_max_bounds;
            }
            else
            {
                float center_angle;
                float half_angle;
                half_angle = asin(radius / dist_2d);
                center_angle = atan2(basis_space_center.n[dimension_index], -basis_space_center.z);

                if (center_angle - half_angle < -k_half_pi)
                {
                    sphere_bound.m[dimension_index][0] = -k_max_bounds;
                }
                else
                {
                    sphere_bound.m[dimension_index][0] = tan(center_angle - half_angle);
                }

                if (center_angle + half_angle > k_half_pi)
                {
                    sphere_bound.m[dimension_index][1] = k_max_bounds;
                }
                else
                {
                    sphere_bound.m[dimension_index][1] = tan(center_angle + half_angle);
                }
            }
        }

        sphere_bound.z0 = MIN(-0.0000152588f, basis_space_center.z - radius);
        sphere_bound.z1 = MIN(-0.0000152588f, basis_space_center.z + radius);

        *projected_bounds = sphere_bound;
    }

    return projection_valid;
}

bool visibility_project_box(visibility_projection const * projection, real_rectangle3d const * bound, real_rectangle3d * projected_bounds)
{
    real_point3d worldspace_points[8];
    long corner_index;
    bool all_behind = true;

    assert_tag_debug_untracked_jul_11_2011(482, projection);
    assert_tag_debug_untracked_jul_11_2011(483, bound);
    assert_tag_debug_untracked_jul_11_2011(484, projected_bounds);

    *projected_bounds = *global_null_rectangle3d;
    rectangle3d_build_vertices(bound, static_cast<long>(NUMBEROF(worldspace_points)), worldspace_points);

    for (corner_index = 0; corner_index < static_cast<long>(NUMBEROF(worldspace_points)); corner_index++)
    {
        real_point3d transformed_point;
        float safe_z;
        real_point3d projected_point;

        matrix4x3_transform_point(&projection->world_to_basis, &worldspace_points[corner_index], &transformed_point);

        if (transformed_point.z < -0.0000152588f)
        {
            all_behind = false;
        }
        safe_z = MIN(transformed_point.z, -0.0000152588f);

        projected_point.x = -transformed_point.x / safe_z;
        projected_point.y = -transformed_point.y / safe_z;
        projected_point.z = transformed_point.z;

        real_rectangle3d_enclose_point(projected_bounds, &projected_point);
    }

    return !all_behind;
}

bool visibility_project_connected_points_clipped(visibility_projection const * projection, float const k_near_plane_offset, real_point3d const * k_world_volume_points, long const k_world_volume_points_count, real_point3d * clipped_projected_point_cloud_out, short * clipped_projected_point_cloud_out_count, long const k_max_clipped_points_out, real_rectangle3d * projected_bounds, bool clip_near_plane, bool clip_far_plane, bool clip_output_points_to_projection)
{
    long const k_max_point_cloud_count = 32;
    long const k_max_edge_count = 16;
    real_plane3d projection_near_plane;
    real_point3d working_world_point_cloud[k_max_point_cloud_count];
    real_plane3d projection_far_plane;
    bool edge_fully_outside_volume[k_max_edge_count];
    bool all_behind = true;

    assert_tag_debug_untracked_jul_11_2011(535, projection);
    assert_tag_debug_untracked_jul_11_2011(536, projected_bounds);
    assert_tag_debug_untracked_jul_11_2011(537, k_world_volume_points);
    assert_tag_debug_untracked_jul_11_2011(538, k_world_volume_points_count<k_max_point_cloud_count);
    assert_tag_debug_untracked_jul_11_2011(539, k_max_clipped_points_out<=k_max_point_cloud_count);

    static long profile_index = profiler_add_new_definition("visibility_project_connected_points_clipped", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 541);
    c_profile_instance profile_scope(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_scope.begin();
    }

    clip_far_plane &= projection->far_bounded_flag || projection->far_bounded_spherical_flag;

    *projected_bounds = *global_null_rectangle3d;
    memset(edge_fully_outside_volume, 0, sizeof(edge_fully_outside_volume));

    {
        real_vector3d far_plane_normal;
        float near_plane_offset = MAX(0.0000152588f, projection->volume.portal_nearest_z + k_near_plane_offset);

        plane3d_from_point_and_normal(&projection_near_plane, &projection->volume.world_vertices[4], &projection->basis_to_world.up);
        plane3d_negate(&projection_near_plane, &projection_near_plane);
        projection_near_plane.d += near_plane_offset;

        negate_vector3d(&projection->basis_to_world.up, &far_plane_normal);
        plane3d_from_point_and_normal(&projection_far_plane, &projection->volume.world_vertices[0], &far_plane_normal);
        plane3d_negate(&projection_far_plane, &projection_far_plane);
    }

    memcpy(working_world_point_cloud, k_world_volume_points, sizeof(real_point3d) * static_cast<size_t>(k_world_volume_points_count));

    {
        long const k_number_of_volume_clip_planes = 2;
        long plane_index;

        for (plane_index = 0; plane_index < k_number_of_volume_clip_planes; plane_index++)
        {
            real_plane3d const * intersection_plane;
            bool point_facing[k_max_point_cloud_count];

            if (plane_index == 0 && !clip_near_plane)
            {
                continue;
            }
            if (plane_index == 1 && !clip_far_plane)
            {
                continue;
            }

            if (plane_index == 0)
            {
                intersection_plane = &projection_near_plane;
            }
            else
            {
                intersection_plane = &projection_far_plane;
            }

            for (long point_index = 0; point_index < k_world_volume_points_count; point_index++)
            {
                point_facing[point_index] = plane3d_distance_to_point(intersection_plane, &working_world_point_cloud[point_index]) > -k_real_epsilon;
            }

            for (long edge_index = 0; edge_index < k_world_volume_points_count / 2; edge_index++)
            {
                long point_index = edge_index * 2;
                long index_zero = point_index;
                long index_one = point_index + 1;

                assert_tag_debug_untracked_jul_11_2011(622, index_one<k_world_volume_points_count);

                edge_fully_outside_volume[edge_index] |= !point_facing[index_zero] && !point_facing[index_one];
                if (!edge_fully_outside_volume[edge_index] && point_facing[index_zero] != point_facing[index_one])
                {
                    real_vector3d edge_vector;
                    real_point3d newly_clipped_point;
                    float intersection_distance;

                    vector_from_points3d(&working_world_point_cloud[index_zero], &working_world_point_cloud[index_one], &edge_vector);
                    vector_intersect_plane3d(&working_world_point_cloud[index_zero], &edge_vector, intersection_plane, &intersection_distance);

                    point_from_line3d(&working_world_point_cloud[index_zero], &edge_vector, intersection_distance, &newly_clipped_point);

                    if (!point_facing[index_zero])
                    {
                        working_world_point_cloud[index_zero] = newly_clipped_point;
                    }
                    else
                    {
                        working_world_point_cloud[index_one] = newly_clipped_point;
                    }
                }
            }
        }
    }

    {
        long clipped_point_count = 0;

        for (long edge_index = 0; edge_index < k_world_volume_points_count / 2; edge_index++)
        {
            if (!edge_fully_outside_volume[edge_index])
            {
                for (long point_index = 0; point_index < 2; point_index++)
                {
                    real_point3d basis_space_clip_point;
                    long world_point_index = edge_index * 2 + point_index;
                    real_point3d projected_point;
                    float oo_safe_z;

                    assert_tag_debug_untracked_jul_11_2011(679, clipped_point_count<k_max_point_cloud_count);
                    matrix4x3_transform_point(&projection->world_to_basis, &working_world_point_cloud[world_point_index], &basis_space_clip_point);

                    oo_safe_z = -1.0f / MIN(-0.0000152588f, basis_space_clip_point.z);
                    projected_point.x = basis_space_clip_point.x * oo_safe_z;
                    projected_point.y = basis_space_clip_point.y * oo_safe_z;
                    projected_point.z = basis_space_clip_point.z;

                    if (clipped_projected_point_cloud_out != NULL)
                    {
                        assert_tag_debug_untracked_jul_11_2011(691, clipped_point_count<k_max_clipped_points_out);
                        clipped_projected_point_cloud_out[clipped_point_count] = projected_point;
                    }

                    all_behind = false;
                    real_rectangle3d_enclose_point(projected_bounds, &projected_point);
                    clipped_point_count++;
                }
            }
        }

        if (clipped_projected_point_cloud_out_count != NULL)
        {
            *clipped_projected_point_cloud_out_count = static_cast<short>(clipped_point_count);
        }
    }

    profile_scope.end();
    return !all_behind;
}

bool visibility_draw_projected_box(visibility_projection const * projection, real_rectangle3d const * projected_bounds, argb_color const * color)
{
    real_point3d projected_points[8];
    long const slice_count = 10;
    real_point3d worldspace_points[8];
    long corner_index;
    long slice_index;

    rectangle3d_build_vertices(projected_bounds, static_cast<long>(NUMBEROF(projected_points)), projected_points);

    for (corner_index = 0; corner_index < static_cast<long>(NUMBEROF(projected_points)); corner_index++)
    {
        real_point3d unprojected_point;
        float safe_z = PIN(projected_points[corner_index].z, -65536.0f, 65536.0f);

        unprojected_point.x = -projected_points[corner_index].x * safe_z;
        unprojected_point.y = -projected_points[corner_index].y * safe_z;
        unprojected_point.z = safe_z;
        matrix4x3_inverse_transform_point(&projection->world_to_basis, &unprojected_point, &worldspace_points[corner_index]);
    }

    for (slice_index = 0; slice_index < slice_count; slice_index++)
    {
        float t = static_cast<float>(slice_index) / static_cast<float>(slice_count - 1);
        real_point3d corners[4];

        for (corner_index = 0; corner_index < static_cast<long>(NUMBEROF(corners)); corner_index++)
        {
            real_vector3d vec;

            vector_from_points3d(&worldspace_points[corner_index], &worldspace_points[corner_index + static_cast<long>(NUMBEROF(corners))], &vec);
            point_from_line3d(&worldspace_points[corner_index], &vec, t, &corners[corner_index]);
        }

        render_debug_line(true, &corners[0], &corners[1], color);
        render_debug_line(true, &corners[1], &corners[3], color);
        render_debug_line(true, &corners[3], &corners[2], color);
        render_debug_line(true, &corners[2], &corners[0], color);
    }

    return true;
}

real_rectangle2d * real_rectangle2d_scale_about_origin(real_rectangle2d const * rectangle, float scale, real_rectangle2d * result)
{
    result->x0 = scale * rectangle->x0;
    result->x1 = scale * rectangle->x1;
    result->y0 = scale * rectangle->y0;
    result->y1 = scale * rectangle->y1;
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
