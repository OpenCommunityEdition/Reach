#ifndef __CLUSTER_MARKER_H__
#define __CLUSTER_MARKER_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"
#include "omaha\math\xboxmath_collision.h"

/* ---------- constants */

/* ---------- definitions */

class c_cluster_globals
{
public:
    void begin(bool mark_portals);
    void end(void);
    bool mark(long packed_cluster_reference);
    bool unmarked(long packed_cluster_reference);

private:
    bool m_marking_clusters;
    bool m_marking_portals;
    unsigned char m_cluster_marker;
    unsigned char m_portal_marker;
    unsigned char m_cluster_markers[16 * 255];
    unsigned char m_portal_markers[16 * 1024];
};

template<typename t_type>
t_type other_index(t_type const * indices, t_type index)
{
    return indices[0] == index ? indices[1] : indices[0];
}

/* ---------- prototypes */

struct cluster_portal;
struct s_game_cluster_bit_vectors;

extern c_cluster_globals * get_cluster_globals(void);
extern c_cluster_globals * get_cluster_globals_unsafe(void);
extern bool structure_cluster_mark(s_cluster_reference cluster_reference);
extern bool structure_cluster_mark(long packed_cluster_reference);
extern bool structure_cluster_unmarked(long packed_cluster_reference);
extern bool sphere_intersects_cluster_portal_internal(cluster_portal const * portal, plane3d const * planes, long plane_count, real_point3d const * center, float radius);
extern long structure_clusters_in_bitvector(s_game_cluster_bit_vectors const * cluster_bitvector, long maximum_count, short * intersected_references, long * out_actual_cluster_count);
extern long structure_clusters_in_sphere(s_cluster_reference cluster_reference, real_point3d const * position, float radius, long maximum_count, s_cluster_reference * intersected_references, long * out_actual_cluster_count);
extern long structure_clusters_in_sphere(s_cluster_reference cluster_reference, real_point3d const * position, float radius, long maximum_count, short * intersected_references, long * out_actual_cluster_count);
extern bool structure_cluster_unmarked(s_cluster_reference cluster_reference);
extern long structure_clusters_in_cone(s_cluster_reference cluster_reference, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, long maximum_count, s_cluster_reference * intersected_references, long * out_actual_cluster_count);
extern long structure_clusters_in_cone(s_cluster_reference cluster_reference, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, long maximum_count, short * intersected_references, long * out_actual_cluster_count);
extern long structure_clusters_in_cone(s_cluster_reference cluster_reference, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, XMVECTOR const * planes, long maximum_count, short * intersected_references, long * out_actual_cluster_count);
extern float structure_find_closest_cluster_distance_by_seams(s_cluster_reference const origin, real_point3d const * position, long * equivalency_classes, s_cluster_reference cluster_reference);
extern long cluster_reference_to_flat_index(s_cluster_reference cluster_reference);
extern void structure_compute_cluster_distances(s_cluster_reference origin, real_point3d const * position, long cluster_count, s_cluster_reference * cluster_references, float * out_cluster_distances);

extern void structure_cluster_marker_begin(bool clear_markers);
extern void structure_cluster_marker_end(void);
extern long structure_clusters_in_cone(s_cluster_reference cluster_reference, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, XMVECTOR const * planes, long maximum_cluster_count, s_cluster_reference * cluster_references, long * intersected_portal_count);
extern bool sphere_intersects_cluster_portal(long structure_bsp_index, long portal_index, real_point3d const * center, float radius);

/* ---------- globals */

/* ---------- public code */

#endif // __CLUSTER_MARKER_H__

