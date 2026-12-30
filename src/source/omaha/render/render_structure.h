#pragma once
#ifndef __RENDER_STRUCTURE_H__
#define __RENDER_STRUCTURE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_render_geometry;
struct s_mesh;
struct s_part;
enum e_pass;

class c_structure_renderer
{
public:
    static void render_occlusions(void);
    static void render_rain_occluder_instance_mesh_part(s_render_geometry const * geometry, s_mesh const * mesh, s_part const * part, struct s_tag_reference const * material, e_pass pass, long design_index, long instance_index);
    static void reset_per_view(void);
    static void reset(void);
    static void render_z_prepass(void);
    static void render_albedo(void);
    static void render_instance_occlusion_boxes(long player_window_index);
    static void render_single_pass_lighting(void);
    static void render_static_lighting(void);
    static void render_decorators(void);
    static bool lightmaps_available(long bsp_index);
    static void render_instance_direct(long bsp_index, long instance_index, e_pass pass, bool alpha_test);
    static void render_vertical_rain_sheet_mesh_part(s_render_geometry const * render_geometry, s_mesh const * mesh, s_part const * part, long structure_design_index, long instance_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_STRUCTURE_H__

