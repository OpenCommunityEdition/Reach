#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_cubemap_definitions.cpp"

/* ---------- headers */

#include "omaha\scenario\scenario_cubemap_definitions.h"

#include <math.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\location.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\crc.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

#define k_maximum_cluster_bounds 1.8e19f

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable cubemap_reference_points_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition cubemap_reference_points_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim cubemap_reference_points_block_struct_definition_vtable_shim(&cubemap_reference_points_block_struct_definition_legacy_vtable, &cubemap_reference_points_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable scenario_cubemap_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, format_scenario_cubemap_name };
static s_tag_struct_manual_fixup_definition scenario_cubemap_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_cubemap_block_struct_definition_vtable_shim(&scenario_cubemap_block_struct_definition_legacy_vtable, &scenario_cubemap_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable structure_cluster_cubemap_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_cluster_cubemap_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_cluster_cubemap_struct_definition_vtable_shim(&structure_cluster_cubemap_struct_definition_legacy_vtable, &structure_cluster_cubemap_struct_definition_manual_fixup);

/* ---------- public code */

char * format_scenario_cubemap_name(long tag_index, __int64 block_identifier, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_scenario_cubemap * cubemap = static_cast<s_scenario_cubemap *>(tag_block_get_element_with_size(block, element_index, sizeof(s_scenario_cubemap)));
    csnzprintf(buffer, buffer_size, "cubemap %3d : reference %d", element_index, cubemap->reference_points.count);
    return buffer;
}

s_structure_cluster_cubemap_info * structure_cluster_try_and_get_cubemap_info(s_cluster_reference cluster_reference, long cluster_cubemap_index)
{
    s_structure_cluster_cubemap_info * result = NULL;

    if (cluster_reference_valid(cluster_reference) && cluster_cubemap_index >= 0 && global_structure_bsp_is_active(cluster_reference.bsp_index))
    {
        structure_bsp const * bsp = global_structure_bsp_get(cluster_reference.bsp_index);
        structure_cluster const * cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&bsp->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)));

        if (cluster_cubemap_index < cluster->cubemaps.count)
        {
            result = static_cast<s_structure_cluster_cubemap_info *>(tag_block_get_element_with_size(&cluster->cubemaps, cluster_cubemap_index, sizeof(s_structure_cluster_cubemap_info)));
        }
    }

    return result;
}

int16_point2d build_cubemap_position_checksum(real_point3d const * position)
{
    long x = static_cast<long>(position->x * 10.0f);
    long y = static_cast<long>(position->y * 10.0f);
    long z = static_cast<long>(position->z * 10.0f);
    long checksum = fast_checksum_3(0x06212010, x, y, z);
    int16_point2d result;
    result.x = static_cast<short>(checksum & 0xFFFF);
    result.y = static_cast<short>((checksum & 0xFFFF0000) >> 16);
    return result;
}

