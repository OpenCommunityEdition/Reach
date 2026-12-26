#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_surface_declarations.cpp"

/* ---------- headers */

#include "omaha\rasterizer\rasterizer_surface_declarations.h"

#include <xtl.h>
#include <d3d9.h>

#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- globals */

unsigned long k_surface_rain_occlusion_edge_length = 512;

s_surface_group_description g_surface_group_descriptions[] =
{
    {
        0, "_surface_none", 0x00, false,
        0.0f, 0.0f, D3DFMT_UNKNOWN, 0, false, 0,
        0.0f, 0.0f, D3DFMT_UNKNOWN, 0, false, false, 0,
        0, -1, 0, 0
    },
    {
        1, "_surface_display", 0x21, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_LE_A8R8G8B8, 0, false, false, 0,
        1350, -1, 0, 0
    },
    {
        2, "_surface_shadow_mask", 0x21, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        3, "_surface_shadow_0", 0x00, true,
        800.0f, 800.0f, D3DFMT_D24S8, 0, false, 0,
        800.0f, 800.0f, D3DFMT_D24S8, 0, false, false, 0,
        1350, 1620, 2, 0
    },
    {
        4, "_surface_shadow_1", 0x00, true,
        512.0f, 512.0f, D3DFMT_D24S8, 0, false, 0,
        512.0f, 512.0f, D3DFMT_D24S8, 0, false, false, 0,
        1350, 1620, 2, 0
    },
    {
        5, "_surface_shadow_2", 0x00, true,
        256.0f, 256.0f, D3DFMT_D24S8, 0, false, 0,
        256.0f, 256.0f, D3DFMT_D24S8, 0, false, false, 0,
        1350, 1620, 2, 0
    },
    {
        6, "_surface_shadow_3", 0x00, true,
        128.0f, 128.0f, D3DFMT_D24S8, 0, false, 0,
        128.0f, 128.0f, D3DFMT_D24S8, 0, false, false, 0,
        1350, 1620, 2, 0
    },
    {
        7, "_surface_shadow_in_texture_cam", 0x00, true,
        800.0f, 800.0f, D3DFMT_D24S8, 0, false, 0,
        800.0f, 800.0f, D3DFMT_D24S8, 0, false, false, 0,
        850, 1620, 2, 0
    },
    {
        8, "_surface_depth_stencil", 0x07, true,
        1.0f, 1.0f, D3DFMT_D24FS8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_D24FS8, 0, false, false, 0,
        0, 0, 0, 0
    },
    {
        9, "_surface_depth_stencil_stencil", 0x07, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        0, 0, 8, 0
    },
    {
        10, "_surface_depth_stencil_ms", 0x21, true,
        2.0f, 2.0f, D3DFMT_D24FS8, 0, false, 2,
        2.0f, 2.0f, D3DFMT_D24FS8, 0, false, false, 0,
        0, 0, 4, 0
    },
    {
        11, "_surface_depth_stencil_tron_edram", 0x21, true,
        2.0f, 2.0f, D3DFMT_D24FS8, 0, false, 2,
        2.0f, 2.0f, D3DFMT_D24FS8, 0, false, false, 0,
        0, 0, 4, 0
    },
    {
        12, "_surface_depth_stencil_tron_edram_8x3", 0x00, true,
        928.0f, 360.0f, D3DFMT_D24FS8, 0, false, 2,
        928.0f, 360.0f, D3DFMT_D24FS8, 0, false, false, 0,
        0, 0, 4, 0
    },
    {
        13, "_surface_depth_stencil_with_higher_highz", 0x07, true,
        1.0f, 1.0f, D3DFMT_D24FS8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_D24FS8, 0, false, false, 0,
        0, 1620, 8, 0
    },
    {
        14, "_surface_depth_stencil_hud_camera", 0x21, true,
        1.0f, 1.0f, D3DFMT_D24FS8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_D24FS8, 0, false, false, 0,
        0, 0, 8, 0
    },
    {
        15, "_surface_depth_stencil_post", 0x21, true,
        1.0f, 1.0f, D3DFMT_D24FS8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_D24FS8, 0, false, false, 0,
        0, 0, 8, 0
    },
    {
        16, "_surface_depth_stencil_fill", 0x17, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        0, 0, 8, 0
    },
    {
        17, "_surface_depth_stencil_fill_msaa", 0x11, false,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 2,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        0, 0, 8, 0
    },
    {
        18, "_surface_screenshot_composite_16f", 0x01, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, false, 0,
        0, -1, 0, 0
    },
    {
        19, "_surface_UI_scratch", 0x01, false,
        0.5f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        0.5f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        0, -1, 18, 0
    },
    {
        20, "_surface_screenshot_composite_8bit", 0x01, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        0, -1, 18, 0
    },
    {
        21, "_surface_screenshot_display", 0x01, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 8, 0
    },
    {
        22, "_surface_screenshot_composite_16i", 0x01, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16_EDRAM, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16, 0, false, false, 0,
        0, -1, 18, 0
    },
    {
        23, "_surface_screenshot_composite_depth", 0x01, false,
        1.0f, 1.0f, D3DFMT_R32F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_R32F, 0, false, false, 0,
        0, -1, 18, 0
    },
    {
        24, "_surface_screenshot_composite_cubemap", 0x00, false,
        512.0f, 512.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        512.0f, 512.0f, D3DFMT_A16B16G16R16F, 0, false, false, 0,
        0, -1, 18, 0
    },
    {
        25, "_surface_screenshot_simple_resolve", 0x01, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 18, 0
    },
    {
        26, "_surface_accum_LDR", 0x0F, false,
        0.0f, 0.0f, D3DFMT_UNKNOWN, 0, false, 0,
        0.0f, 0.0f, D3DFMT_UNKNOWN, 0, false, false, 0,
        675, -1, 18, 0
    },
    {
        27, "_surface_albedo", 0x07, false,
        1.0f, 1.0f, D3DFMT_A8B8G8R8, 0, true, 0,
        1.0f, 1.0f, D3DFMT_A8B8G8R8, 0, true, false, 0,
        675, -1, 26, 0
    },
    {
        28, "_surface_normal", 0x47, false,
        1.0f, 1.0f, 0x1A200187, 0, false, 0,
        1.0f, 1.0f, 0x1A200187, 0, false, false, 0,
        1350, -1, 26, 0
    },
    {
        29, "_surface_albedo_debug", 0x07, false,
        1.0f, 1.0f, D3DFMT_A8B8G8R8, 0, true, 0,
        1.0f, 1.0f, D3DFMT_A8B8G8R8, 0, true, false, 0,
        675, -1, 26, 0
    },
    {
        30, "_surface_single_pass_result", 0x07, false,
        1.0f, 1.0f, D3DFMT_A2R10G10B10, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A2R10G10B10, 3, false, false, 0,
        675, -1, 26, 0
    },
    {
        31, "_surface_accum_resolve_camo", 0x07, false,
        1.0f, 1.0f, D3DFMT_A2R10G10B10, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A2R10G10B10, -4, false, false, 0,
        675, -1, 26, 0
    },
    {
        32, "_surface_accum_resolve_motion_blur", 0x07, false,
        1.0f, 1.0f, 0x18280187, 0, false, 0,
        1.0f, 1.0f, 0x18280187, -4, false, false, 0,
        675, -1, 26, 0
    },
    {
        33, "_surface_fullscreen_blur", 0x01, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 26, 0
    },
    {
        34, "_surface_fullscreen_warp", 0x21, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 26, 0
    },
    {
        35, "_surface_albedo_fast", 0x07, false,
        1.0f, 1.0f, D3DFMT_A8B8G8R8, 0, true, 0,
        1.0f, 1.0f, D3DFMT_A8B8G8R8, 0, true, true, 0,
        675, -1, 26, 0
    },
    {
        36, "_surface_normal_biased", 0x07, false,
        1.0f, 1.0f, 0x1A205587, 0, false, 0,
        1.0f, 1.0f, 0x1A205587, 0, false, false, 0,
        1350, -1, 28, 0
    },
    {
        37, "_surface_accum_LDR_temp", 0x21, false,
        2.0f, 2.0f, D3DFMT_A2B10G10R10F_EDRAM, 5, false, 2,
        2.0f, 2.0f, D3DFMT_A16B16G16R16, 0, false, false, -5,
        675, -1, 2, 0
    },
    {
        38, "_surface_antialias_curframe", 0x01, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        675, -1, 26, 0
    },
    {
        39, "_surface_antialias_lastframe", 0x01, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        40, "_surface_antialias_lastframe_from_display", 0x01, false,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 39, 0
    },
    {
        41, "_surface_aux_bloom", 0x21, false,
        4.0f, 4.0f, D3DFMT_A16B16G16R16_EDRAM, 2, false, 0,
        4.0f, 4.0f, D3DFMT_A16B16G16R16, 3, false, false, -5,
        675, -1, 0, 0
    },
    {
        42, "_surface_aux_star", 0x21, false,
        4.0f, 4.0f, D3DFMT_A16B16G16R16_EDRAM, 2, false, 0,
        4.0f, 4.0f, D3DFMT_A16B16G16R16, 3, false, false, -5,
        675, -1, 39, 0
    },
    {
        43, "_surface_aux_small", 0x21, false,
        4.0f, 4.0f, D3DFMT_A16B16G16R16_EDRAM, 2, false, 0,
        4.0f, 4.0f, D3DFMT_A16B16G16R16, 3, false, false, -5,
        675, -1, 41, 0
    },
    {
        44, "_surface_aux_tiny", 0x21, false,
        16.0f, 16.0f, D3DFMT_A16B16G16R16_EDRAM, 2, false, 0,
        16.0f, 16.0f, D3DFMT_A16B16G16R16, 3, false, false, -5,
        675, -1, 0, 0
    },
    {
        45, "_surface_aux_mini", 0x21, false,
        64.0f, 64.0f, D3DFMT_A16B16G16R16_EDRAM, 2, false, 0,
        64.0f, 64.0f, D3DFMT_A16B16G16R16, 3, false, false, -5,
        675, -1, 0, 0
    },
    {
        46, "_surface_aux_small_gamma2", 0x21, false,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        675, -1, 41, 0
    },
    {
        47, "_surface_aux_exposure_0", 0x00, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F_EXPAND, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        48, "_surface_aux_exposure_1", 0x00, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F_EXPAND, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        49, "_surface_aux_exposure_2", 0x00, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F_EXPAND, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        50, "_surface_aux_exposure_3", 0x00, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F_EXPAND, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        51, "_surface_aux_exposure_4", 0x00, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F_EXPAND, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        52, "_surface_aux_exposure_5", 0x00, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F_EXPAND, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        53, "_surface_aux_exposure_6", 0x00, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F_EXPAND, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        54, "_surface_aux_exposure_7", 0x00, false,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        1.0f, 1.0f, D3DFMT_A16B16G16R16F_EXPAND, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        55, "_surface_aux_chud_overlay", 0x01, false,
        16.0f, 16.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        16.0f, 16.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        2025, -1, 0, 0
    },
    {
        56, "_surface_aux_depth_of_field_high_rez", 0x21, false,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, true, 0,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, true, false, 0,
        675, -1, 2, 0
    },
    {
        57, "_surface_aux_for_blurring", 0x21, false,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, true, 0,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, true, false, 0,
        675, -1, 28, 0
    },
    {
        58, "_surface_distortion", 0x21, false,
        2.0f, 2.0f, D3DFMT_G16R16_EDRAM, 0, false, 2,
        2.0f, 2.0f, D3DFMT_G16R16, 0, false, false, -5,
        1350, -1, 2, 0
    },
    {
        59, "_surface_depth_camera_depth", 0x00, true,
        352.0f, 244.0f, D3DFMT_D24FS8, 0, false, 0,
        352.0f, 244.0f, D3DFMT_D24FS8, 0, false, false, 0,
        1350, -1, 4, 0
    },
    {
        60, "_surface_depth_camera_stencil", 0x00, false,
        352.0f, 244.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        352.0f, 244.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        0, 0, 4, 0
    },
    {
        61, "_surface_depth_camera", 0x00, false,
        288.0f, 180.0f, D3DFMT_G16R16F, 0, true, 0,
        288.0f, 180.0f, D3DFMT_G8R8, 0, true, false, 0,
        1350, -1, 0, 0
    },
    {
        62, "_surface_aux_water_interaction_height", 0x00, false,
        512.0f, 512.0f, D3DFMT_G16R16_EDRAM, 0, false, 0,
        512.0f, 512.0f, D3DFMT_G16R16F, 0, false, false, 0,
        1350, -1, 2, 0
    },
    {
        63, "_surface_aux_water_interaction_slope", 0x00, false,
        512.0f, 512.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        512.0f, 512.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 62, 0
    },
    {
        64, "_surface_persistent_rain_buffer", 0x00, false,
        128.0f, 128.0f, D3DFMT_A8B8G8R8, 0, false, 0,
        128.0f, 128.0f, D3DFMT_A8B8G8R8, 0, false, false, 0,
        1350, -1, 0, 0
    },
    {
        65, "_surface_persistent_splash_buffer", 0x00, false,
        512.0f, 1.0f, D3DFMT_A16B16G16R16_EDRAM, 0, false, 0,
        512.0f, 1.0f, D3DFMT_LIN_A32B32G32R32F, 0, false, false, 0,
        1350, -1, 0, 0
    },
    {
        66, "_surface_chud_turbulence", 0x21, false,
        2.0f, 2.0f, D3DFMT_A2B10G10R10F_EDRAM, 0, false, 0,
        2.0f, 2.0f, D3DFMT_A2B10G10R10, 0, false, false, 0,
        675, -1, 0, 0
    },
    {
        67, "_surface_resolve_half_0", 0x41, false,
        1.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 8, 0
    },
    {
        68, "_surface_resolve_half_1", 0x41, false,
        1.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 26, 0
    },
    {
        69, "_surface_resolve_half_8x3_0", 0x41, false,
        1.24137926f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.24137926f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 8, 0
    },
    {
        70, "_surface_resolve_half_8x3_1", 0x41, false,
        1.24137926f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        1.24137926f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 26, 0
    },
    {
        71, "_surface_resolve_quarter_0", 0x41, false,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 8, 0
    },
    {
        72, "_surface_resolve_quarter_1", 0x41, false,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 27, 0
    },
    {
        73, "_surface_resolve_quarter_2", 0x41, false,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 28, 0
    },
    {
        74, "_surface_resolve_quarter_3", 0x41, false,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 62, 0
    },
    {
        75, "_surface_aux_ocean_mask", 0x00, false,
        512.0f, 512.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        512.0f, 512.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 2, 0
    },
    {
        76, "_surface_particle_overdraw", 0x21, false,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, true, 2,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, true, false, 0,
        1350, -1, 4, 0
    },
    {
        77, "_surface_particle_lighting", 0x21, false,
        2.0f, 2.0f, D3DFMT_A8B8G8R8, 0, false, 2,
        2.0f, 2.0f, D3DFMT_A8B8G8R8, 0, false, false, 0,
        1350, -1, 4, 0
    },
    {
        78, "_surface_particle_blur", 0x21, false,
        16.0f, 16.0f, D3DFMT_A16B16G16R16_EDRAM, 2, false, 0,
        16.0f, 16.0f, D3DFMT_A16B16G16R16, 3, false, false, -5,
        1350, -1, 44, 0
    },
    {
        79, "_surface_depth_blur", 0x21, false,
        2.0f, 2.0f, D3DFMT_G16R16_EDRAM, 0, false, 0,
        2.0f, 2.0f, D3DFMT_G16R16, 0, false, false, 0,
        1350, -1, 4, 0
    },
    {
        80, "_surface_depth_blur_float", 0x21, false,
        2.0f, 2.0f, D3DFMT_G16R16F, 0, false, 0,
        2.0f, 2.0f, D3DFMT_G16R16F_EXPAND, 0, false, false, 0,
        1350, -1, 4, 0
    },
    {
        81, "_surface_rain_occlusion", 0x00, true,
        static_cast<float>(k_surface_rain_occlusion_edge_length), static_cast<float>(k_surface_rain_occlusion_edge_length), D3DFMT_D24S8, 0, false, 0,
        static_cast<float>(k_surface_rain_occlusion_edge_length), static_cast<float>(k_surface_rain_occlusion_edge_length), D3DFMT_D24S8, 0, false, false, 0,
        1350, 1710, 0, 0
    },
    {
        82, "_surface_cheap_particles_position_and_age", 0x00, false,
        128.0f, 64.0f, D3DFMT_A16B16G16R16_EDRAM, 0, false, 0,
        128.0f, 64.0f, D3DFMT_LIN_A32B32G32R32F, 0, false, false, 0,
        1800, -1, 0, 0
    },
    {
        83, "_surface_cheap_particles_velocity_and_delta_age", 0x00, false,
        128.0f, 64.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        128.0f, 64.0f, D3DFMT_LIN_A16B16G16R16F, 0, false, false, 0,
        1832, -1, 0, 0
    },
    {
        84, "_surface_cheap_particles_parameters", 0x00, false,
        128.0f, 64.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        128.0f, 64.0f, D3DFMT_LIN_A8R8G8B8, 0, false, false, 0,
        1856, -1, 0, 0
    },
    {
        85, "_surface_lightning_buffer", 0x00, false,
        512.0f, 4.0f, D3DFMT_A16B16G16R16_EDRAM, 0, false, 0,
        512.0f, 4.0f, D3DFMT_LIN_A32B32G32R32F, 0, false, false, 0,
        1800, -1, 0, 0
    },
    {
        86, "_surface_atmosphere_fog_table_buffer", 0x40, false,
        256.0f, 256.0f, D3DFMT_A16B16G16R16_EDRAM, 0, false, 0,
        256.0f, 256.0f, D3DFMT_A16B16G16R16, 0, false, false, 0,
        1350, -1, 2
    },
    {
        87, "_surface_patchy_fog_buffer0", 0x21, false,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 2, 0x80000
    },
    {
        88, "_surface_patchy_fog_buffer1", 0x21, false,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1687, -1, 2, 0xb6000
    },
    {
        89, "_surface_ssao_downsampled_depth", 0x21, true,
        2.0f, 2.0f, D3DFMT_R32F, 0, false, 0,
        2.0f, 2.0f, D3DFMT_R32F, 0, false, false, 0,
        1350, -1, 2, 0
    },
    {
        90, "_surface_ssao_downsampled_depth4", 0x21, true,
        2.0f, 2.0f, D3DFMT_A16B16G16R16F, 0, false, 0,
        2.0f, 2.0f, D3DFMT_A16B16G16R16F, 0, false, false, 0,
        1350, -1, 2, 0
    },
    {
        91, "_surface_ssao_mask0", 0x61, true,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        2.0f, 2.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 2, 0
    },
    {
        92, "_surface_ssao_mask1", 0x61, true,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        4.0f, 4.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 2, 0
    },
    {
        93, "_surface_ssao_mask2", 0x61, true,
        8.0f, 8.0f, D3DFMT_A8R8G8B8, 0, false, 0,
        8.0f, 8.0f, D3DFMT_A8R8G8B8, 0, false, false, 0,
        1350, -1, 2, 0
    },
    {
        94, "_surface_ssao_downsampled_normals", 0x61, false,
        2.0f, 2.0f, 0x1A200187, 0, false, 0,
        2.0f, 2.0f, 0x1A200187, 0, false, false, 0,
        1350, -1, 2, 0
    },
    {
        95, "_surface_ssao", 0x21, false,
        2.0f, 2.0f, D3DFMT_A8B8G8R8, 0, false, 0,
        2.0f, 2.0f, D3DFMT_A8B8G8R8, 0, false, false, 0,
        1350, -1, 2, 0x123000
    },
    {
        96, "_surface_ssao_blur_surface", 0x21, false,
        2.0f, 2.0f, D3DFMT_A8B8G8R8, 0, false, 0,
        2.0f, 2.0f, D3DFMT_A8B8G8R8, 0, false, false, 0,
        1350, -1, 2, 0x123000
    },
};

/* ---------- public code */

char const * get_surface_name(e_surface surface)
{
    assert_tag_debug_untracked_jul_11_2011(1270, VALID_INDEX(surface, NUMBEROF(g_surface_group_descriptions)));

    return g_surface_group_descriptions[surface].name;
}
