#ifndef __RASTERIZER_SHADERS_H__
#define __RASTERIZER_SHADERS_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

enum e_vertex_buffer_usage
{
    _vertex_buffer_usage_standard = 0,
    _vertex_buffer_usage_lightmap_uv = 1,
    _vertex_buffer_usage_vert_color = 2,
    _vertex_buffer_usage_prt = 3,
    _vertex_buffer_usage_instances = 4,
    _vertex_buffer_usage_indices = 5,
    _vertex_buffer_usage_water_indices = 6,
    _vertex_buffer_usage_water_vertex = 7,
    k_number_of_vertex_buffer_usages = 8,
};

enum e_vertex_buffer_declaration;
enum e_vertex_type;
enum e_gpr_allocation
{
    _gpr_allocation_default = 0,
    _gpr_allocation_static_lighting = 2,
    _gpr_allocation_screen_fog = 9,
};
struct s_gpr_allocation;
enum e_transfer_vector_vertex_types;

enum e_entry_point
{
    _entry_point_default = 0,
    _entry_point_albedo = 1,
    _entry_point_static_lighting_default = 2,
    _entry_point_static_lighting_per_pixel = 3,
    _entry_point_static_lighting_per_vertex = 4,
    _entry_point_static_lighting_sh = 5,
    _entry_point_static_lighting_prt_ambient = 6,
    _entry_point_static_lighting_prt_linear = 7,
    _entry_point_static_lighting_prt_quadratic = 8,
    _entry_point_dynamic_lighting = 9,
    _entry_point_shadow_generate = 10,
    _entry_point_shadow_apply = 11,
    _entry_point_active_camo = 12,
    _entry_point_lightmap_debug_mode = 13,
    _entry_point_vertex_color_lighting = 14,
    _entry_point_water_tessellation = 15,
    _entry_point_water_shading = 16,
    _entry_point_dynamic_lighting_cinematic = 17,
    _entry_point_static_lighting_per_pixel_18 = 18,
    _entry_point_static_lighting_per_vertex_19 = 19,
    _entry_point_20 = 20,
    _entry_point_static_lighting_prt_21 = 21,
    _entry_point_22 = 22,
    _entry_point_static_lighting_prt_23 = 23,
};

/* ---------- definitions */

class c_rasterizer_vertex_buffer;
class c_rasterizer_pixel_shader;
class c_rasterizer_vertex_shader;
class c_rasterizer_pixel_shader;
class c_rasterizer_compiled_vertex_shader;
class c_rasterizer_constant_table_definition;
class c_rasterizer_stream_constant;
union vector4d;

