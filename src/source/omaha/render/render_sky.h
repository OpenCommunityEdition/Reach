#pragma once
#ifndef __RENDER_SKY_H__
#define __RENDER_SKY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_cluster_reference;
union vector3d;
struct real_matrix4x3;

class c_sky_renderer
{
public:
    static void setup_sky_ravi_constants(void);
};

/* ---------- prototypes */

extern bool render_sky_cluster_is_visible_sky_cluster(s_cluster_reference cluster_reference);
extern bool render_sky_modify_node_matrices(vector3d const *offset, real_matrix4x3 const *object_matrix, real_matrix4x3 *node_matrices, long node_count);
extern void render_sky_prepare_for_window(void);
extern float render_sky_get_scale(void);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_SKY_H__

