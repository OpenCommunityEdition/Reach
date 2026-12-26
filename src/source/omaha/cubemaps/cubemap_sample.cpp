#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cubemaps\\cubemap_sample.cpp"

#include "omaha\cubemaps\cubemap_sample.h"

#include <float.h>
#include <math.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\profiler\profiler.h"
#include "omaha\scenario\scenario_cubemap_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structures.h"

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

long c_dynamic_cubemap_sample::get_cluster_cubemap_index(s_cluster_reference cluster_reference)
{
    long result = NONE;
    if (cluster_reference_valid(cluster_reference))
    {
        structure_bsp const * bsp = global_structure_bsp_get(cluster_reference.bsp_index);
        structure_cluster const * cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&bsp->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)));
        if (cluster->cubemaps.count > 0)
        {
            s_structure_cluster_cubemap_info const * cubemap = static_cast<s_structure_cluster_cubemap_info const *>(tag_block_get_element_with_size(&cluster->cubemaps, 0, sizeof(s_structure_cluster_cubemap_info)));
            result = cubemap->cubemap_bitmap_index;
        }
    }
    return result;
}

bool c_dynamic_cubemap_sample::search_for_cubemap_sample_in_cluster(s_cluster_reference cluster_reference, real_point3d const * current_position, float hysteresis)
{
    short nearest_reference_index;
    bool result;
    structure_bsp const * sample_bsp;
    structure_cluster const * target_cluster;
    s_structure_cluster_cubemap_info const * current_cubemap;
    bool should_update;
    float nearest_distance_squared;
    s_structure_cluster_cubemap_info const * best_cubemap;
    long nearest_cubemap_index;

    // The caller validates the cluster. The original invalid path skips result initialization.
    if (!cluster_reference_valid(cluster_reference))
        goto done;

    result = false;
    sample_bsp = global_structure_bsp_get(cluster_reference.bsp_index);
    target_cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&sample_bsp->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)));

    current_cubemap = NULL;
    if (cluster_reference_valid(m_current.cluster_reference) && m_current.cluster_cubemap_index != -1)
    {
        structure_bsp const * current_bsp = global_structure_bsp_try_and_get(m_current.cluster_reference.bsp_index);
        if (current_bsp && m_current.cluster_reference.cluster_index < current_bsp->clusters.count)
        {
            structure_cluster const * current_cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&current_bsp->clusters, m_current.cluster_reference.cluster_index, sizeof(structure_cluster)));
            if (m_current.cluster_cubemap_index < current_cluster->cubemaps.count)
                current_cubemap = static_cast<s_structure_cluster_cubemap_info const *>(tag_block_get_element_with_size(&current_cluster->cubemaps, m_current.cluster_cubemap_index, sizeof(s_structure_cluster_cubemap_info)));
        }
    }

    static float const k_max_distance_squared = FLT_MAX;
    nearest_distance_squared = k_max_distance_squared;
    best_cubemap = NULL;
    nearest_cubemap_index = NONE;
    nearest_reference_index = NONE;
    for (long cubemap_index = 0; cubemap_index < target_cluster->cubemaps.count; cubemap_index++)
    {
        s_structure_cluster_cubemap_info * cubemap = static_cast<s_structure_cluster_cubemap_info *>(tag_block_get_element_with_size(&target_cluster->cubemaps, cubemap_index, sizeof(s_structure_cluster_cubemap_info)));
        for (long reference_index = 0; reference_index < cubemap->reference_points.count; reference_index++)
        {
            s_cubemap_reference_point const * reference = cubemap->get_reference(reference_index);
            float distance_squared = distance_squared3d(&reference->reference_point, current_position);
            if (distance_squared < nearest_distance_squared)
            {
                nearest_distance_squared = distance_squared;
                best_cubemap = cubemap;
                nearest_cubemap_index = cubemap_index;
                nearest_reference_index = static_cast<short>(reference_index);
            }
        }
    }

    if (!best_cubemap)
        should_update = false;
    else if (!current_cubemap ||
        m_current.cluster_reference.bsp_index != cluster_reference.bsp_index ||
        m_current.cluster_reference.cluster_index != cluster_reference.cluster_index)
        should_update = true;
    else
    {
        s_cubemap_reference_point const * reference = current_cubemap->get_reference(m_current.reference_index);
        float distance_squared = distance_squared3d(&reference->reference_point, current_position);
        should_update = nearest_distance_squared < (1.0f - hysteresis) * (1.0f - hysteresis) * distance_squared;
    }

    if (should_update && best_cubemap)
    {
        m_previous = m_current;
        m_blend = 0.0f;
        m_current.cluster_reference = cluster_reference;
        m_current.cluster_cubemap_index = static_cast<short>(nearest_cubemap_index);
        m_current.cubemap_bitmap_index = best_cubemap->cubemap_bitmap_index;
        m_current.reference_index = nearest_reference_index;
        // The original comparison sign-extends the short before testing against 65535.
        if (m_previous.cluster_cubemap_index == 0xFFFF || !current_cubemap)
        {
            m_previous = m_current;
            m_blend = 1.0f;
        }
        result = true;
    }

done:
    return result;
}

s_cubemap_reference_point * s_structure_cluster_cubemap_info::get_reference(long reference_index)
{
    return static_cast<s_cubemap_reference_point *>(tag_block_get_element_with_size(&reference_points, reference_index, sizeof(s_cubemap_reference_point)));
}

s_cubemap_reference_point const * s_structure_cluster_cubemap_info::get_reference(long reference_index) const
{
    return static_cast<s_cubemap_reference_point const *>(tag_block_get_element_with_size(&reference_points, reference_index, sizeof(s_cubemap_reference_point)));
}

bool c_dynamic_cubemap_sample::search_for_cubemap_sample(real_point3d const * current_position, float hysteresis)
{
    static long profile_index = profiler_add_new_definition("object_update_lighting_cubemap", 5, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 141);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
        profile.begin();

    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(144, current_position);

    if (m_blend >= 1.0f)
    {
        s_cluster_reference cluster_reference = scenario_cluster_reference_from_point(current_position);
        if (cluster_reference_valid(cluster_reference))
            search_for_cubemap_sample_in_cluster(cluster_reference, current_position, hysteresis);
    }
    return result;
}

void c_dynamic_cubemap_sample::update_cubemap_sample(float delta)
{
    m_blend += delta;
    if (m_blend > 1.0f)
        m_blend = 1.0f;
}

void c_dynamic_cubemap_sample::set_defaults(void)
{
    m_blend = 1.0f;
    m_current.cluster_reference = invalid_cluster_reference_get();
    m_current.cluster_cubemap_index = NONE;
    m_current.cubemap_bitmap_index = NONE;
    m_previous.cluster_reference = invalid_cluster_reference_get();
    m_previous.cluster_cubemap_index = NONE;
    m_previous.cubemap_bitmap_index = NONE;
}
