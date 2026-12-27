/* ---------- headers */

#include "graphicslib\camera_space_cubemaps.h"
#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\math\real_math.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\render_methods\render_method_submit.h"

/* ---------- constants */

enum
{
    k_maximum_camera_space_cubemaps = 4,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_dynamic_cubemap_sample * g_active_cubemap;
static c_dynamic_cubemap_sample g_camera_space_cubemaps[k_maximum_camera_space_cubemaps];
static real_point3d g_camera_space_cubemap_positions[k_maximum_camera_space_cubemaps];

/* ---------- public code */

void c_camera_space_cubemaps::initialize(void)
{
    for (long index = 0; index < k_maximum_camera_space_cubemaps; ++index)
    {
        g_camera_space_cubemaps[index].set_defaults();
        g_camera_space_cubemap_positions[index] = *global_origin3d;
    }
}

void c_camera_space_cubemaps::dispose(void)
{
}

void c_camera_space_cubemaps::initialize_for_new_map(void)
{
    for (long index = 0; index < k_maximum_camera_space_cubemaps; ++index)
    {
        g_camera_space_cubemaps[index].set_defaults();
        g_camera_space_cubemap_positions[index] = *global_origin3d;
    }
}

void c_camera_space_cubemaps::dispose_from_old_map(void)
{
    for (long index = 0; index < k_maximum_camera_space_cubemaps; ++index)
    {
        g_camera_space_cubemaps[index].set_defaults();
        g_camera_space_cubemap_positions[index] = *global_origin3d;
    }
}

void c_camera_space_cubemaps::udpate_cubemaps(long view_index)
{
    static unsigned short mtp_index = profiler_get_index("player", "cmaps", _mt_color_visibility);
    c_mtp_profiler_context profiler_context(mtp_index);

    if (!((view_index >= 0) && (view_index < k_maximum_camera_space_cubemaps) ? 1 : 0))
    {
        return;
    }

    render_camera const * camera = c_view_stack::top()->get_render_camera();
    real_point3d const * camera_position = &camera->position;
    g_active_cubemap = &g_camera_space_cubemaps[view_index];
    real_point3d * last_position = &g_camera_space_cubemap_positions[view_index];
    real distance = distance3d(last_position, camera_position);
    if (distance > 0.1f)
    {
        g_active_cubemap->search_for_cubemap_sample(camera_position, 0.1f);
        g_active_cubemap->update_cubemap_sample(distance * 0.5f);
        *last_position = *camera_position;
    }
}

bool c_camera_space_cubemaps::submit_cubemaps_to_shader(void)
{
    bool result = false;
    if (g_active_cubemap != NULL)
    {
        c_dynamic_cubemap_sample * cubemap = g_active_cubemap;
        render_method_submit_dynamic_cubemap(
            16,
            cubemap->m_current.cubemap_bitmap_index,
            cubemap->m_current.cluster_reference.bsp_index);
        render_method_submit_dynamic_cubemap(
            17,
            cubemap->m_previous.cubemap_bitmap_index,
            cubemap->m_previous.cluster_reference.bsp_index);
        vector4d blend_constant = { 0.0f, 0.0f, 0.0f, cubemap->m_blend };
        c_rasterizer_shaders::set_pixel_shader_constant(15, 1, &blend_constant);
        result = true;
    }
    return result;
}

bool c_camera_space_cubemaps::prepare_for_structure_shader(void)
{
    bool result = false;
    if (g_active_cubemap != NULL)
    {
        vector4d blend_constant = { 0.0f, 0.0f, 0.0f, 1.0f };
        c_rasterizer_shaders::set_pixel_shader_constant(15, 1, &blend_constant);
        result = true;
    }
    return result;
}

/* ---------- private code */
