#pragma once
#ifndef __IMPOSTER_SNAPSHOT_OBJECT_H__
#define __IMPOSTER_SNAPSHOT_OBJECT_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_render_method_extern
{
    _render_method_extern_texture_lightmap_indirect = 3,
    _render_method_extern_texture_shadow_mask = 27,
};

enum e_vertex_buffer_type_constants
{
    k_maximum_vertex_buffer_usages = 8,
};

/* ---------- definitions */

struct s_rasterizer_game_states
{
    bool planar_fog_enabled;
    bool patchy_fog_enabled;
    bool atmosphere_fog_enabled;
    unsigned char state_padding[5];
    long weather_effect_indices[32];
};

class c_lights_view
{
public:
    struct s_simple_light;
    static void submit_light_draw_list_to_shader(s_simple_light const * lights, long light_count);
};

struct s_skinned_vertex_uncompressed
{
    unsigned short position[3];
    unsigned char texcoord_and_basis[14];
    unsigned char node_indices[4];
    unsigned char node_weights[4];
};

struct s_skinned_vertex_compressed
{
    unsigned long compressed_position;
    unsigned char texcoord_and_basis[12];
    unsigned char node_indices[4];
    unsigned char node_weights[4];
};

struct s_rigid_vertex_uncompressed
{
    unsigned short position[3];
    unsigned char texcoord_and_basis[14];
};

struct s_rigid_vertex_compressed
{
    unsigned long compressed_position;
    unsigned char texcoord_and_basis[12];
};

/* ---------- prototypes */

extern void submit_albedo_and_normal_buffers(void);
extern void render_method_submit_extern_texture_static(e_render_method_extern extern_type);

/* ---------- globals */

extern __declspec(thread) s_rasterizer_game_states * g_rasterizer_game_states;

/* ---------- public code */

#endif // __IMPOSTER_SNAPSHOT_OBJECT_H__


