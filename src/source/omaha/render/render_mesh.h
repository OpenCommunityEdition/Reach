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
enum e_entry_point;
struct s_render_geometry;
struct s_mesh;
struct s_part;
struct geometry_material;
struct s_tag_reference;
struct s_compression_info;
struct s_compression_optimized_info;
struct s_model_skinning_matrix;
struct s_shader_extern_info;
struct s_subpart;
struct D3DDevice;
class c_rasterizer_vertex_buffer;

#ifdef __RENDER_MESH_IMPLEMENTATION__
enum e_pass
{
    _pass_default = 0,
    _pass_albedo = 1,
    _pass_static_lighting = 2,
    _pass_shadow_generate = 3,
    _pass_shadow_apply = 4,
    _pass_dynamic_lighting = 5,
    _pass_single_pass_lighting = 6,
    _pass_7 = 7,
    _pass_active_camo = 8,
    _pass_water_tessellation = 9,
    _pass_water_shading = 10,
    _pass_shadow_generate_11 = 11,
};
#endif

enum e_mesh_lighting_policy
{
    _mesh_lighting_policy_vertex_color = 0,
    _mesh_lighting_policy_single_probe = 1,
    _mesh_lighting_policy_prt_ambient = 2,
    k_number_of_lighting_policies = 3,
};

enum e_part_flags
{
    _part_is_water_surface = 0,
};

class c_gpu_scratch_buffer
{
public:
    c_gpu_scratch_buffer(void);
    bool initialize(void);
    bool is_initialized(void) const;
    void * get_buffer_address(void);
    c_rasterizer_vertex_buffer * get_vertex_buffer(void);

private:
    void * m_physical_memory_pool;
    void * m_physical_memory_usable_address;
    unsigned char m_vertex_buffer_storage[12];
    unsigned char m_d3d_vertex_buffer_storage[28];
};

class c_fast_constant_setter
{
public:
    c_fast_constant_setter(long start_register, long register_count, bool vertex_shader);
    void mark_dirty(D3DDevice * device);
    void set_single_vertex_shader_constant_without_dirty(D3DDevice * device, long register_index, float x, float y, float z, float w);
    void set_single_vertex_shader_constant_vector_without_dirty(D3DDevice * device, long register_index, vector4d const * value);

private:
    unsigned __int64 m_mask;
    unsigned long m_tag_index;
};

struct s_compression_shader_constants
{
    vector4d position_scale;
    vector4d position_offset;
    vector4d texcoord_bounds;
};

/* ---------- prototypes */

extern void render_mesh_submit_compression(s_compression_info const * compression_info);
extern void render_mesh_submit_matrices(real_matrix4x3 const * matrices, long matrix_count);
extern bool part_is_renderable(s_part const * part, geometry_material const * materials, long material_count);
extern void real_matrix4x3_to_s_model_skinning_matrix(s_model_skinning_matrix * destination, real_matrix4x3 const * source);
extern void s_model_skinning_matrix_to_real_matrix4x3(real_matrix4x3 * destination, s_model_skinning_matrix const * source);
extern void render_mesh_submit_compression_instance_optimized(s_compression_optimized_info const * compression_info);
extern void render_mesh_submit_compression_with_constant_scale(s_compression_info const * compression_info, float scale);
extern void render_mesh_submit_rigid_matrix(real_matrix4x3 const * matrix);
extern bool part_is_renderable_inline(s_part const * part);
extern void render_mesh_submit_skinning(s_model_skinning_matrix const * matrices, long matrix_count);
extern void render_dynamic_mesh(void const * vertices, long primitive_count, long render_method_index, long pass, long cull_mode, s_shader_extern_info const * extern_info, bool triangle_strip);
extern void render_mesh_part_default(s_render_geometry const * geometry, s_mesh const * mesh, s_part const * part, e_entry_point entry_point, e_pass pass, unsigned long const * visibility_mask, s_tag_reference const * render_method, long subpart_offset);
extern bool is_tessellateable_mesh_part(s_render_geometry const * geometry, s_mesh const * mesh, s_part const * part, geometry_material const * materials);
extern void render_mesh_tessellated_region(s_render_geometry const * geometry, s_mesh const * mesh, s_part const ** const parts, short part_count, e_entry_point entry_point, geometry_material const * materials, float tessellation_factor);
extern e_entry_point select_mesh_entry_point_for_pass(s_mesh const * mesh, e_pass pass, e_lightmap_availability_setting lightmap_availability, e_lighting_policy_modifier lighting_policy_modifier);
extern e_entry_point select_entry_point_for_pass(e_pass pass, e_lighting_policy_modifier lighting_policy_modifier);
extern void render_mesh_part_imposter(s_render_geometry const * geometry, s_mesh const * mesh, s_part const * part, bool has_alpha);
extern void render_mesh_part_instance_imposter(s_render_geometry const * geometry, s_mesh const * mesh, s_part const * part);
extern void render_mesh_subpart_instance_imposter(s_render_geometry const * geometry, s_mesh const * mesh, s_subpart const * subpart);
extern void render_mesh_part_no_material(s_render_geometry const * geometry, s_mesh const * mesh, s_part const * part, unsigned long const * visibility_mask);
extern void begin_render_mesh_part_only(void);
extern void end_render_mesh_part_only(void);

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
extern bool g_use_single_pass_rendering;
extern bool g_render_debug_foliage_enable;
extern bool g_imposter_cache_build;
extern bool g_imposter_capturing;
extern bool render_tessellated_wireframe_enabled;
extern bool g_force_single_pass_rendering;
extern bool g_disable_prt;
extern bool g_force_render_lightmap_mesh;
extern bool g_render_mesh_part_only;
extern bool g_render_state_cache_should_be_invalidated;
extern bool g_disable_render_state_cache_optimization;
extern c_gpu_scratch_buffer g_gpu_scratch_buffer;

/* ---------- public code */

#endif // __RENDER_MESH_H__