void structure_bsp_build_cubemaps_from_scenario(scenario * current_scenario, structure_bsp * current_bsp, short structure_bsp_index)
{
    bitmap_group * cubemap_bitmap_group = NULL;

    if (current_scenario && current_scenario->cubemaps.count)
    {
        scenario_structure_bsp_reference * structure_bsp_reference = static_cast<scenario_structure_bsp_reference *>(tag_block_get_element_with_size(&current_scenario->structure_bsp_references, structure_bsp_index, sizeof(scenario_structure_bsp_reference)));
        long cubemap_bitmap_index = structure_bsp_reference->cubemap_bitmap_group_reference.index;
        cubemap_bitmap_group = cubemap_bitmap_index != NONE ? static_cast<bitmap_group *>(tag_get(BITMAP_GROUP_TAG, cubemap_bitmap_index)) : NULL;
    }

    for (long cluster_index = 0; cluster_index < current_bsp->clusters.count; cluster_index++)
    {
        structure_cluster * cluster = static_cast<structure_cluster *>(tag_block_get_element_with_size(&current_bsp->clusters, cluster_index, sizeof(structure_cluster)));
        tag_block_resize(&cluster->cubemaps, 0);
    }

    if (cubemap_bitmap_group)
    {
        bool cubemaps_found = false;
        long bitmap_indices[1024];
        memset(bitmap_indices, NONE, sizeof(bitmap_indices));

        for (long cubemap_index = 0; cubemap_index < current_scenario->cubemaps.count; cubemap_index++)
        {
            s_scenario_cubemap * cubemap = static_cast<s_scenario_cubemap *>(tag_block_get_element_with_size(&current_scenario->cubemaps, cubemap_index, sizeof(s_scenario_cubemap)));

            if (cubemap->occlusion_bsp_flags == 0 || TEST_BIT(cubemap->occlusion_bsp_flags, structure_bsp_index))
            {
                long bitmap_index = NONE;
                int16_point2d checksum = build_cubemap_position_checksum(&cubemap->cubemap_position);

                for (long image_index = 0; image_index < cubemap_bitmap_group->bitmaps.count; image_index++)
                {
                    bitmap_data * bitmap = static_cast<bitmap_data *>(tag_block_get_element_with_size(&cubemap_bitmap_group->bitmaps, image_index, sizeof(bitmap_data)));
                    if (bitmap->registration_point_x == checksum.x && bitmap->registration_point_y == checksum.y)
                    {
                        bitmap_index = image_index;
                        break;
                    }
                }

                if (bitmap_index != NONE)
                {
                    real_point3d cubemap_points[16];
                    long cluster_info_indices[255];
                    memset(cluster_info_indices, NONE, sizeof(cluster_info_indices));

                    long point_count = cubemap->reference_points.count + 1;
                    cubemap_points[0] = cubemap->cubemap_position;
                    for (long reference_index = 0; reference_index < cubemap->reference_points.count; reference_index++)
                    {
                        s_cubemap_reference_point * reference_point = static_cast<s_cubemap_reference_point *>(tag_block_get_element_with_size(&cubemap->reference_points, reference_index, sizeof(s_cubemap_reference_point)));
                        cubemap_points[reference_index + 1] = reference_point->reference_point;
                    }

                    bool any_clusters_found = false;
                    for (long point_index = 0; point_index < point_count; point_index++)
                    {
                        real_point3d const * current_point = &cubemap_points[point_index];
                        long leaf_index = bsp3d_test_point(c_collision_bsp_reference(current_bsp).get_bsp3d_reference(), current_point);
                        long cluster_index = leaf_index == NONE ? NONE : static_cast<structure_leaf *>(tag_block_get_element_with_size(&current_bsp->leaves, leaf_index, sizeof(structure_leaf)))->cluster;

                        if (cluster_index != NONE)
                        {
                            structure_cluster * cluster = static_cast<structure_cluster *>(tag_block_get_element_with_size(&current_bsp->clusters, cluster_index, sizeof(structure_cluster)));

                            if (cluster_info_indices[cluster_index] == NONE)
                            {
                                long cluster_cubemap_index = tag_block_add_element(&cluster->cubemaps);
                                if (cluster_cubemap_index != NONE)
                                {
                                    s_structure_cluster_cubemap_info * cubemap_info = static_cast<s_structure_cluster_cubemap_info *>(tag_block_get_element_with_size(&cluster->cubemaps, cluster_cubemap_index, sizeof(s_structure_cluster_cubemap_info)));
                                    long reference_index = tag_block_add_element(&cubemap_info->reference_points);
                                    s_cubemap_reference_point * reference_point = static_cast<s_cubemap_reference_point *>(tag_block_get_element_with_size(&cubemap_info->reference_points, reference_index, sizeof(s_cubemap_reference_point)));

                                    cubemap_info->scenario_cubemap_index = static_cast<short>(cubemap_index);
                                    reference_point->reference_point = *current_point;
                                    reference_point->point_index = point_index;
                                    cluster_info_indices[cluster_index] = cluster_cubemap_index;
                                    any_clusters_found = true;
                                }
                                else
                                {
                                    generate_event(_event_error, "exceeded the maximum number of cubemaps in a cluster; some will be dropped");
                                }
                            }
                            else
                            {
                                s_structure_cluster_cubemap_info * cubemap_info = static_cast<s_structure_cluster_cubemap_info *>(tag_block_get_element_with_size(&cluster->cubemaps, cluster_info_indices[cluster_index], sizeof(s_structure_cluster_cubemap_info)));
                                long reference_index = tag_block_add_element(&cubemap_info->reference_points);
                                if (reference_index != NONE)
                                {
                                    s_cubemap_reference_point * reference_point = static_cast<s_cubemap_reference_point *>(tag_block_get_element_with_size(&cubemap_info->reference_points, reference_index, sizeof(s_cubemap_reference_point)));
                                    reference_point->reference_point = *current_point;
                                    reference_point->point_index = point_index;
                                }
                            }
                        }
                    }

                    if (any_clusters_found)
                    {
                        for (long cluster_index = 0; cluster_index < 255; cluster_index++)
                        {
                            if (cluster_info_indices[cluster_index] != NONE)
                            {
                                structure_cluster * cluster = static_cast<structure_cluster *>(tag_block_get_element_with_size(&current_bsp->clusters, cluster_index, sizeof(structure_cluster)));
                                s_structure_cluster_cubemap_info * cluster_cubemap_info = static_cast<s_structure_cluster_cubemap_info *>(tag_block_get_element_with_size(&cluster->cubemaps, cluster_info_indices[cluster_index], sizeof(s_structure_cluster_cubemap_info)));
                                cluster_cubemap_info->cubemap_bitmap_index = static_cast<short>(bitmap_index);
                            }
                        }

                        bitmap_indices[cubemap_index] = bitmap_index;
                        cubemaps_found = true;
                    }
                }
            }
        }

        if (cubemaps_found)
        {
            for (long cluster_index = 0; cluster_index < current_bsp->clusters.count; cluster_index++)
            {
                structure_cluster * cluster = static_cast<structure_cluster *>(tag_block_get_element_with_size(&current_bsp->clusters, cluster_index, sizeof(structure_cluster)));

                if (cluster->cubemaps.count == 0)
                {
                    real nearest_distance = k_real_max;
                    long closest_cubemap_index = NONE;
                    real_point3d closest_position;
                    long closest_cubemap_point_index = NONE;
                    real_point3d cluster_centroid;

                    if (fabsf(cluster->bounds.x0) < k_maximum_cluster_bounds && fabsf(cluster->bounds.x1) < k_maximum_cluster_bounds &&
                        fabsf(cluster->bounds.y0) < k_maximum_cluster_bounds && fabsf(cluster->bounds.y1) < k_maximum_cluster_bounds &&
                        fabsf(cluster->bounds.z0) < k_maximum_cluster_bounds && fabsf(cluster->bounds.z1) < k_maximum_cluster_bounds)
                    {
                        rectangle3d_center(&cluster->bounds, &cluster_centroid);
                    }
                    else
                    {
                        set_real_point3d(&cluster_centroid, 0.0f, 0.0f, 0.0f);
                    }

                    for (long cubemap_index = 0; cubemap_index < current_scenario->cubemaps.count; cubemap_index++)
                    {
                        if (bitmap_indices[cubemap_index] != NONE)
                        {
                            s_scenario_cubemap * cubemap = static_cast<s_scenario_cubemap *>(tag_block_get_element_with_size(&current_scenario->cubemaps, cubemap_index, sizeof(s_scenario_cubemap)));

                            for (long point_index = 0; point_index < cubemap->reference_points.count + 1; point_index++)
                            {
                                real_point3d cubemap_point;
                                if (point_index > 0)
                                {
                                    s_cubemap_reference_point * reference_point = static_cast<s_cubemap_reference_point *>(tag_block_get_element_with_size(&cubemap->reference_points, point_index - 1, sizeof(s_cubemap_reference_point)));
                                    cubemap_point = reference_point->reference_point;
                                }
                                else
                                {
                                    cubemap_point = cubemap->cubemap_position;
                                }

                                real distance = distance_squared3d(&cubemap_point, &cluster_centroid);
                                if (distance < nearest_distance)
                                {
                                    nearest_distance = distance;
                                    closest_cubemap_index = cubemap_index;
                                    closest_position = cubemap_point;
                                    closest_cubemap_point_index = point_index;
                                }
                            }
                        }
                    }

                    assert_tag_debug_untracked_jul_11_2011(353, closest_cubemap_index != NONE);

                    long cluster_cubemap_index = tag_block_add_element(&cluster->cubemaps);
                    assert_tag_debug_untracked_jul_11_2011(357, cluster_cubemap_index!= NONE);

                    s_structure_cluster_cubemap_info * cluster_cubemap_info = static_cast<s_structure_cluster_cubemap_info *>(tag_block_get_element_with_size(&cluster->cubemaps, cluster_cubemap_index, sizeof(s_structure_cluster_cubemap_info)));
                    cluster_cubemap_info->scenario_cubemap_index = static_cast<short>(closest_cubemap_index);
                    cluster_cubemap_info->cubemap_bitmap_index = static_cast<short>(bitmap_indices[closest_cubemap_index]);

                    long rp_index = tag_block_add_element(&cluster_cubemap_info->reference_points);
                    assert_tag_debug_untracked_jul_11_2011(365, rp_index!=NONE);

                    s_cubemap_reference_point * reference_point = static_cast<s_cubemap_reference_point *>(tag_block_get_element_with_size(&cluster_cubemap_info->reference_points, rp_index, sizeof(s_cubemap_reference_point)));
                    reference_point->reference_point = closest_position;
                    reference_point->point_index = closest_cubemap_point_index;
                }
            }
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// char const **cubemap_resolution_enum_strings; // "?cubemap_resolution_enum_strings@@3PAPBDA"
// struct s_string_list_definition cubemap_resolution_enum; // "?cubemap_resolution_enum@@3Us_string_list_definition@@A"
// struct s_tag_struct_definition cubemap_reference_points_block_struct_definition; // "?cubemap_reference_points_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition cubemap_reference_points_block; // "?cubemap_reference_points_block@@3Us_tag_block_definition@@A"
// struct s_tag_struct_definition scenario_cubemap_block_struct_definition; // "?scenario_cubemap_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition scenario_cubemap_block; // "?scenario_cubemap_block@@3Us_tag_block_definition@@A"
// struct s_tag_reference_definition scenario_cubemap_bitmap_reference; // "?scenario_cubemap_bitmap_reference@@3Us_tag_reference_definition@@A"
// struct s_tag_struct_definition structure_cluster_cubemap_struct_definition; // "?structure_cluster_cubemap_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition structure_cluster_cubemap; // "?structure_cluster_cubemap@@3Us_tag_block_definition@@A"
