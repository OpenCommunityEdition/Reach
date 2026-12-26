#pragma once
#ifndef __MODEL_SKINNING_H__
#define __MODEL_SKINNING_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_maximum_model_skinning_matrices = 1375,
};

/* ---------- definitions */

struct s_model_skinning_matrix
{
    vector4d x; // 0x00
    vector4d y; // 0x10
    vector4d z; // 0x20
};

struct s_model_skinning_region
{
    short first_matrix_index;    // 0x00
    unsigned short matrix_count; // 0x02
};

struct s_model_skinning
{
    unsigned short base_node_matrix_count; // 0x00
    unsigned short region_count;           // 0x02
    s_model_skinning_region instance_region; // 0x04
    s_model_skinning_region regions[16];   // 0x08
    s_model_skinning_matrix matrices[k_maximum_model_skinning_matrices]; // 0x48
};

struct s_model_node_map_node
{
    long name;                // 0x00
    short base_node_index;    // 0x04
    unsigned char pad6[2];    // 0x06
};

/* ---------- prototypes */

extern long render_model_get_skinning_matrix_count(long render_model_index, unsigned char const * region_mesh_indices);
extern long imposter_model_get_skinning_matrix_count(long imposter_model_index);
extern long render_model_get_skinning_size_in_bytes(long skinning_matrix_count);
extern long render_model_build_skinning_for_base_nodes(long render_model_index, real_matrix4x3 const * object_node_matrices, s_model_skinning_matrix * base_node_matrices);
extern void render_model_build_skinning_for_node_map(long render_model_index, real_matrix4x3 const * object_node_matrices, s_model_node_map_node const * node_map, long node_map_count, s_model_skinning * skinning);
extern void render_model_build_skinning(long object_index, long render_model_index, real_matrix4x3 const * input_object_node_matrices, unsigned char const * region_mesh_indices, bool first_person, bool use_render_time_node_matrices, long expected_total_matrix_count, s_model_skinning * skinning);
extern s_model_skinning_matrix const * model_skinning_get_region_matrices(s_model_skinning const * skinning, long region_index, long * count);
extern s_model_skinning_matrix const * model_skinning_get_rigid_region_matrix(s_model_skinning const * skinning, long region_index);
extern s_model_skinning_matrix const * model_skinning_get_region_node_matrix(s_model_skinning const * skinning, long region_index, long region_node_index, real_matrix4x3 * result);
extern s_model_skinning_matrix const * model_skinning_get_instance_node_matrix(s_model_skinning const * skinning, long node_index, real_matrix4x3 * result);
extern s_model_skinning_matrix const * model_skinning_get_node_matrix(s_model_skinning const * skinning, long node_index, real_matrix4x3 * result);
extern s_model_skinning_matrix * model_skinning_get_node_matrix_modifiable(s_model_skinning * skinning, long node_index, real_matrix4x3 * result);
extern void model_skinning_inverse_transform_normal(s_model_skinning const * skinning, long node_index, vector3d const * normal, vector3d * result);
extern void model_skinning_inverse_transform_point(s_model_skinning const * skinning, long node_index, real_point3d const * point, real_point3d * result);
extern void model_skinning_transform_normal(s_model_skinning const * skinning, long node_index, vector3d const * normal, vector3d * result);
extern void model_skinning_transform_point(s_model_skinning const * skinning, long node_index, real_point3d const * point, real_point3d * result);
extern void model_skinning_build_blended_matrix(s_model_skinning const * skinning, unsigned char const * node_indices, float const * node_weights, long node_index_count, real_matrix4x3 * result);

/* ---------- globals */

extern bool debug_render_model_skinning_disable;

/* ---------- public code */

#endif // __MODEL_SKINNING_H__

