#ifndef __RASTERIZER_GLOBAL_DEFINITIONS_H__
#define __RASTERIZER_GLOBAL_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    RASTERIZER_GLOBALS_TAG = 'rasg'
};

enum e_global_bitmap_flags
{
    _global_bitmap_dont_load_by_default_bit = 0,
};

/* ---------- definitions */

class c_rasterizer_texture_ref;

struct s_global_bitmaps
{
    long options;
    s_tag_reference bitmap;
};

class c_rasterizer_globals
{
public:
    struct s_explicit_shader
    {
        long name;
        s_tag_reference vertex_shader;
        s_tag_reference pixel_shader;
    };

    enum e_explicit_shader
    {
        _shader_debug = 0,
        _shader_debug2d = 1,
        _shader_copy_scaled = 2,
        _shader_transparent = 20,
        _shader_lens_flare = 46,
        _shader_rigid_world_geometry = 156,
        _shader_lens_flare_debug = 157,
        _shader_contrail_spawn = 43,
        _shader_contrail_update = 44,
        _shader_particle_spawn = 45,
        _shader_particle_update = 46,
        _shader_beam_update = 69,
        _shader_debug_beam = 157,
    };

    s_explicit_shader const * get_explicit_shaders(long shader_index) const;
    s_tag_reference const * get_explicit_vertex_shader_ref(long shader_index) const;
    s_tag_reference const * get_explicit_pixel_shader_ref(long shader_index) const;
    static char const * get_explicit_shader_name(long shader_index);
    static bool rasterizer_globals_postprocess(long tag_index, bool new_tag);

    long const get_default_texture_ref_count(void) const
    {
        return m_default_bitmaps.count;
    }

    s_tag_reference const * get_default_texture_ref(long index) const;

    enum e_material_texture
    {
        _material_texture_imposter_default = 0,
    };

    s_tag_reference const * get_material_texture_ref(e_material_texture index)
    {
        if (!(index >= 0 && index <= m_material_textures.count - 1) &&
            !assert_handle(
                "index >= 0 && index <= m_material_textures_refs.count-1",
                "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_global_definitions.h",
                432))
        {
            if (assert_is_debugger_present())
            {
                __debugbreak();
            }
            else
            {
                assert_halt();
            }
        }
        return (s_tag_reference const *)tag_block_get_element_with_size(&m_material_textures, index, sizeof(s_tag_reference));
    }

    c_rasterizer_texture_ref const get_default_texture_rasterizer_texture_ref(long index) const;
    s_tag_reference const * get_default_performance_throttles_ref(void) const;
    friend void update_motion_blur_globals(c_rasterizer_globals * globals);

private:
    union
    {
    unsigned char m_pad_00[0x58];
        struct
        {
            s_tag_block m_default_bitmaps;
            s_tag_block m_material_textures;
            s_tag_reference m_default_vertex_shader;
            s_tag_reference m_default_pixel_shader;
            s_tag_block m_explicit_shaders;
            s_tag_block m_atmosphere_lookup_tables;
            long m_max_vs_gprs;
            long m_max_ps_gprs;
        };
    };
    s_tag_reference m_default_performance_throttles;
    s_tag_reference m_vision_mode_settings;
    s_tag_reference m_cheap_particle_type_library;
    s_tag_reference m_emblem_library;
    float m_max_blur;
    float m_blur_scale;
    float m_center_falloff_x;
    float m_center_falloff_y;
    float m_expected_dt;
    float m_cheap_albedo_blend;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline s_tag_reference const * c_rasterizer_globals::get_default_texture_ref(long index) const
{
    if (!(index >= 0 && index <= m_default_bitmaps.count - 1) &&
        !assert_handle(
            "index >= 0 && index <= m_default_textures_refs.count-1",
            "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_global_definitions.h",
            402))
    {
        if (assert_is_debugger_present())
        {
            __debugbreak();
        }
        else
        {
            assert_halt();
        }
    }
    s_global_bitmaps * element = static_cast<s_global_bitmaps *>(tag_block_get_element_with_size(&m_default_bitmaps, index, sizeof(s_global_bitmaps)));
    return &element->bitmap;
}

inline s_tag_reference const * c_rasterizer_globals::get_explicit_vertex_shader_ref(long index) const
{
    s_explicit_shader const * shader = get_explicit_shaders(index);
    assert_decomp(
        shader,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_global_definitions.h",
        473);
    return &shader->vertex_shader;
}

inline s_tag_reference const * c_rasterizer_globals::get_explicit_pixel_shader_ref(long index) const
{
    s_explicit_shader const * shader = get_explicit_shaders(index);
    assert_decomp(
        shader,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_global_definitions.h",
        481);
    return &shader->pixel_shader;
}

#endif // __RASTERIZER_GLOBAL_DEFINITIONS_H__

