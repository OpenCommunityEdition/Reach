#pragma once
#ifndef __RASTERIZER_DYNAMIC_RENDER_TARGETS_H__
#define __RASTERIZER_DYNAMIC_RENDER_TARGETS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\rasterizer\rasterizer_textures.h"

/* ---------- constants */

enum e_render_target_type
{
    _dynamic_render_target_type_code = 4,
};

/* ---------- definitions */

struct D3DSurface;
struct s_data_array;

struct s_dynamic_render_target
{
    short identifier;
    long frame_allocated;
    e_render_target_type target_type;
    c_rasterizer_texture_ref accumulation_texture;
    c_rasterizer_texture_ref albedo_texture;
    c_rasterizer_texture_ref normal_texture;
    c_rasterizer_texture_ref depth_texture;
    D3DSurface * accumulation_surface;
    D3DSurface * albedo_surface;
    D3DSurface * normal_surface;
    D3DSurface * depth_stencil_surface;
    char name[256];
};

class c_dynamic_render_targets
{
public:
    enum
    {
        k_maximum_dynamic_render_targets = 6,
    };

    static void shell_initialize(void);
    static void initialize(void);
    static void dispose(void);
    static void shell_dispose(void);
    static void idle(void);
    static long allocate_target(e_render_target_type target_type, long width, long height, long target_handle, long frame_index, char const * name);
    static bool target_allocated(e_render_target_type target_type);
    static long get_target_index_from_type(e_render_target_type target_type);
    static s_dynamic_render_target * get_target_from_target_type(e_render_target_type target_type);
    static s_dynamic_render_target * get_target(long target_handle);
    static void allocate_global_temporary_buffers(void);

private:
    static s_static_array<long, k_maximum_dynamic_render_targets> m_used_targets;
    static s_data_array * m_targets;
    static long allocated_flags;
};

/* ---------- prototypes */

/* ---------- globals */

extern D3DSurface * x_global_accumulation_surface;
extern D3DSurface * x_global_normal_surface;
extern D3DSurface * x_global_albedo_surface;
extern D3DSurface * x_global_depth_stencil_surface;

extern c_rasterizer_texture_ref x_global_depth_texture;
extern c_rasterizer_texture_ref x_global_accumulation_texture;
extern c_rasterizer_texture_ref x_global_albedo_texture;
extern c_rasterizer_texture_ref x_global_normal_texture;

/* ---------- public code */

#endif // __RASTERIZER_DYNAMIC_RENDER_TARGETS_H__

