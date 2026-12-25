#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_dumplings.cpp"

/* ---------- headers */

#include "omaha\scenario\scenario_dumplings.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_hint_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\polygon_math.h"
#include "omaha\math\real_math.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_render_debug_weather_dumplings = false;
bool g_render_debug_atmosphere_dumplings = false;

static s_tag_struct_legacy_vtable dumpling_point_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition dumpling_point_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim dumpling_point_block_struct_definition_vtable_shim(&dumpling_point_block_struct_definition_legacy_vtable, &dumpling_point_block_struct_definition_manual_fixup);

c_tag_struct_vtable<c_scenario_dumpling_struct_vtable> scenario_dumpling_struct_struct_vtable;

static s_tag_struct_legacy_vtable scenario_atmosphere_dumpling_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_atmosphere_dumpling_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_atmosphere_dumpling_block_struct_definition_vtable_shim(&scenario_atmosphere_dumpling_block_struct_definition_legacy_vtable, &scenario_atmosphere_dumpling_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable scenario_weather_dumpling_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_weather_dumpling_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_weather_dumpling_block_struct_definition_vtable_shim(&scenario_weather_dumpling_block_struct_definition_legacy_vtable, &scenario_weather_dumpling_block_struct_definition_manual_fixup);

/* ---------- public code */

s_sector_point_template<real_point3d> * scenario_dumpling_get_sector_point(s_scenario_dumpling const & dumpling, long sector_index, long point_index)
{
    return static_cast<s_sector_point_template<real_point3d> *>(tag_block_get_element_with_size(&dumpling.sectors[sector_index], point_index, sizeof(s_sector_point_template<real_point3d>)));
}

void scenario_dumpling_get_position(s_scenario_dumpling const & dumpling, real_point3d * position)
{
    bool valid = dumpling.sectors[_scenario_dumpling_sector_inner].count > 0;
    if (valid)
    {
        s_sector_point_template<real_point3d> * first_point = scenario_dumpling_get_sector_point(dumpling, _scenario_dumpling_sector_inner, 0);
        *position = first_point->point;
        for (long point_index = 1; point_index < dumpling.sectors[_scenario_dumpling_sector_inner].count; point_index++)
        {
            s_sector_point_template<real_point3d> * sector_point = scenario_dumpling_get_sector_point(dumpling, _scenario_dumpling_sector_inner, point_index);
            real_point3d point = sector_point->point;
            position->x = (position->x * point_index + point.x) / (point_index + 1);
            position->y = (position->y * point_index + point.y) / (point_index + 1);
            position->z = (position->z * point_index + point.z) / (point_index + 1);
        }
        point_from_line3d(position, global_up3d, 0.01f, position);
    }
}

void scenario_dumpling_set_position(s_scenario_dumpling * dumpling, real_point3d const & position)
{
    if (dumpling->sectors[_scenario_dumpling_sector_inner].count > 0)
    {
        real_point3d center;
        vector3d offset;

        scenario_dumpling_get_position(*dumpling, &center);
        subtract_vectors3d((vector3d const *)&position, (vector3d const *)&center, &offset);
        for (long sector_index = 0; sector_index < k_scenario_dumpling_sector_count; sector_index++)
        {
            for (long point_index = 0; point_index < dumpling->sectors[sector_index].count; point_index++)
            {
                s_sector_point_template<real_point3d> * sector_point = scenario_dumpling_get_sector_point(*dumpling, sector_index, point_index);
                point_from_line3d(&sector_point->point, &offset, 1.0f, &sector_point->point);
            }
        }
    }
}

real scenario_dumpling_get_max_z(s_scenario_dumpling const & dumpling)
{
    real max_z = k_real_min;
    for (long sector_index = 0; sector_index < k_scenario_dumpling_sector_count; sector_index++)
    {
        for (long point_index = 0; point_index < dumpling.sectors[sector_index].count; point_index++)
        {
            s_sector_point_template<real_point3d> * sector_point = scenario_dumpling_get_sector_point(dumpling, sector_index, point_index);
            if (sector_point->point.z > max_z)
            {
                max_z = sector_point->point.z;
            }
        }
    }
    return max_z;
}

real scenario_dumpling_get_min_z(s_scenario_dumpling const & dumpling)
{
    real min_z = k_real_max;
    for (long sector_index = 0; sector_index < k_scenario_dumpling_sector_count; sector_index++)
    {
        for (long point_index = 0; point_index < dumpling.sectors[sector_index].count; point_index++)
        {
            s_sector_point_template<real_point3d> * sector_point = scenario_dumpling_get_sector_point(dumpling, sector_index, point_index);
            if (sector_point->point.z < min_z)
            {
                min_z = sector_point->point.z;
            }
        }
    }
    return min_z;
}

real scenario_dumpling_get_height(s_scenario_dumpling const & dumpling)
{
    return dumpling.height;
}

real scenario_dumpling_get_sink(s_scenario_dumpling const & dumpling)
{
    return dumpling.sink;
}

real scenario_dumpling_get_top(s_scenario_dumpling const & dumpling)
{
    return scenario_dumpling_get_max_z(dumpling) + scenario_dumpling_get_height(dumpling);
}

real scenario_dumpling_get_bottom(s_scenario_dumpling const & dumpling)
{
    return scenario_dumpling_get_min_z(dumpling) - scenario_dumpling_get_sink(dumpling);
}

bool scenario_dumpling_test_point(s_scenario_dumpling const & dumpling, real_point3d const & point, real * weight)
{
    bool result = false;

    if (distance_squared3d(&dumpling.center, &point) > dumpling.radius_squared)
    {
        *weight = 0.0f;
        result = true;
    }
    else
    {
        c_static_stack<real_point2d, 32> inner_points;
        inner_points.resize(dumpling.sectors[_scenario_dumpling_sector_inner].count);
        for (long inner_index = 0; inner_index < dumpling.sectors[_scenario_dumpling_sector_inner].count; inner_index++)
        {
            s_sector_point_template<real_point3d> const * sector_point = static_cast<s_sector_point_template<real_point3d> const *>(tag_block_get_element_with_size(&dumpling.sectors[_scenario_dumpling_sector_inner], inner_index, sizeof(s_sector_point_template<real_point3d>)));
            inner_points[inner_index].x = sector_point->point.x;
            inner_points[inner_index].y = sector_point->point.y;
        }

        c_static_stack<real_point2d, 32> outer_points;
        outer_points.resize(dumpling.sectors[_scenario_dumpling_sector_outer].count);
        for (long outer_index = 0; outer_index < dumpling.sectors[_scenario_dumpling_sector_outer].count; outer_index++)
        {
            s_sector_point_template<real_point3d> const * sector_point = static_cast<s_sector_point_template<real_point3d> const *>(tag_block_get_element_with_size(&dumpling.sectors[_scenario_dumpling_sector_outer], outer_index, sizeof(s_sector_point_template<real_point3d>)));
            outer_points[outer_index].x = sector_point->point.x;
            outer_points[outer_index].y = sector_point->point.y;
        }

        if (point.z > scenario_dumpling_get_top(dumpling))
        {
            *weight = 0.0f;
            result = true;
        }
        else if (point.z < scenario_dumpling_get_bottom(dumpling))
        {
            *weight = 0.0f;
            result = true;
        }
        else
        {
            real_point2d point2d;
            point2d.x = point.x;
            point2d.y = point.y;

            if (point_in_polygon2d(&point2d, outer_points.count(), outer_points.get_elements()))
            {
                real_point2d outer_closest_point;
                if (polygon2d_find_closest_point(outer_points.get_elements(), (short)outer_points.count(), &point2d, &outer_closest_point, NULL, NULL))
                {
                    if (point_in_polygon2d(&point2d, inner_points.count(), inner_points.get_elements()))
                    {
                        *weight = 1.0f;
                        result = true;
                    }
                    else
                    {
                        real_point2d inner_closest_point;
                        if (polygon2d_find_closest_point(inner_points.get_elements(), (short)inner_points.count(), &point2d, &inner_closest_point, NULL, NULL))
                        {
                            vector2d outer_delta;
                            vector2d to_inner;

                            vector_from_points2d(&point2d, &outer_closest_point, &outer_delta);
                            vector_from_points2d(&point2d, &inner_closest_point, &to_inner);
                            real outer_edge_distance = magnitude2d(&outer_delta);
                            real inner_edge_distance = magnitude2d(&to_inner);
                            *weight = outer_edge_distance / (inner_edge_distance + outer_edge_distance);
                            result = true;
                        }
                    }
                }
            }
            else
            {
                *weight = 0.0f;
                result = true;
            }
        }
    }

    return result;
}

void scenario_dumpling_postprocess(s_scenario_dumpling * dumpling)
{
    real_point3d centroid;
    real total_weight;

    centroid.x = 0.0f;
    centroid.y = 0.0f;
    centroid.z = 0.0f;
    total_weight = 0.0f;

    bool has_outer_points = dumpling->sectors[_scenario_dumpling_sector_outer].count > 0;
    if (has_outer_points)
    {
        for (long point_index = 0; point_index < dumpling->sectors[_scenario_dumpling_sector_outer].count; point_index++)
        {
            s_sector_point_template<real_point3d> * sector_point = scenario_dumpling_get_sector_point(*dumpling, _scenario_dumpling_sector_outer, point_index);
            real_point3d point = sector_point->point;
            centroid.x += point.x;
            centroid.y += point.y;
            centroid.z += point.z;
            total_weight += 1.0f;
        }
        centroid.x /= total_weight;
        centroid.y /= total_weight;
        centroid.z /= total_weight;
    }
    dumpling->center = centroid;

    real max_distance_squared = 0.0f;
    if (has_outer_points)
    {
        for (long point_index = 0; point_index < dumpling->sectors[_scenario_dumpling_sector_outer].count; point_index++)
        {
            s_sector_point_template<real_point3d> * sector_point = scenario_dumpling_get_sector_point(*dumpling, _scenario_dumpling_sector_outer, point_index);
            real_point3d sector_position = sector_point->point;
            real distance_squared = distance_squared3d(&sector_position, &dumpling->center);
            if (distance_squared > max_distance_squared)
            {
                max_distance_squared = distance_squared;
            }
        }
    }

    real height = MAX(dumpling->height, dumpling->sink);
    dumpling->radius_squared = max_distance_squared + height * height;
}

real scenario_dumpling_get_weight(s_scenario_dumpling const & dumpling, real t)
{
    return (dumpling.maximum_weight - dumpling.minimum_weight) * t + dumpling.minimum_weight;
}

void render_debug_weather_dumplings(void)
{
    argb_color const * color = global_real_argb_red;
    argb_color const * floor_color = global_real_argb_blue;

    if (g_render_debug_weather_dumplings && global_scenario_get()->weather_dumplings.count > 0)
    {
        c_real_sector_accessor accessor;
        for (long dumpling_index = 0; dumpling_index < global_scenario_get()->weather_dumplings.count; dumpling_index++)
        {
            s_scenario_dumpling * dumpling = static_cast<s_scenario_dumpling *>(tag_block_get_element_with_size(&global_scenario_get()->weather_dumplings, dumpling_index, sizeof(s_scenario_dumpling)));
            for (long sector_index = 0; sector_index < k_scenario_dumpling_sector_count; sector_index++)
            {
                render_sector_hint(&dumpling->sectors[sector_index], color, floor_color, 0.0f, dumpling->height, dumpling->sink, 0.0f, &accessor);
            }
        }
    }
}

void render_debug_atmosphere_dumplings(void)
{
    argb_color const * color = global_real_argb_red;
    argb_color const * floor_color = global_real_argb_blue;

    if (g_render_debug_atmosphere_dumplings && global_scenario_get()->atmosphere_dumplings.count > 0)
    {
        c_real_sector_accessor accessor;
        for (long dumpling_index = 0; dumpling_index < global_scenario_get()->atmosphere_dumplings.count; dumpling_index++)
        {
            s_scenario_dumpling * dumpling = static_cast<s_scenario_dumpling *>(tag_block_get_element_with_size(&global_scenario_get()->atmosphere_dumplings, dumpling_index, sizeof(s_scenario_dumpling)));
            for (long sector_index = 0; sector_index < k_scenario_dumpling_sector_count; sector_index++)
            {
                render_sector_hint(&dumpling->sectors[sector_index], color, floor_color, 0.0f, dumpling->height, dumpling->sink, 0.0f, &accessor);
            }
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_struct_definition scenario_dumpling_struct; // "?scenario_dumpling_struct@@3Us_tag_struct_definition@@A"
// struct s_tag_struct_definition scenario_atmosphere_dumpling_block_struct_definition; // "?scenario_atmosphere_dumpling_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition scenario_atmosphere_dumpling_block; // "?scenario_atmosphere_dumpling_block@@3Us_tag_block_definition@@A"
// struct s_tag_block_definition scenario_weather_dumpling_block; // "?scenario_weather_dumpling_block@@3Us_tag_block_definition@@A"
// struct s_tag_struct_definition scenario_weather_dumpling_block_struct_definition; // "?scenario_weather_dumpling_block_struct_definition@@3Us_tag_struct_definition@@A"