class c_rasterizer_shaders
{
public:
    static unsigned long get_stream_from_declaration(e_vertex_buffer_declaration declaration);
    static unsigned long get_stream_from_usage(e_vertex_buffer_usage usage);
    static bool set_vertex_stream(c_rasterizer_vertex_buffer const * stream);
    static bool clear_vertex_stream(c_rasterizer_vertex_buffer const * stream);
    static bool set_vertex_stream_with_offset(c_rasterizer_vertex_buffer const * stream, unsigned long offset_in_bytes);
    static bool set_explicit_shaders(long shader_index, e_vertex_type vertex_type, e_transfer_vector_vertex_types transfer_type, e_entry_point entry_point);
    static void set_vertex_shader_constant(long start_register, long vector_count, vector4d const * constants);
    static void set_vertex_shader_constant_bool(long start_register, long count, int const * data);
    static void set_pixel_shader_constant_int(long start_register, long count, int const * data);
    static void set_pixel_shader_constant_bool(long start_register, long count, int const * data);
    static void begin_vertex_shader_constant(long start_register, long vector_count, vector4d ** constant_address);
    static void end_vertex_shader_constant(void);
    static bool set_vertex_shader(class c_rasterizer_vertex_shader const * vertex_shader, e_vertex_type vertex_type, e_transfer_vector_vertex_types transfer_type, e_entry_point entry_point);
    static class c_rasterizer_constant_table_definition const * get_shader_constant_table(class c_rasterizer_vertex_shader const * vertex_shader, e_platform platform, e_vertex_type vertex_type, e_entry_point entry_point, long register_count);
    static class c_rasterizer_constant_table_definition const * get_shader_constant_table(class c_rasterizer_compiled_vertex_shader const * vertex_shader, e_platform platform);
    static void set_stream(class c_rasterizer_stream_constant * stream, c_rasterizer_vertex_buffer * buffer, unsigned long offset_in_bytes, GPUSURFACESWAP swap, GPUSURFACENUMBER number, GPUCOLORFORMAT format, GPUENDIAN128 endian);
    static bool begin_export(long export_index, c_rasterizer_vertex_buffer * buffer);
    static bool end_export(long export_index, c_rasterizer_vertex_buffer * buffer);
    static void own_vertex_shader_constants(long start_register, long count);
    static void disown_vertex_shader_constants(long start_register, long count);
    static void own_pixel_shader_constants(long start_register, long count);
    static void disown_pixel_shader_constants(long start_register, long count);
    static void begin_pixel_shader_constant(long start_register, long vector_count, vector4d ** constant_address);
    static void end_pixel_shader_constant(void);
    static c_rasterizer_constant_table_definition const * get_shader_constant_table(c_rasterizer_pixel_shader const * shader, e_platform platform, e_entry_point entry_point, long a4);
    static bool set_explicit_pixel_shader(long shader_index, e_entry_point entry_point);
    static e_gpr_allocation get_gprs_allocation(s_gpr_allocation * allocation);
    static e_gpr_allocation set_gprs_allocation(e_gpr_allocation allocation);
    static bool set_pixel_shader(c_rasterizer_pixel_shader const * pixel_shader, e_entry_point entry_point);
    static void update_max_vs_gprs(unsigned long gprs);
    static void update_max_ps_gprs(unsigned long gprs);
    static void set_pixel_shader_constant(long start_register, long vector4f_count, vector4d const * constant_data)
    {
        c_rasterizer::get_device()->SetPixelShaderConstantF(start_register, reinterpret_cast<float const *>(constant_data), vector4f_count);
    }
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_own_shader_constants;

/* ---------- public code */


#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_shaders.h"

inline void c_rasterizer_shaders::own_vertex_shader_constants(long start_register, long count)
{
    assert_tag_debug_untracked_jul_11_2011(233, c_rasterizer::get_device());
    c_rasterizer::get_device()->GpuOwnVertexShaderConstantF(start_register, count);
}

inline void c_rasterizer_shaders::disown_vertex_shader_constants(long start_register, long count)
{
    assert_tag_debug_untracked_jul_11_2011(239, c_rasterizer::get_device());
    c_rasterizer::get_device()->GpuDisownVertexShaderConstantF(start_register, count);
}

inline void c_rasterizer_shaders::own_pixel_shader_constants(long start_register, long count)
{
    assert_tag_debug_untracked_jul_11_2011(264, c_rasterizer::get_device());
    c_rasterizer::get_device()->GpuOwnPixelShaderConstantF(start_register, count);
}

inline void c_rasterizer_shaders::disown_pixel_shader_constants(long start_register, long count)
{
    assert_tag_debug_untracked_jul_11_2011(270, c_rasterizer::get_device());
    c_rasterizer::get_device()->GpuDisownPixelShaderConstantF(start_register, count);
}

inline void c_rasterizer_shaders::begin_pixel_shader_constant(long start_register, long vector_count, vector4d ** constant_address)
{
    assert_tag_debug_untracked_jul_11_2011(276, c_rasterizer::get_device());
    c_rasterizer::get_device()->GpuBeginPixelShaderConstantF4(start_register, reinterpret_cast<XMVECTOR **>(constant_address), vector_count);
    assert_tag_debug_untracked_jul_11_2011(278, constant_address);
}

inline void c_rasterizer_shaders::end_pixel_shader_constant(void)
{
    assert_tag_debug_untracked_jul_11_2011(283, c_rasterizer::get_device());
    c_rasterizer::get_device()->GpuEndPixelShaderConstantF4();
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __RASTERIZER_SHADERS_H__
