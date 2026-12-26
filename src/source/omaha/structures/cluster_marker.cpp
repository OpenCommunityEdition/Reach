/* ---------- headers */

#include "omaha\structures\cluster_marker.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\structures\cluster_reference_packed.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structure_seams.h"
#include "omaha\structures\structures.h"
#include "omaha\game\game.h"
#include "omaha\scenario\scenario.h"
#include "omaha\math\convex_hulls.h"
#include "omaha\memory\scratchpad.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\cluster_marker.cpp"

/* ---------- globals */

c_scratchpad<c_cluster_globals, 6> g_cluster_globals;
__declspec(thread) c_cluster_globals * cluster_globals_tlsptr;

/* ---------- public code */

bool sphere_intersects_cluster_portal(long structure_bsp_index, long portal_index, real_point3d const * center, float radius)
{
    s_static_array<long, k_structure_context_storage_count> storage;
    {
        structure_context const * context = structure_context_get(structure_bsp_index, &storage);
        cluster_portal const * portal = static_cast<cluster_portal const *>(tag_block_get_element_with_size(&context->bsp->cluster_portals, portal_index, sizeof(cluster_portal)));
        return sphere_intersects_cluster_portal_internal(portal, context->planes, context->plane_count, center, radius);
    }
}

bool sphere_intersects_cluster_portal_internal(cluster_portal const * portal, plane3d const * planes, long plane_count, real_point3d const * center, float radius)
{
    bool result;
    {
        plane3d const * plane = &planes[portal->plane_index];
        float distance = plane3d_distance_to_point(plane, center);
        result = false;

        assert_tag_debug_untracked_jul_11_2011(45, planes);
        assert_tag_debug_untracked_jul_11_2011(46, VALID_INDEX(portal->plane_index, plane_count));

        if (fabs(distance) < radius &&
            distance_squared3d(center, &portal->centroid) < (portal->bounding_radius + radius) * (portal->bounding_radius + radius))
        {
            vector3d const * normal = &plane->n;
            short projection = projection_from_vector3d(normal);
            bool sign = projection_sign_from_vector3d(normal, projection);
            {
                float projected_radius;
                {
                    real_point2d projected_center;
                    real_point2d projected_vertices[128];
                    short vertex_index;
                    {
                        real_point3d point_on_plane;
                        point_from_line3d(center, normal, -distance, &point_on_plane);
                        project_point3d(&point_on_plane, projection, sign, &projected_center);
                    }

                    for (vertex_index = 0; vertex_index < portal->vertices.count; vertex_index++)
                    {
                        project_point3d(static_cast<real_point3d const *>(tag_block_get_element_with_size(&portal->vertices, vertex_index, sizeof(real_point3d))),
                            projection, sign, &projected_vertices[vertex_index]);
                    }

                    projected_radius = square_root(radius * radius - distance * distance);
                    if (convex_hull2d_test_circle(static_cast<short>(portal->vertices.count), projected_vertices, &projected_center, projected_radius))
                        result = true;
                }
            }
        }
    }
    return result;
}

long structure_clusters_in_bitvector(s_game_cluster_bit_vectors const * cluster_bitvector, long maximum_count, short * intersected_references, long * out_actual_cluster_count)
{
    long result_count = 0;

    assert_tag_debug_untracked_jul_11_2011(105, cluster_bitvector);
    assert_tag_debug_untracked_jul_11_2011(106, intersected_references);
    assert_tag_debug_untracked_jul_11_2011(107, out_actual_cluster_count);

    *out_actual_cluster_count = 0;
    for (long bsp_index = global_structure_bsp_first_active_index_get(); bsp_index != NONE; bsp_index = global_structure_bsp_next_active_index_get(bsp_index))
    {
        structure_bsp const * bsp = global_structure_bsp_get(bsp_index);
        for (long cluster_index = 0; cluster_index < bsp->clusters.count; cluster_index++)
        {
            if (cluster_bitvector->bit_vectors.element(bsp_index).test(cluster_index))
            {
                if (result_count < maximum_count)
                    intersected_references[result_count++] = static_cast<short>(cluster_reference_packed_get(bsp_index, cluster_index));
                (*out_actual_cluster_count)++;
            }
        }
    }
    return result_count;
}

long structure_clusters_in_sphere(s_cluster_reference cluster_reference, real_point3d const * position, float radius, long maximum_count, s_cluster_reference * intersected_references, long * out_actual_cluster_count)
{
    return structure_clusters_in_sphere(cluster_reference, position, radius, maximum_count, &intersected_references->packed_value, out_actual_cluster_count);
}

