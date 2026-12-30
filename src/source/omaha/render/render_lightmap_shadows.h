#pragma once
#ifndef __RENDER_LIGHTMAP_SHADOWS_H__
#define __RENDER_LIGHTMAP_SHADOWS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- definitions */

enum e_output_user_index;
struct s_oriented_bounding_box;
struct light_geometry;

class c_lightmap_shadows_view
{
public:
    static void object_shadow_get_potential_bounds(real_point3d const * center, float radius, real_point3d * shadow_center, float * shadow_radius);
    static bool object_shadow_visible(long object_index, s_oriented_bounding_box * obb, light_geometry * geometry);
    static bool g_debug_shadow_screenspace;
    static c_lightmap_shadows_view * get(void) { return &g_lightmap_shadows_view; }
    void render(e_output_user_index output_user_index, long player_window_index);
protected:
    static c_lightmap_shadows_view g_lightmap_shadows_view;
};

#endif // __RENDER_LIGHTMAP_SHADOWS_H__
