#pragma once
#ifndef __RENDER_LIGHTMAP_SHADOWS_H__
#define __RENDER_LIGHTMAP_SHADOWS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- definitions */

struct s_oriented_bounding_box;
struct light_geometry;

class c_lightmap_shadows_view
{
public:
    static void object_shadow_get_potential_bounds(real_point3d const * center, float radius, real_point3d * shadow_center, float * shadow_radius);
    static bool object_shadow_visible(long object_index, s_oriented_bounding_box * obb, light_geometry * geometry);
    static bool g_debug_shadow_screenspace;
};

#endif // __RENDER_LIGHTMAP_SHADOWS_H__
