#pragma once
#ifndef __CONVEX_HULLS_H__
#define __CONVEX_HULLS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long convex_hull2d_create_from_points3d(long point_count, real_point3d const * points, real_point2d * hull_points);

/* ---------- globals */

/* ---------- public code */

#endif // __CONVEX_HULLS_H__

