/* ---------- headers */

#include <xtl.h>

#include "omaha\rasterizer\rasterizer_surface_tiling.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_lut_control.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\xenon\rasterizer_xenon_main.h"

/* ---------- constants */

static char const k_source_file[] = "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_surface_tiling.cpp";

static c_surface_tiling::s_settings const tiling_settings_globals[6] =
{
    { 1152, 720, 1152, 720, 1, 0, { { 0, 0, 1152, 720 } } },
    { 1152, 720, 1152, 360, 2, 1, { { 0, 0, 1152, 360 }, { 0, 360, 1152, 720 } } },
    { 1152, 720, 1152, 180, 4, 2, { { 0, 0, 1152, 180 }, { 0, 180, 1152, 360 }, { 0, 360, 1152, 540 }, { 0, 540, 1152, 720 } } },
    { 1152, 360, 1152, 360, 1, 0, { { 0, 0, 1152, 360 } } },
    { 576,  360, 576,  360, 1, 0, { { 0, 0, 576,  360 } } },
    { 928,  360, 928,  360, 1, 0, { { 0, 0, 928,  360 } } },
};

/* ---------- globals */

bool g_force_buffer_2_frames = true;
bool g_old_buffer_2_frames_setting = true;

/* ---------- public code */

c_surface_tiling::s_settings const * c_surface_tiling::get_settings(e_screen_resolution resolution, e_configuration configuration)
{
    unsigned long index = resolution * k_configuration_count + configuration;
    assert_decomp(index<ARRAYSIZE(tiling_settings_globals), k_source_file, 91);
    return &tiling_settings_globals[index];
}

void c_surface_tiling::update_tiling_configuration(void)
{
    bool update_buffer_2_frames = g_old_buffer_2_frames_setting != g_force_buffer_2_frames;
    if (g_tiling_force_tiling)
    {
        g_tiling_force_tiling = false;
        c_rasterizer::g_device->SetRenderState(D3DRS_BUFFER2FRAMES, get_is_tiling_enabled());
        update_buffer_2_frames = true;
    }

    e_configuration target_configuration = g_configuration_threadsafe;
    if (g_tiling_force_4x_msaa)
    {
        target_configuration = _configuration_2;
    }

    if (g_configuration != target_configuration)
    {
        g_configuration = static_cast<e_configuration>(PIN(target_configuration, _configuration_0, _configuration_0));
        c_rasterizer::g_device->SetRenderState(D3DRS_BUFFER2FRAMES, get_is_tiling_enabled());
        update_buffer_2_frames = true;
    }

    if (update_buffer_2_frames && !get_is_tiling_enabled())
    {
        c_rasterizer::g_device->SetRenderState(D3DRS_BUFFER2FRAMES, g_force_buffer_2_frames);
        g_old_buffer_2_frames_setting = g_force_buffer_2_frames;
    }

    if (c_surface::g_screen_resolution != c_surface::g_screen_resolution_debug)
    {
        c_surface::g_screen_resolution = static_cast<e_screen_resolution>(PIN(c_surface::g_screen_resolution_debug, _screen_resolution_full, _screen_resolution_full));
        c_surface::g_screen_resolution_debug = c_surface::g_screen_resolution;

        D3DPRESENT_PARAMETERS present_parameters;
        get_presentation_parameters(present_parameters);
        switch (c_surface::g_screen_resolution)
        {
        case _screen_resolution_full:
            present_parameters.BackBufferWidth = 1152;
            present_parameters.BackBufferHeight = 720;
            present_parameters.VideoScalerParameters.ScalerSourceRect.x2 = 1152;
            present_parameters.VideoScalerParameters.ScalerSourceRect.y2 = 720;
            c_rasterizer::render_globals.k_render_resolution_x = 1152;
            c_rasterizer::render_globals.k_render_resolution_y = 720;
            break;
        }
        c_rasterizer::g_device->Reset(&present_parameters);
        g_last_LUT_control.buffer_gamma = 0.0f;
    }
}

bool c_surface_tiling::get_is_tiling_enabled(void)
{
    return false;
}

long c_surface_tiling::get_tiling_rect_count(void)
{
    long rect_count = 0;
    {
        s_settings const * settings = get_current_settings();
        rect_count = settings->rect_count;
    }
    return rect_count;
}

