/* ---------- headers */

#include "omaha/render/render_sky.h"

#include "omaha/cseries/location.h"

/* ---------- public code */

// In this build neither sky setup entry point performs any work.
void c_sky_renderer::setup_sky_ravi_constants(void)
{
}

bool render_sky_cluster_is_visible_sky_cluster(s_cluster_reference cluster_reference)
{
    return false;
}

bool render_sky_modify_node_matrices(vector3d const *offset, real_matrix4x3 const *object_matrix, real_matrix4x3 *node_matrices, long node_count)
{
    return true;
}

void render_sky_prepare_for_window(void)
{
}

float render_sky_get_scale(void)
{
    return 1.0f;
}
