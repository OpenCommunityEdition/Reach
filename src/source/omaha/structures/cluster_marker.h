#ifndef __CLUSTER_MARKER_H__
#define __CLUSTER_MARKER_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"
#include "omaha\math\xboxmath_collision.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void structure_cluster_marker_begin(bool clear_markers);
extern void structure_cluster_marker_end(void);
extern long structure_clusters_in_cone(s_cluster_reference cluster_reference, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, XMVECTOR const * planes, long maximum_cluster_count, s_cluster_reference * cluster_references, long * intersected_portal_count);
extern bool sphere_intersects_cluster_portal(long structure_bsp_index, long portal_index, real_point3d const * center, float radius);

/* ---------- globals */

/* ---------- public code */

#endif // __CLUSTER_MARKER_H__