long structure_clusters_in_sphere(s_cluster_reference cluster_reference, real_point3d const * position, float radius, long maximum_count, short * intersected_references, long * out_actual_cluster_count)
{
    long result_count = 0;
    assert_tag_debug_untracked_jul_11_2011(163, position);
    assert_tag_debug_untracked_jul_11_2011(164, radius>=0.f);
    assert_tag_debug_untracked_jul_11_2011(165, maximum_count>0);
    assert_tag_debug_untracked_jul_11_2011(166, intersected_references);

    if (cluster_reference_valid(cluster_reference))
    {
        long scenario_index = global_scenario_index_get();
        c_seam_connected_cluster_references_iterator cluster_iterator(global_structure_bsp_active_mask_get(),
            structure_seams_connected_cluster_references_get(scenario_index, cluster_reference, true));
        long cluster_iterator_index = NONE;

        if (radius > 0.f)
        {
            long stack_count = 0;
            long last_bsp_index = NONE;
            {
                s_static_array<long, MAXIMUM_CLUSTERS_PER_STRUCTURE * MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO> cluster_stack;
                structure_bsp const * bsp;

                structure_cluster_marker_begin(false);
                while ((cluster_iterator_index = cluster_iterator.next(cluster_iterator_index)) != cluster_iterator.get_count())
                {
                    assert_tag_debug_untracked_jul_11_2011(185, structure_cluster_unmarked(cluster_iterator.get(cluster_iterator_index)));
                    structure_cluster_mark(cluster_iterator.get(cluster_iterator_index));
                    cluster_stack[stack_count++] = cluster_iterator.get(cluster_iterator_index).packed_value;
                }

                while (stack_count)
                {
                    long packed_cluster_reference = cluster_stack[stack_count - 1];
                    long structure_bsp_index = cluster_reference_packed_valid_bsp_index_get(packed_cluster_reference);
                    structure_cluster const * cluster;
                    {
                        long local_cluster_index = cluster_reference_packed_cluster_index_get(packed_cluster_reference);
                        stack_count--;

                        if (structure_bsp_index != last_bsp_index)
                        {
                            last_bsp_index = structure_bsp_index;
                            bsp = global_structure_bsp_get(last_bsp_index);
                        }
                        cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&bsp->clusters, local_cluster_index, sizeof(structure_cluster)));
                        if (result_count < maximum_count)
                            intersected_references[result_count] = static_cast<short>(packed_cluster_reference);
                        result_count++;

                        if (cluster->seam_indices.count > 0)
                        {
                            c_seam_connected_cluster_references_iterator cluster_iterator(global_structure_bsp_active_mask_get(),
                                structure_seams_connected_cluster_references_get(scenario_index, packed_cluster_reference, false));
                            long cluster_iterator_index = NONE;
                            while ((cluster_iterator_index = cluster_iterator.next(cluster_iterator_index)) != cluster_iterator.get_count())
                            {
                                long connected_cluster_reference = cluster_iterator.get(cluster_iterator_index).packed_value;
                                if (structure_cluster_unmarked(connected_cluster_reference))
                                {
                                    structure_cluster_mark(connected_cluster_reference);
                                    cluster_stack[stack_count++] = connected_cluster_reference;
                                }
                            }
                        }

                        for (long portal_number = 0; portal_number < cluster->portal_indices.count; portal_number++)
                        {
                            long portal_index = *static_cast<short const *>(tag_block_get_element_with_size(&cluster->portal_indices, portal_number, sizeof(short)));
                            cluster_portal * portal = static_cast<cluster_portal *>(tag_block_get_element_with_size(&bsp->cluster_portals, portal_index, sizeof(cluster_portal)));
                            long adjacent_cluster_reference = cluster_reference_packed_get(structure_bsp_index, other_index(portal->cluster_indices.get_elements(), static_cast<short>(local_cluster_index)));
                            if (structure_cluster_unmarked(adjacent_cluster_reference) && sphere_intersects_cluster_portal(structure_bsp_index, portal_index, position, radius))
                            {
                                structure_cluster_mark(adjacent_cluster_reference);
                                cluster_stack[stack_count++] = adjacent_cluster_reference;
                            }
                        }
                    }
                }
            }
            structure_cluster_marker_end();
        }
        else
        {
            while ((cluster_iterator_index = cluster_iterator.next(cluster_iterator_index)) != cluster_iterator.get_count())
            {
                assert_tag_debug_untracked_jul_11_2011(259, VALID_INDEX(result_count, maximum_count));
                intersected_references[result_count++] = cluster_iterator.get(cluster_iterator_index).packed_value;
            }
        }
    }

    if (out_actual_cluster_count)
        *out_actual_cluster_count = result_count;
    result_count = result_count > maximum_count ? maximum_count : result_count;

    {
        s_game_cluster_bit_vectors visited;
        for (long i = 0; i < result_count; i++)
            game_clusters_set(&visited, cluster_reference_get(intersected_references[i]), false);
        for (long i = 0; i < result_count; i++)
        {
            vassert_tag_debug_untracked_jul_11_2011(283, !game_clusters_test(&visited, cluster_reference_get(intersected_references[i])),
                "structure_clusters_in_sphere() would have returned duplicate cluster references, but we caught the bastard");
            game_clusters_set(&visited, cluster_reference_get(intersected_references[i]), true);
        }
    }
    return result_count;
}

