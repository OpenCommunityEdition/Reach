#pragma once
#ifndef __RENDER_BBSQUAD_H__
#define __RENDER_BBSQUAD_H__

/* ---------- headers */

#include "omaha\big_battle_squad\big_battle_squad.h"
#include "omaha\rasterizer\rasterizer_geometry.h"

/* ---------- constants */

enum
{
    k_swap_squad_unit_buffer_count = 3,
    k_maximum_bbsquad_count = 32,
    k_maximum_bbsquad_unit_count = 400,
};

/* ---------- definitions */

struct s_lightmap_sample;

struct s_bbsquad_vertex
{
    unsigned short velocity[4];          // 0x00
    real_point3d position;               // 0x08
    float animation_phase;               // 0x14
    unsigned short forward[4];           // 0x18
    unsigned short up[4];                // 0x20
};

struct s_bbsquad_render_buffer
{
    bool valid;                          // 0x000
    long squad_count;                    // 0x004
    s_bbsquad squads[k_maximum_bbsquad_count]; // 0x008
    long unit_count;                     // 0x588
    c_rasterizer_vertex_buffer vertex_buffer;  // 0x58C
};

class c_bbsquad_renderer
{
public:
    static void initialize(void);
    static void dispose(void);
    static void initialize_for_new_map(void);
    static void dispose_from_old_map(void);
    static bool frame_advance(void);
    static bool render(long render_mode);

private:
    static void clear(void);
    static bool render_one_squad_for_xenon(s_bbsquad const * squad, s_lightmap_sample * lightmap_sample);
    static bool render_for_xenon(long render_mode, long squad_count, s_bbsquad const * squads, c_rasterizer_vertex_buffer const * vertex_buffer);
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_render_debug_big_battle_squads;

/* ---------- public code */

#endif // __RENDER_BBSQUAD_H__

