#pragma once
#ifndef __VISIBILITY_PROJECTIONS_AND_VOLUMES_H__
#define __VISIBILITY_PROJECTIONS_AND_VOLUMES_H__

/* ---------- headers */

#include "omaha\visibility\visibility.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool visibility_volume_build(visibility_projection const * projection, long projection_index, real_rectangle2d const * frustum_bounds, visibility_volume * volume);
extern bool visibility_volumes_intersect(visibility_projection const * light_projection, visibility_volume const * light_volume, visibility_projection const * camera_projection, visibility_volume const * camera_volume, visibility_volume_intersection * output_intersection, bool create_convex_hull);
extern bool visibility_region_test_sphere(s_visibility_region const * region, long region_cluster_index, real_point3d const * bounding_center, float bounding_radius, bool * fully_contained);
extern bool visibility_region_test_box(s_visibility_region const * region, long region_cluster_index, real_rectangle3d const * bounding_box, bool test_frustum_against_cube);
extern bool visibility_project_sphere(visibility_projection const * projection, real_point3d const * center, float radius, real_rectangle3d * projected_bounds);
extern bool visibility_project_box(visibility_projection const * projection, real_rectangle3d const * bound, real_rectangle3d * projected_bounds);
extern bool visibility_project_connected_points_clipped(visibility_projection const * projection, float const k_near_plane_offset, real_point3d const * k_world_volume_points, long const k_world_volume_points_count, real_point3d * clipped_projected_point_cloud_out, short * clipped_projected_point_cloud_out_count, long const k_max_clipped_points_out, real_rectangle3d * projected_bounds, bool clip_near_plane, bool clip_far_plane, bool clip_output_points_to_projection);
extern bool visibility_draw_projected_box(visibility_projection const * projection, real_rectangle3d const * projected_bounds, argb_color const * color);
extern real_rectangle2d * real_rectangle2d_scale_about_origin(real_rectangle2d const * rectangle, float scale, real_rectangle2d * result);

/* ---------- globals */

/* ---------- public code */

#endif // __VISIBILITY_PROJECTIONS_AND_VOLUMES_H__

