#pragma once
#ifndef __RENDER_METHOD_SUBMIT_H__
#define __RENDER_METHOD_SUBMIT_H__

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\render\render_information.h"

/* ---------- constants */

/* ---------- definitions */

class c_render_method;

typedef float (*shader_context_function)(long, long, long);

/* ---------- prototypes */

extern bool render_method_submit(
    long render_method_context_tag_index,
    c_render_method const * render_method,
    e_vertex_type vertex_type,
    e_transfer_vector_vertex_types prt_vertex_type,
    e_entry_point entry_point);
extern void render_method_submit_data(long bsp_index, s_shader_extern_info const * extern_info);
extern void render_method_submit_dynamic_cubemap(long sampler_index, long cubemap_index, long bsp_index);
extern void render_method_submit_data(
    bool valid,
    long structure_bsp_index,
    s_cluster_reference lightmap_cluster_reference,
    long lightmap_instance_index,
    float cubemap_blend_factor,
    unsigned long const * change_colors,
    long context,
    shader_context_function context_interface);
extern void render_method_submit_valid(bool valid);
extern void render_method_submit_invalidate_cache(void);
extern bool render_method_submit_set_texture(long sampler_index, long bitmap_tag_index, long bitmap_index);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_METHOD_SUBMIT_H__