bool structure_cluster_unmarked(s_cluster_reference cluster_reference)
{
    return get_cluster_globals_unsafe()->unmarked(cluster_reference.packed_value);
}

long structure_clusters_in_cone(s_cluster_reference cluster_reference, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, long maximum_count, s_cluster_reference * intersected_references, long * out_actual_cluster_count)
{
    return structure_clusters_in_cone(cluster_reference, origin, direction, length, sine_angle, cosine_angle, maximum_count, &intersected_references->packed_value, out_actual_cluster_count);
}

long structure_clusters_in_cone(s_cluster_reference cluster_reference, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, long maximum_count, short * intersected_references, long * out_actual_cluster_count)
{
    return structure_clusters_in_cone(cluster_reference, origin, direction, length, sine_angle, cosine_angle, NULL, maximum_count, intersected_references, out_actual_cluster_count);
}

long structure_clusters_in_cone(s_cluster_reference cluster_reference, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, XMVECTOR const * planes, long maximum_count, s_cluster_reference * intersected_references, long * out_actual_cluster_count)
{
    return structure_clusters_in_cone(cluster_reference, origin, direction, length, sine_angle, cosine_angle, planes, maximum_count, &intersected_references->packed_value, out_actual_cluster_count);
}

long structure_clusters_in_cone(s_cluster_reference cluster_reference, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, XMVECTOR const * planes, long maximum_count, short * intersected_references, long * out_actual_cluster_count)
{
    long result_count = 0;
    structure_cluster_marker_begin(false);

    {
        long stack_count = 0;
        s_static_array<long, MAXIMUM_CLUSTERS_PER_STRUCTURE> cluster_stack;
        {
            c_seam_connected_cluster_references_iterator cluster_iterator(global_structure_bsp_active_mask_get(),
                structure_seams_connected_cluster_references_get(global_scenario_index_get(), cluster_reference, true));
            long cluster_iterator_index = NONE;
            while ((cluster_iterator_index = cluster_iterator.next(cluster_iterator_index)) != cluster_iterator.get_count())
            {
                long connected_cluster_reference = cluster_iterator.get(cluster_iterator_index).packed_value;
                structure_cluster_mark(connected_cluster_reference);
                cluster_stack[stack_count++] = connected_cluster_reference;
            }
        }

        while (stack_count)
        {
            long packed_cluster_reference = cluster_stack[stack_count - 1];
            long structure_bsp_index = cluster_reference_packed_valid_bsp_index_get(packed_cluster_reference);
            structure_cluster const * cluster;
            {
                long local_cluster_index = cluster_reference_packed_cluster_index_get(packed_cluster_reference);
                structure_bsp const * bsp = global_structure_bsp_get(structure_bsp_index);
                cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&bsp->clusters, local_cluster_index, sizeof(structure_cluster)));
                stack_count--;

                if (result_count < maximum_count)
                    intersected_references[result_count] = static_cast<short>(packed_cluster_reference);
                result_count++;

                for (long portal_number = 0; portal_number < cluster->portal_indices.count; portal_number++)
                {
                    long portal_index = *static_cast<short const *>(tag_block_get_element_with_size(&cluster->portal_indices, portal_number, sizeof(short)));
                    cluster_portal const * portal = static_cast<cluster_portal const *>(tag_block_get_element_with_size(&bsp->cluster_portals, portal_index, sizeof(cluster_portal)));
                    long adjacent_cluster_reference = cluster_reference_packed_get(structure_bsp_index, other_index(portal->cluster_indices.get_elements(), static_cast<short>(local_cluster_index)));
                    if (structure_cluster_unmarked(adjacent_cluster_reference) &&
                        sphere_intersects_cone3d(&portal->centroid, portal->bounding_radius, origin, direction, length, sine_angle, cosine_angle) &&
                        (!planes || IntersectOrientedBox6Planes(&portal->bounds, planes[0], planes[1], planes[2], planes[3], planes[4], planes[5])))
                    {
                        c_seam_connected_cluster_references_iterator cluster_iterator(global_structure_bsp_active_mask_get(),
                            structure_seams_connected_cluster_references_get(global_scenario_index_get(), adjacent_cluster_reference, true));
                        long cluster_iterator_index = NONE;
                        while ((cluster_iterator_index = cluster_iterator.next(cluster_iterator_index)) != cluster_iterator.get_count())
                        {
                            long connected_cluster_reference = cluster_iterator.get(cluster_iterator_index).packed_value;
                            if (structure_cluster_unmarked(connected_cluster_reference))
                            {
                                structure_cluster_mark(connected_cluster_reference);
                                cluster_stack[stack_count++] = connected_cluster_reference;
                            }
                        }
                    }
                }
            }
        }
    }
    structure_cluster_marker_end();

    if (out_actual_cluster_count)
        *out_actual_cluster_count = result_count;
    result_count = result_count > maximum_count ? maximum_count : result_count;
    return result_count;
}

