#pragma once
#ifndef __RENDER_TESSELLATION_H__
#define __RENDER_TESSELLATION_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum
{
    k_maximum_tessellated_parts = 256,
    MAXIMUM_MATERIALS_PER_MODEL = 32,
};

/* ---------- definitions */

typedef void (*t_tessellation_render_callback)(
    void const * geometry_data,
    long mesh_index,
    short material_index,
    short * connected_parts,
    long connected_part_count,
    long render_flags);

struct s_tessellated_part_info
{
    t_tessellation_render_callback render_callback;
    void const * geometry_data;
    long mesh_index;
    short material_index;
    short part_index;
    long render_flags;
};

class c_tessellation_renderer
{
public:
    static void reset(void);
    static void unlock(void);
    static void lock(void);
    static bool is_unlocked(void);
    static bool add_element(
        void (*render_callback)(void const *, long, short, short *, long, long),
        void const * geometry_data,
        long mesh_index,
        short material_index,
        short part_index,
        long render_flags);
    static void render(long pass);

private:
    static s_static_array<s_tessellated_part_info, k_maximum_tessellated_parts> m_tessellated_parts;
    static bool m_is_queue_activated;
    static long m_total_part_count;
};

/* ---------- prototypes */

/* ---------- globals */

extern c_tessellation_renderer g_tessellation_renderer;

/* ---------- public code */

#endif // __RENDER_TESSELLATION_H__
