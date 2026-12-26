#pragma once
#ifndef __RENDER_MESH_H__
#define __RENDER_MESH_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_specialized_render
{
    _specialized_render_fur_base = 2,
    _specialized_render_fur_mask = 3,
};

enum e_lightmap_availability_setting
{
    _lightmap_availability_default = 0,
    _lightmap_availability_none = 0,
};

enum e_lighting_policy_modifier
{
    _lighting_policy_modifier_default = 0,
    _lighting_policy_modifier_none = 0,
};

/* ---------- definitions */

enum e_pass;
struct s_render_geometry;
struct s_mesh;
struct s_part;
struct geometry_material;
struct s_tag_reference;
struct s_compression_info;

/* ---------- prototypes */

extern void render_mesh_submit_compression(s_compression_info const * compression_info);
extern void render_mesh_submit_matrices(real_matrix4x3 const * matrices, long matrix_count);
extern bool part_is_renderable(s_part const * part, geometry_material const * materials, long material_count);

extern void render_mesh_part(
    s_render_geometry const * render_geometry,
    s_mesh const * mesh,
    s_part const * part,
    e_pass pass,
    unsigned long const * constant_buffer,
    s_tag_reference const * render_method,
    e_lightmap_availability_setting lightmap_availability,
    e_lighting_policy_modifier lighting_policy_modifier,
    bool disable_depth_bias,
    bool const disable_alpha_test,
    long node_index);

/* ---------- globals */

extern bool render_tessellated_mesh_enabled;

/* ---------- public code */

#endif // __RENDER_MESH_H__
