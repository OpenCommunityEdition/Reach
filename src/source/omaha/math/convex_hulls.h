#pragma once
#ifndef __CONVEX_HULLS_H__
#define __CONVEX_HULLS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct geosphere
{
    short segment_count;
    real_point3d * vertices;
    short * triangle_strip_vertex_indices;
    short vertex_count;
    short triangle_count;
    short triangle_strip_count;
};

/* ---------- prototypes */

extern geosphere * geosphere_new(short segment_count);
extern void geosphere_dispose(geosphere * sphere);
extern bool convex_hull2d_test_circle(short vertex_count, real_point2d const * vertices, real_point2d const * center, float radius);

extern long convex_hull2d_create_from_points3d(long point_count, real_point3d const * points, real_point2d * hull_points);

/* ---------- globals */

/* ---------- public code */

#endif // __CONVEX_HULLS_H__