int32_point4d const * c_surface_tiling::get_tiling_rects(void)
{
    int32_point4d const * rects = NULL;
    s_settings const * settings = get_current_settings();
    rects = settings->rects;
    assert_decomp(rects, k_source_file, 183);
    return rects;
}

c_surface_tiling::s_settings const * c_surface_tiling::get_current_settings(void)
{
    return get_settings(c_surface::g_screen_resolution, g_configuration);
}

void c_surface_tiling::begin_tiling(void)
{
    vector4d tiling_constants;
    if (get_is_tiling_enabled())
    {
        assert_decomp(c_rasterizer::g_device, k_source_file, 200);
        long rect_count;
        {
            XMVECTOR clear_color = { 0.0f, 0.0f, 0.0f, 0.0f };
            rect_count = get_tiling_rect_count();
            int32_point4d const & rect = *get_tiling_rects();
            c_rasterizer::g_device->BeginTiling(
                D3DTILING_SKIP_FIRST_TILE_CLEAR,
                rect_count,
                reinterpret_cast<D3DRECT const *>(&rect),
                &clear_color,
                1.0f,
                0);

            float tile_width = static_cast<float>(rect.x1 - rect.x0);
            float tile_height = static_cast<float>(rect.y1 - rect.y0);
            tiling_constants.i = 1.0f / tile_width;
            tiling_constants.j = 1.0f / tile_height;
            tiling_constants.k = 0.5f / tile_width;
            tiling_constants.l = 0.5f / tile_height;

            c_rasterizer::g_device->GpuOwnPixelShaderConstantF(static_cast<unsigned long>(-1), 4);
            for (long tile_index = 0; tile_index < rect_count; tile_index++)
            {
                c_rasterizer::g_device->SetPredication(D3DPRED_TILE(tile_index));
                XMVECTOR * constant_data = NULL;
                c_rasterizer::g_device->GpuBeginPixelShaderConstantF4(static_cast<unsigned int>(-1), &constant_data, 4);
                memset(constant_data, 0, sizeof(XMVECTOR) * 4);
                constant_data[0].x = static_cast<float>((&rect)[tile_index].x0);
                constant_data[0].y = static_cast<float>((&rect)[tile_index].y0);
                *reinterpret_cast<vector4d *>(&constant_data[1]) = tiling_constants;
                c_rasterizer::g_device->GpuEndPixelShaderConstantF4();
            }
            c_rasterizer::g_device->SetPredication(0);
        }
    }
}

void c_surface_tiling::end_tiling(void)
{
    if (get_is_tiling_enabled())
    {
        assert_decomp(c_rasterizer::g_device, k_source_file, 289);
        c_rasterizer::g_device->GpuDisownPixelShaderConstantF(static_cast<unsigned long>(-1), 4);
        c_rasterizer::g_device->EndTiling(0, NULL, NULL, NULL, 1.0f, 0, NULL);
        float zero_constant[4] = { 0.0f };
        c_rasterizer::g_device->SetPixelShaderConstantF(static_cast<unsigned int>(-1), zero_constant, 1);
    }
}

void c_surface_tiling::refresh_tiling_render_targets(void)
{
    if (get_is_tiling_enabled())
    {
        D3DSURFACES surfaces;
        c_rasterizer::g_device->GetDepthStencilSurface(&surfaces.pDepthStencilSurface);
        c_rasterizer::g_device->GetRenderTarget(0, &surfaces.pRenderTarget[0]);
        c_rasterizer::g_device->GetRenderTarget(1, &surfaces.pRenderTarget[1]);
        c_rasterizer::g_device->GetRenderTarget(2, &surfaces.pRenderTarget[2]);
        c_rasterizer::g_device->GetRenderTarget(3, &surfaces.pRenderTarget[3]);
        c_rasterizer::g_device->SetSurfaces(&surfaces, D3DSETSURFACES_SET_AS_TILING_SURFACES);
        if (surfaces.pDepthStencilSurface)
        {
            surfaces.pDepthStencilSurface->Release();
        }
        if (surfaces.pRenderTarget[0])
        {
            surfaces.pRenderTarget[0]->Release();
        }
        if (surfaces.pRenderTarget[1])
        {
            surfaces.pRenderTarget[1]->Release();
        }
        if (surfaces.pRenderTarget[2])
        {
            surfaces.pRenderTarget[2]->Release();
        }
        if (surfaces.pRenderTarget[3])
        {
            surfaces.pRenderTarget[3]->Release();
        }
    }
}