float structure_find_closest_cluster_distance_by_seams(s_cluster_reference const origin, real_point3d const * position, long * equivalency_classes, s_cluster_reference cluster_reference)
{
    float closest_distance;
    if (origin.bsp_index == cluster_reference.bsp_index && origin.cluster_index == cluster_reference.cluster_index)
        closest_distance = 0.f;
    else
        closest_distance = structure_distance_to_closest_portal(position, cluster_reference);

    structure_cluster_mark(cluster_reference);
    {
        structure_bsp const * bsp = global_structure_bsp_get(cluster_reference.bsp_index);
        structure_cluster const * cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&bsp->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)));
        if (cluster->seam_indices.count > 0)
        {
            long scenario_index = global_scenario_index_get();
            c_seam_connected_cluster_references_iterator cluster_iterator(global_structure_bsp_active_mask_get(),
                structure_seams_connected_cluster_references_get(scenario_index, cluster_reference, false));
            long cluster_iterator_index = NONE;
            while ((cluster_iterator_index = cluster_iterator.next(cluster_iterator_index)) != cluster_iterator.get_count())
            {
                s_cluster_reference connected_cluster_reference = cluster_iterator.get(cluster_iterator_index);
                if (structure_cluster_unmarked(connected_cluster_reference))
                {
                    assert_tag_debug_untracked_jul_11_2011(469, equivalency_classes[cluster_reference_to_flat_index(connected_cluster_reference)] == NONE);
                    equivalency_classes[cluster_reference_to_flat_index(connected_cluster_reference)] = equivalency_classes[cluster_reference_to_flat_index(cluster_reference)];
                    float distance = structure_find_closest_cluster_distance_by_seams(origin, position, equivalency_classes, connected_cluster_reference);
                    if (distance < closest_distance)
                        closest_distance = distance;
                    assert_tag_debug_untracked_jul_11_2011(481, !structure_cluster_unmarked(connected_cluster_reference));
                }
            }
        }
    }
    return closest_distance;
}

long cluster_reference_to_flat_index(s_cluster_reference cluster_reference)
{
    assert_tag_debug_untracked_jul_11_2011(431, cluster_reference.bsp_index!=NONE && cluster_reference.cluster_index!=NONE);
    long array_index = cluster_reference.bsp_index * MAXIMUM_CLUSTERS_PER_STRUCTURE + cluster_reference.cluster_index;
    assert_tag_debug_untracked_jul_11_2011(433, array_index < MAXIMUM_CLUSTERS_PER_STRUCTURE*MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO);
    return array_index;
}

void structure_compute_cluster_distances(s_cluster_reference origin, real_point3d const * position, long cluster_count, s_cluster_reference * cluster_references, float * out_cluster_distances)
{
    long equivalency_classes[MAXIMUM_CLUSTERS_PER_STRUCTURE * MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO];
    memset(equivalency_classes, NONE, sizeof(equivalency_classes));
    structure_cluster_marker_begin(false);

    for (long cluster_index = 0; cluster_index < cluster_count; cluster_index++)
    {
        if (structure_cluster_unmarked(cluster_references[cluster_index]))
        {
            assert_tag_debug_untracked_jul_11_2011(514, equivalency_classes[cluster_reference_to_flat_index(cluster_references[cluster_index])] == NONE);
            equivalency_classes[cluster_reference_to_flat_index(cluster_references[cluster_index])] = cluster_index;
            out_cluster_distances[cluster_index] = structure_find_closest_cluster_distance_by_seams(origin, position, equivalency_classes, cluster_references[cluster_index]);
            assert_tag_debug_untracked_jul_11_2011(519, out_cluster_distances[cluster_index] < k_real_max);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(525, equivalency_classes[cluster_reference_to_flat_index(cluster_references[cluster_index])] >= 0 && equivalency_classes[cluster_reference_to_flat_index(cluster_references[cluster_index])] < cluster_index);
            out_cluster_distances[cluster_index] = out_cluster_distances[equivalency_classes[cluster_reference_to_flat_index(cluster_references[cluster_index])]];
        }
    }
    structure_cluster_marker_end();
}
