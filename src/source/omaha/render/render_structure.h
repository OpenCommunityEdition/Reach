#pragma once
#ifndef __RENDER_STRUCTURE_H__
#define __RENDER_STRUCTURE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_render_geometry;
struct s_mesh;
struct s_part;

class c_structure_renderer
{
public:
    static void reset(void);
    static void render_vertical_rain_sheet_mesh_part(s_render_geometry const * render_geometry, s_mesh const * mesh, s_part const * part, long structure_design_index, long instance_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_STRUCTURE_H__

