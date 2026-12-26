#pragma once
#ifndef __RENDER_MODELS_H__
#define __RENDER_MODELS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct object_marker
{
    short node_index;
    unsigned char pad2[2];
    real_matrix4x3 node_matrix;
    real_matrix4x3 matrix;
    float radius;
};

struct object_marker_with_direction
{
    short node_index;
    unsigned char pad2[2];
    real_matrix4x3 node_matrix;
    real_matrix4x3 matrix;
    float radius;
    vector3d direction;
};

/* ---------- prototypes */

extern short object_get_local_markers_by_string_id(long object_index, long marker_id, object_marker * markers, short maximum_marker_count);
extern short object_get_markers_by_string_id(long object_index, long marker_id, object_marker * markers, short maximum_marker_count);
extern long render_model_find_marker_group_by_name(long render_model_index, long name);
extern long render_model_get_markers_by_name(long render_model_index, long name, char const * region_permutation_indices, long node_remap_count, long const * node_remapping_table, long node_count, real_matrix4x3 const * node_matrices, bool mirrored_flag, object_marker * markers, long maximum_marker_count);
extern long render_model_get_markers_with_direction_by_name(long render_model_index, long name, char const * region_permutation_indices, long node_remap_count, long const * node_remapping_table, long node_count, real_matrix4x3 const * node_matrices, bool mirrored_flag, object_marker_with_direction * markers, long maximum_marker_count);
extern void render_model_apply_two_bone_ik(long effector_render_model_index, long effector_node_index, real_matrix4x3 const * effector_marker_matrix, real_matrix4x3 const * target_marker_matrix, float scale, long node_matrices_count, real_matrix4x3 * node_matrices, real_point3d const * bend_target);
extern void render_model_apply_three_bone_ik(long effector_render_model_index, long effector_node_index, real_matrix4x3 const * effector_marker_matrix, real_matrix4x3 const * target_marker_matrix, float scale, long node_matrices_count, real_matrix4x3 * node_matrices, real_point3d const * bend_target);

/* ---------- globals */

extern bool debug_render_model_no_geometry;
extern bool debug_render_model_markers;
extern bool debug_render_model_all_costs;
extern bool debug_render_model_geometry_usage;
extern bool debug_render_model_texture_usage;
extern bool debug_render_model_collision_surface_counts;
extern bool debug_render_model_collision_vertex_counts;
extern bool debug_render_model_triangle_counts;
extern bool debug_render_model_vertex_counts;
extern bool debug_render_model_point_counts;
extern bool debug_render_model_nodes_old;
extern bool debug_render_model_nodes;
extern bool debug_render_model_names;

/* ---------- public code */

#endif // __RENDER_MODELS_H__
