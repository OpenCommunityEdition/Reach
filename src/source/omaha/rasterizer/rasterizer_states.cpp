#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_states.cpp"

/* ---------- headers */

#include <xtl.h>
#include <math.h>
#include <string.h>
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_surface_tiling.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\render\render_objects.h"
#include "omaha\render\screen_postprocess_xenon.h"

/* ---------- constants */

const float k_shadow_apply_depth_bias = -k_double_epsilon;
const float k_shadow_apply_slope_depth_bias = -0.01f;

/* ---------- definitions */

/* ---------- prototypes */

extern bool game_in_editor(void);

/* ---------- globals */

extern bool g_debug_turn_on_cache_render_state;
extern float render_debug_viewport_scale;
extern float decal_bias_coeff_e;
extern float decal_bias_maximum_slope_bias;

bool c_rasterizer_states::m_use_floating_point_z_buffer = true;
float c_rasterizer_states::g_shadow_generate_slope_depth_bias_override = 1.414f;
float c_rasterizer_states::g_shadow_generate_depth_bias_override = 0.003f;
float c_rasterizer_states::g_shadow_generate_slope_depth_bias_dynamic_override = 1.414f;
float c_rasterizer_states::g_shadow_generate_depth_bias_dynamic_override = 0.0008f;
long g_game_clear_color = 0x001B3C8D;
float g_shadow_generate_slope_depth_bias = 1.414f;

static char const * g_alpha_blend_mode_names[k_number_of_alpha_blend_modes] =
{
    "opaque",
    "additive",
    "multiply",
    "alpha_blend",
    "double_multiply",
    "pre_multiplied_alpha",
    "maximum",
    "multiply_add",
    "add_src_times_dstalpha",
    "add_src_times_srcalpha",
    "inv_alpha_blend",
    "motion_blur_static",
    "motion_blur_inhibit",
    "apply_shadow_into_shadow_mask",
    "alpha_blend_constant",
    "overdraw_apply",
    "wet_screen_effect",
    "minimum",
};

float g_shadow_generate_depth_bias = 0.003f;
float g_shadow_generate_dynamic_lights_slope_depth_bias = 1.414f;
float g_shadow_generate_dynamic_lights_depth_bias = 0.0008f;
static float g_debug_geometry_depth_bias = -k_real_epsilon;

static s_stencil_mode_settings g_stencil_mode_settings[k_number_of_stencil_modes] =
{
    { _stencil_mode_off, 0, 7, 0, 0, 0, 0x00, 0x00, 0x00, 0, 0, 1, 0 },
    { _stencil_mode_old_stipple, 1, 7, 2, 0, 0, 0xFF, 0x00, 0xFF, 0, 0, 1, 0 },
    { _stencil_mode_2, 1, 7, 1, 1, 2, 0x80, 0x00, 0xF7, 128, 1, 1, 0 },
    { _stencil_mode_3, 1, 2, 0, 0, 1, 0x80, 0xFF, 0xF7, 128, 1, 1, 1 },
    { _stencil_mode_4, 1, 2, 0, 0, 0, 0x80, 0xFF, 0x00, 0, 0, 1, 1 },
    { _stencil_mode_5, 1, 7, 0, 0, 0, 0x80, 0xFF, 0x00, 0, 0, 1, 1 },
    { _stencil_mode_6, 1, 2, 1, 0, 0, 0x80, 0xFF, 0xF7, 128, 1, 1, 1 },
    { _stencil_mode_7, 1, 7, 2, 2, 2, 0x80, 0x00, 0xF7, 128, 1, 1, 0 },
    { _stencil_mode_8, 1, 7, 0, 0, 0, 0x00, 0x00, 0xFF, 255, 1, 0, 0 },
    { _stencil_mode_9, 1, 7, 2, 0, 0, 0xA0, 0x00, 0xA0, 0, 0, 1, 0 },
    { _stencil_mode_10, 1, 5, 0, 0, 0, 0x20, 0x20, 0x00, 0, 0, 1, 0 },
    { _stencil_mode_11, 1, 7, 2, 0, 0, 0x80, 0x00, 0xFF, 128, 1, 1, 0 },
    { _stencil_mode_12, 1, 2, 2, 0, 0, 0x80, 0xFF, 0x00, 0, 0, 1, 1 },
    { _stencil_mode_13, 1, 2, 1, 0, 0, 0x80, 0xFF, 0xF7, 128, 1, 1, 1 },
    { _stencil_mode_14, 1, 7, 2, 0, 0, 0xFF, 0x00, 0xFF, 0, 0, 1, 0 },
    { _stencil_mode_15, 1, 2, 0, 0, 0, 0xFF, 0xFF, 0x00, 0, 0, 1, 1 },
    { _stencil_mode_16, 1, 4, 2, 0, 0, 0x00, 0x07, 0xF8, 0, 0, 1, 0 },
    { _stencil_mode_17, 1, 7, 2, 0, 0, 0xFF, 0x00, 0xFF, 255, 1, 0, 0 },
    { _stencil_mode_18, 1, 5, 0, 0, 0, 0xFF, 0xFF, 0x00, 0, 0, 1, 1 },
    { _stencil_mode_19, 1, 7, 2, 0, 0, 0x00, 0x00, 0x00, 0, 0, 1, 1 },
    { _stencil_mode_20, 1, 3, 2, 0, 0, 0xFF, 0x07, 0xF8, 0, 0, 1, 0 },
    { _stencil_mode_21, 1, 7, 2, 0, 0, 0x80, 0x00, 0xFF, 128, 1, 1, 0 },
    { _stencil_mode_22, 1, 2, 0, 0, 0, 0x80, 0xFF, 0x00, 0, 0, 1, 1 },
    { _stencil_mode_23, 1, 7, 2, 2, 0, 0x40, 0xFF, 0xFF, 64, 1, 0, 0 },
    { _stencil_mode_24, 1, 7, 2, 2, 0, 0x40, 0xFF, 0xFF, 64, 1, 0, 0 },
    { _stencil_mode_25, 1, 5, 0, 0, 0, 0x40, 0x40, 0x00, 0, 0, 1, 1 },
    { _stencil_mode_26, 1, 7, 0, 0, 0, 0x80, 0x80, 0x00, 0, 0, 1, 1 },
    { _stencil_mode_27, 1, 7, 2, 0, 0, 0x00, 0x00, 0x77, 128, 1, 1, 0 },
    { _stencil_mode_28, 1, 7, 2, 0, 0, 0x00, 0x00, 0x80, 0, 0, 1, 1 },
    { _stencil_mode_29, 1, 7, 2, 0, 0, 0x10, 0x00, 0x10, 0, 0, 1, 0 },
    { _stencil_mode_30, 1, 2, 1, 0, 0, 0x10, 0x10, 0x10, 0, 0, 1, 0 },
    { _stencil_mode_31, 1, 5, 0, 0, 0, 0x80, 0x80, 0x00, 0, 0, 1, 0 },
    { _stencil_mode_32, 1, 7, 2, 0, 0, 0x80, 0x00, 0xF7, 128, 1, 1, 0 },
    { _stencil_mode_33, 1, 7, 2, 2, 2, 0x00, 0xFF, 0xF7, 0, 0, 1, 1 },
};

static e_cull_mode g_debug_cull_mode = _cull_mode_none;
static unsigned long g_initial_clear_target_flags = 1;

vector4d c_rasterizer_states::g_current_alt_exposure;
bool g_use_motion_blur_alpha_blend_mode;
unsigned char c_rasterizer_states::g_current_stencil_value;
static short_rectangle2d g_last_scissor_rect;
static short_rectangle2d g_last_viewport;
e_stencil_mode c_rasterizer_states::g_current_stencil_mode;
e_z_buffer_mode c_rasterizer_states::g_current_z_buffer_mode;
e_separate_alpha_blend_mode c_rasterizer_states::g_current_separate_alpha_blend_mode;
e_alpha_blend_mode c_rasterizer_states::g_current_alpha_blend_mode;
vector4d c_rasterizer_states::g_current_exposure;
bool c_rasterizer_states::g_current_z_buffer_floating_point;
bool c_rasterizer_states::g_clear_shadow_mask_flag_at_the_first_chance;
bool c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame;
bool c_rasterizer_states::g_lock_clip_plane;
static float g_zero;
static float g_debug_geometry_slope_depth_bias;
float g_shadow_apply_depth_bias = k_shadow_apply_depth_bias;
float g_shadow_apply_slope_depth_bias = k_shadow_apply_slope_depth_bias;

/* ---------- public code */

e_alpha_blend_mode c_rasterizer_states::get_alpha_blend_mode_by_name(char const * name)
{
    for (unsigned long index = 0; index < NUMBEROF(g_alpha_blend_mode_names); index++)
    {
        if (strncmp(name, g_alpha_blend_mode_names[index], strlen(g_alpha_blend_mode_names[index])) == 0)
        {
            return static_cast<e_alpha_blend_mode>(index);
        }
    }

    halt_tag_debug_untracked_jul_11_2011(103, "unreachable");
    return _alpha_blend_opaque;
}

void c_rasterizer_states::begin_frame(short_rectangle2d viewport_bounds, short_rectangle2d scissor_bounds)
{
    if (game_in_editor())
    {
        viewport_bounds.x1 = static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x);
        viewport_bounds.y1 = static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y);
    }

    set_viewport(viewport_bounds, 0.0f, 1.0f);
    g_last_viewport = viewport_bounds;

    set_scissor_rect(&scissor_bounds);
    g_last_scissor_rect = scissor_bounds;
}

void c_rasterizer_states::intialize_after_device_creation_or_reset(void)
{
    g_current_alpha_blend_mode = _alpha_blend_additive;
    g_current_z_buffer_mode = _z_buffer_mode_read;
    g_current_z_buffer_floating_point = !m_use_floating_point_z_buffer;
    g_current_stencil_mode = static_cast<e_stencil_mode>(NONE);

    set_alpha_blend_mode(_alpha_blend_opaque);
    set_z_buffer_mode(_z_buffer_mode_off);
    set_stencil_mode(_stencil_mode_off);
    set_color_write_enable(0, D3DCOLORWRITEENABLE_ALL);
}

void c_rasterizer_states::invalidate_render_state_cache(void)
{
    g_current_alpha_blend_mode = k_number_of_alpha_blend_modes;
    g_current_separate_alpha_blend_mode = k_number_of_separate_alpha_blend_modes;
    g_current_z_buffer_mode = k_number_of_z_buffer_modes;
    g_current_stencil_mode = k_number_of_stencil_modes;
    XMemSet(c_rasterizer_samplers::x_last_sampler_textures, 0, sizeof(c_rasterizer_samplers::x_last_sampler_textures));
}

e_alpha_blend_mode c_rasterizer_states::get_current_alpha_blend_mode(void)
{
    return g_current_alpha_blend_mode;
}

void c_rasterizer_states::set_alpha_blend_mode(e_alpha_blend_mode mode)
{
    if (!g_debug_turn_on_cache_render_state || mode != g_current_alpha_blend_mode)
    {
        g_current_alpha_blend_mode = mode;
        set_alpha_blend_mode_custom_device_no_cache(c_rasterizer::get_device(), mode);
    }
}

void c_rasterizer_states::set_cull_mode_custom_device_no_cache(D3DDevice * device, e_cull_mode mode)
{
    device->SetRenderState_Inline(D3DRS_CULLMODE, mode);
}

void c_rasterizer_states::set_alpha_blend_mode_custom_device_no_cache(D3DDevice * device, e_alpha_blend_mode mode)
{
    D3DBLENDSTATE blend_state;

    switch (mode)
    {
    case _alpha_blend_opaque:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, FALSE);
        break;
    case _alpha_blend_additive:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_ONE);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_ONE);
        break;
    case _alpha_blend_multiply:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_ZERO);
        break;
    case _alpha_blend_alpha_blend:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        break;
    case _alpha_blend_inv_alpha_blend:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_INVSRCALPHA);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_SRCALPHA);
        break;
    case _alpha_blend_double_multiply:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
        break;
    case _alpha_blend_pre_multiplied_alpha:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_ONE);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        break;
    case _alpha_blend_wet_screen_effect:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_ONE);
        break;
    case _alpha_blend_maximum:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_MAX);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_ONE);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_ONE);
        break;
    case _alpha_blend_multiply_add:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_ONE);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        break;
    case _alpha_blend_add_src_times_dstalpha:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_DESTALPHA);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_ONE);
        break;
    case _alpha_blend_add_src_times_srcalpha:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_ONE);
        break;
    case _alpha_blend_motion_blur_static:
        blend_state.SrcBlend = D3DBLEND_ONE;
        blend_state.BlendOp = D3DBLENDOP_ADD;
        blend_state.DestBlend = D3DBLEND_ZERO;
        blend_state.SrcBlendAlpha = D3DBLEND_CONSTANTALPHA;
        blend_state.BlendOpAlpha = D3DBLENDOP_ADD;
        blend_state.DestBlendAlpha = D3DBLEND_ZERO;
        c_rasterizer::get_device()->SetRenderState(D3DRS_BLENDFACTOR, 0xFFFFFFFF);
        c_rasterizer::get_device()->SetBlendState(0, blend_state);
        break;
    case _alpha_blend_motion_blur_inhibit:
        blend_state.SrcBlend = D3DBLEND_ONE;
        blend_state.BlendOp = D3DBLENDOP_ADD;
        blend_state.DestBlend = D3DBLEND_ZERO;
        blend_state.SrcBlendAlpha = D3DBLEND_CONSTANTALPHA;
        blend_state.BlendOpAlpha = D3DBLENDOP_ADD;
        blend_state.DestBlendAlpha = D3DBLEND_ZERO;
        c_rasterizer::get_device()->SetRenderState(D3DRS_BLENDFACTOR, 0);
        c_rasterizer::get_device()->SetBlendState(0, blend_state);
        break;
    case _alpha_blend_apply_shadow_into_shadow_mask:
        blend_state.SrcBlend = D3DBLEND_INVSRCALPHA;
        blend_state.BlendOp = D3DBLENDOP_ADD;
        blend_state.DestBlend = D3DBLEND_SRCALPHA;
        blend_state.SrcBlendAlpha = D3DBLEND_ONE;
        blend_state.BlendOpAlpha = D3DBLENDOP_MIN;
        blend_state.DestBlendAlpha = D3DBLEND_ONE;
        c_rasterizer::get_device()->SetBlendState(0, blend_state);
        break;
    case _alpha_blend_alpha_blend_constant:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_CONSTANTALPHA);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_INVCONSTANTALPHA);
        break;
    case _alpha_blend_overdraw_apply:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_ONE);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_SRCALPHA);
        break;
    case _alpha_blend_minimum:
        device->SetRenderState_Inline(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState_Inline(D3DRS_BLENDOP, D3DBLENDOP_MIN);
        device->SetRenderState_Inline(D3DRS_SRCBLEND, D3DBLEND_ONE);
        device->SetRenderState_Inline(D3DRS_DESTBLEND, D3DBLEND_ONE);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(334, "halt()");
        break;
    }
}

void c_rasterizer_states::set_alpha_to_coverage_enabled(bool enabled, long object_key)
{
    if (enabled)
    {
        set_alpha_blend_mode(_alpha_blend_opaque);
        if (c_surface_tiling::g_use_alpha_to_coverage)
        {
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ALPHATOMASKENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ALPHATOMASKOFFSETS, D3DALPHATOMASK_SOLID);
        }
        else
        {
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ALPHATESTENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ALPHAREF, c_rasterizer_samplers::g_alpha_test_reference);
        }
    }
    else
    {
        if (c_surface_tiling::g_use_alpha_to_coverage)
        {
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ALPHATOMASKENABLE, FALSE);
        }
        else
        {
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ALPHATESTENABLE, FALSE);
        }
    }
}

void c_rasterizer_states::set_blend_factor(unsigned long color)
{
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_BLENDFACTOR, color);
}

void c_rasterizer_states::set_separate_alpha_blend_mode(e_separate_alpha_blend_mode mode)
{
    if (!g_debug_turn_on_cache_render_state || mode != g_current_separate_alpha_blend_mode)
    {
        g_current_separate_alpha_blend_mode = mode;

        switch (mode)
        {
        case _separate_alpha_blend_off:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SEPARATEALPHABLENDENABLE, FALSE);
            break;
        case _separate_alpha_blend_opaque:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO);
            break;
        case _separate_alpha_blend_additive:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_DESTBLENDALPHA, D3DBLEND_ONE);
            break;
        case _separate_alpha_blend_multiply:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SRCBLENDALPHA, D3DBLEND_DESTALPHA);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO);
            break;
        case _separate_alpha_blend_to_constant:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SRCBLENDALPHA, D3DBLEND_ZERO);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_DESTBLENDALPHA, D3DBLEND_INVSRCALPHA);
            break;
        case _separate_alpha_blend_constant_alpha:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SRCBLENDALPHA, D3DBLEND_CONSTANTALPHA);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_DESTBLENDALPHA, D3DBLEND_INVSRCALPHA);
            break;
        default:
            break;
        }
    }
}

void reset_shadow_apply_depth_bias(void)
{
    g_shadow_apply_depth_bias = k_shadow_apply_depth_bias;
    g_shadow_apply_slope_depth_bias = k_shadow_apply_slope_depth_bias;
}

void c_rasterizer_states::set_z_buffer_mode(e_z_buffer_mode mode)
{
    float slope_scale_depth_bias = g_zero;
    float depth_bias = g_zero;
    unsigned long zfunc;

    if (m_use_floating_point_z_buffer)
    {
        zfunc = D3DCMP_GREATEREQUAL;
    }
    else
    {
        zfunc = D3DCMP_LESSEQUAL;
    }

    if (!g_debug_turn_on_cache_render_state
        || mode != g_current_z_buffer_mode
        || m_use_floating_point_z_buffer != g_current_z_buffer_floating_point)
    {
        g_current_z_buffer_mode = mode;
        g_current_z_buffer_floating_point = m_use_floating_point_z_buffer;

        switch (mode)
        {
        case _z_buffer_mode_write:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, zfunc);
            break;
        case _z_buffer_mode_read:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, FALSE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, zfunc);
            break;
        case _z_buffer_mode_debug_geometry:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, FALSE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, zfunc);
            slope_scale_depth_bias = g_debug_geometry_slope_depth_bias;
            depth_bias = g_debug_geometry_depth_bias;
            break;
        case _z_buffer_mode_off:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, FALSE);
            break;
        case _z_buffer_mode_shadow_generate:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, zfunc);
            slope_scale_depth_bias = g_shadow_generate_slope_depth_bias_override;
            depth_bias = g_shadow_generate_depth_bias_override;
            break;
        case _z_buffer_mode_shadow_generate_dynamic_lights:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, zfunc);
            slope_scale_depth_bias = g_shadow_generate_slope_depth_bias_dynamic_override;
            depth_bias = g_shadow_generate_depth_bias_dynamic_override;
            break;
        case _z_buffer_mode_shadow_apply:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, FALSE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, zfunc);
            slope_scale_depth_bias = g_shadow_apply_slope_depth_bias;
            depth_bias = g_shadow_apply_depth_bias;
            break;
        case _z_buffer_mode_decals:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, FALSE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, zfunc);
            break;
        case _z_buffer_mode_off_hiz_enable:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, FALSE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, FALSE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, zfunc);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIZENABLE, D3DHIZ_ENABLE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIZWRITEENABLE, D3DHIZ_ENABLE);
            break;
        case _z_buffer_mode_read_hiz_disable:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, FALSE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, zfunc);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIZENABLE, D3DHIZ_AUTOMATIC);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIZWRITEENABLE, D3DHIZ_AUTOMATIC);
            break;
        case _z_buffer_mode_read_equal:
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZENABLE, TRUE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZWRITEENABLE, FALSE);
            c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_ZFUNC, D3DCMP_EQUAL);
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(561, "halt()");
            break;
        }

        set_depth_biases(depth_bias, slope_scale_depth_bias);
    }
}

void c_rasterizer_states::update_decal_depth_bias(float bias)
{
    if (m_use_floating_point_z_buffer)
    {
        bias = bias * -1.0f;
    }

    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_DEPTHBIAS, *reinterpret_cast<unsigned long *>(&bias));

    float slope_bias = decal_bias_coeff_e * bias;
    slope_bias = decal_bias_maximum_slope_bias < slope_bias ? decal_bias_maximum_slope_bias : slope_bias;

    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SLOPESCALEDEPTHBIAS, *reinterpret_cast<unsigned long *>(&slope_bias));
}

void c_rasterizer_states::restore_decal_depth_bias(void)
{
    set_depth_biases(0.0f, 0.0f);
}

void c_rasterizer_states::set_depth_biases(float depth_bias, float slope_scale_depth_bias)
{
    if (m_use_floating_point_z_buffer)
    {
        depth_bias *= -1.0f;
        slope_scale_depth_bias *= -1.0f;
    }

    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_DEPTHBIAS, *reinterpret_cast<unsigned long *>(&depth_bias));
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SLOPESCALEDEPTHBIAS, *reinterpret_cast<unsigned long *>(&slope_scale_depth_bias));
}

void c_rasterizer_states::set_viewport_enabled(bool enabled)
{
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_VIEWPORTENABLE, enabled);
}

void c_rasterizer_states::set_stencil_mode(e_stencil_mode mode)
{
    assert_tag_debug_untracked_jul_11_2011(956, VALID_INDEX(mode, k_number_of_stencil_modes));
    assert_tag_debug_untracked_jul_11_2011(957, mode == g_stencil_mode_settings[mode].mode);

    s_stencil_mode_settings const * settings = &g_stencil_mode_settings[mode];
    if (!g_debug_turn_on_cache_render_state
        || mode != g_current_stencil_mode
        || settings->ref != g_current_stencil_value)
    {
        g_current_stencil_mode = mode;
        g_current_stencil_value = settings->ref;

        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILENABLE, settings->enable);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILFUNC, settings->func);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILPASS, settings->fail);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILFAIL, settings->zfail);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILZFAIL, settings->pass);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILREF, settings->ref);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILMASK, settings->read_mask);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILWRITEMASK, settings->write_mask);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HISTENCILENABLE, settings->histencil_enable);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HISTENCILWRITEENABLE, settings->histencil_write_enable);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HISTENCILREF, settings->histencil_ref);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HISTENCILFUNC, settings->histencil_func);
    }
}

void c_rasterizer_states::set_stencil_mode_with_value(e_stencil_mode mode, unsigned char value)
{
    assert_tag_debug_untracked_jul_11_2011(987, VALID_INDEX(mode, k_number_of_stencil_modes));
    assert_tag_debug_untracked_jul_11_2011(988, mode == g_stencil_mode_settings[mode].mode);

    if (!g_debug_turn_on_cache_render_state || mode != g_current_stencil_mode)
    {
        g_current_stencil_mode = mode;
        g_current_stencil_value = value;

        s_stencil_mode_settings const * settings = &g_stencil_mode_settings[mode];
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILENABLE, settings->enable);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILFUNC, settings->func);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILPASS, settings->fail);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILFAIL, settings->zfail);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILZFAIL, settings->pass);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILREF, value);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILMASK, settings->read_mask);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILWRITEMASK, settings->write_mask);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HISTENCILENABLE, settings->histencil_enable);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HISTENCILWRITEENABLE, settings->histencil_write_enable);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HISTENCILREF, settings->histencil_ref);
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HISTENCILFUNC, settings->histencil_func);
    }
    else if (value != g_current_stencil_value)
    {
        g_current_stencil_value = value;
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_STENCILREF, value);
    }
}

void c_rasterizer_states::set_color_write_enable(long target_index, long enable)
{
    D3DRENDERSTATETYPE render_state = static_cast<D3DRENDERSTATETYPE>(D3DRS_COLORWRITEENABLE + (target_index << 2));
    c_rasterizer::get_device()->SetRenderState(render_state, enable);
}

void c_rasterizer_states::set_cull_mode(e_cull_mode mode)
{
    if (g_debug_cull_mode != NONE)
    {
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_CULLMODE, g_debug_cull_mode);
    }
    else
    {
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_CULLMODE, mode);
    }
}

e_cull_mode c_rasterizer_states::get_cull_mode(void)
{
    unsigned long cull_mode;
    c_rasterizer::get_device()->GetRenderState(D3DRS_CULLMODE, &cull_mode);
    return static_cast<e_cull_mode>(cull_mode);
}

void c_rasterizer_states::set_fill_mode(e_fill_mode mode)
{
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_FILLMODE, mode);
}

void c_rasterizer_states::enable_clip_planes(long enable_mask)
{
    if (!g_lock_clip_plane)
    {
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_CLIPPLANEENABLE, enable_mask);
    }
}

void c_rasterizer_states::set_clip_plane(long plane_index, plane3d const & plane)
{
    c_rasterizer::get_device()->SetClipPlane(plane_index, reinterpret_cast<float const *>(&plane));
}

void c_rasterizer_states::set_scissor_rect(short_rectangle2d const * region)
{
    if (region != 0)
    {
        RECT rect;
        rect.left = region->x0;
        rect.top = region->y0;
        rect.right = region->x1;
        rect.bottom = region->y1;

        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SCISSORTESTENABLE, TRUE);
        c_rasterizer::get_device()->SetScissorRect(&rect);
    }
    else
    {
        c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_SCISSORTESTENABLE, FALSE);
    }
}

void c_rasterizer_states::setup_occlusion_state(void)
{
    set_z_buffer_mode(_z_buffer_mode_read);
    c_surface::set_all(_surface_depth_stencil, _surface_disable, _surface_disable, _surface_disable, _surface_disable);
    restore_last_viewport();
    restore_last_scissor_rect();
}

void c_rasterizer_states::setup_targets_single_pass_lighting(void)
{
    c_surface::set_all(_surface_depth_stencil, _surface_accum_LDR, _surface_normal, _surface_disable, _surface_disable);
    set_color_write_enable(0, D3DCOLORWRITEENABLE_ALL);
    set_color_write_enable(1, D3DCOLORWRITEENABLE_ALL);
}

void c_rasterizer_states::setup_targets_albedo(void)
{
    c_surface::set_all(_surface_depth_stencil, _surface_albedo, _surface_normal, _surface_disable, _surface_disable);
    set_color_write_enable(0, D3DCOLORWRITEENABLE_ALL);
    set_color_write_enable(1, D3DCOLORWRITEENABLE_ALL);
}

void c_rasterizer_states::setup_states_for_pass(e_pass pass)
{
    switch (pass)
    {
    case _pass_shadow_generate:
        set_z_buffer_mode(_z_buffer_mode_write);
        set_cull_mode(_cull_mode_cw);
        break;
    case _pass_albedo:
        set_z_buffer_mode(_z_buffer_mode_write);
        set_cull_mode(_cull_mode_cw);
        break;
    case _pass_static_lighting:
        set_z_buffer_mode(_z_buffer_mode_read);
        set_cull_mode(_cull_mode_cw);
        break;
    case _pass_water:
        set_z_buffer_mode(_z_buffer_mode_write);
        set_cull_mode(_cull_mode_cw);
        set_alpha_blend_mode(_alpha_blend_opaque);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1221, "you forgot to add the pass you're calling");
        break;
    }
}

void c_rasterizer_states::setup_and_clear_initial_targets(bool clear_stencil, unsigned char stencil_value)
{
    setup_targets_albedo();

    unsigned long flags = 0x10;
    flags |= g_initial_clear_target_flags;
    if (clear_stencil)
    {
        flags |= 0x20;
    }

    restore_last_viewport();
    restore_last_scissor_rect();
    c_rasterizer::clear(flags, g_game_clear_color, 1.0f, 0);

    c_surface::set_depth_stencil(_surface_depth_stencil_with_higher_highz);
    unsigned long clear_flags = 0x62;
    c_rasterizer::clear(clear_flags, 0xFF8080FF, 1.0f, 0);

    set_stencil_mode(_stencil_mode_off);
    c_surface::set_depth_stencil(_surface_depth_stencil);
}

void c_rasterizer_states::restore_render_target_globals_with_exposure(bool apply_exposure)
{
    if (apply_exposure)
    {
        g_current_exposure.i = g_current_exposure.k / g_current_exposure.j;
        g_current_alt_exposure.j = g_current_alt_exposure.k / g_current_exposure.j;
    }
    else
    {
        g_current_exposure.i = g_current_exposure.k;
        g_current_alt_exposure.j = g_current_alt_exposure.k;
    }

    g_current_exposure.l = c_surface::get_alpha_multiplier(0);

    c_rasterizer_shaders::set_vertex_shader_constant(229, 1, &g_current_exposure);
    c_rasterizer_shaders::set_pixel_shader_constant(0, 1, &g_current_exposure);
    c_rasterizer_shaders::set_vertex_shader_constant(230, 1, &g_current_alt_exposure);
    c_rasterizer_shaders::set_pixel_shader_constant(11, 1, &g_current_alt_exposure);
}

void c_rasterizer_states::setup_render_target_globals_with_exposure(float view_exposure, float illum_scale, float hdr_target_stops, bool alpha_blend)
{
    g_current_exposure.k = view_exposure;
    g_current_exposure.j = pow(2.0f, hdr_target_stops);
    g_current_alt_exposure.i = illum_scale;
    g_current_alt_exposure.k = illum_scale * view_exposure;
    g_current_alt_exposure.l = 0.0f;

    restore_render_target_globals_with_exposure(true);
}

void c_rasterizer_states::setup_targets_static_lighting(float view_exposure, float illum_scale, float hdr_target_stops, bool clear_target)
{
    c_surface::set_all(_surface_depth_stencil, c_surface::get_surface_accum_LDR(false), _surface_disable, _surface_disable, _surface_disable);
    c_surface_tiling::refresh_tiling_render_targets();
    restore_last_viewport();
    restore_last_scissor_rect();

    if (clear_target)
    {
        set_z_buffer_mode(_z_buffer_mode_read);
        c_screen_postprocess::paint(118, c_surface::get_surface_accum_LDR(false), g_game_clear_color, 0);
        restore_last_viewport();
        restore_last_scissor_rect();
    }

    setup_render_target_globals_with_exposure(view_exposure, illum_scale, hdr_target_stops, false);
}

void c_rasterizer_states::setup_targets_shadow_mask(void)
{
    c_surface::set(0, _surface_shadow_mask);
    c_surface::set_depth_stencil(_surface_depth_stencil_with_higher_highz);

    if (g_clear_shadow_mask_flag_at_the_first_chance)
    {
        unsigned long clear_color = 0xFFFF8080;
        c_rasterizer::clear(1, clear_color, 1.0f, 0);
        g_clear_shadow_mask_flag_at_the_first_chance = false;
    }

    g_use_white_texture_as_shadow_mask_for_this_frame = false;
    c_surface_tiling::refresh_tiling_render_targets();
    restore_last_viewport();
    restore_last_scissor_rect();
}

void c_rasterizer_states::setup_render_targets_post_postprocess(void)
{
    c_surface::set_all(_surface_disable, _surface_display, _surface_disable, _surface_disable, _surface_disable);
    restore_last_viewport();
    restore_last_scissor_rect();
}

void c_rasterizer_states::setup_targets_static_lighting_alpha_blend(bool hdr)
{
    e_surface surface = c_surface::get_surface_accum_LDR(hdr);
    c_surface::set(0, surface);
    c_surface_tiling::refresh_tiling_render_targets();
    restore_last_viewport();
    restore_last_scissor_rect();
}

void c_rasterizer_states::setup_targets_simple(void)
{
    c_surface::set_all(_surface_depth_stencil, _surface_accum_LDR, _surface_disable, _surface_disable, _surface_disable);
}

void c_rasterizer_states::setup_targets_shadow_generate(bool clear_targets, long width, long height, e_surface shadow_surface)
{
    if (shadow_surface == _surface_disable)
    {
        shadow_surface = _surface_shadow_0;
    }

    c_surface::set_all(shadow_surface, _surface_disable, _surface_disable, _surface_disable, _surface_disable);
    c_rasterizer_shaders::set_pixel_shader(0, _entry_point_default);
    end_high_quality_blend();

    if (clear_targets)
    {
        short_rectangle2d viewport;
        viewport.x0 = viewport.y0 = 0;
        viewport.x1 = static_cast<short>(width);
        viewport.y1 = static_cast<short>(height);
        set_viewport(viewport, 0.0f, 1.0f);
        c_rasterizer::clear(0x10, 0xFFFFFFFF, 1.0f, 0);
    }

    restore_last_viewport();
    restore_last_scissor_rect();
}

void c_rasterizer_states::setup_targets_shadow_apply(void)
{
    c_surface_tiling::refresh_tiling_render_targets();
}

void c_rasterizer_states::setup_targets_dynamic_light(D3DSurface * color_surface, D3DSurface * depth_surface)
{
    c_surface::set_depth_stencil(depth_surface);
    c_surface::set(0, color_surface, true);
    end_high_quality_blend();
    c_surface_tiling::refresh_tiling_render_targets();
}

void c_rasterizer_states::setup_targets_distortion(short_rectangle2d const * pixel_bounds, bool depth_test)
{
    e_surface depth_surface = _surface_depth_stencil;
    if (depth_test)
    {
        depth_surface = _surface_depth_stencil_ms;
    }
    else
    {
        depth_surface = _surface_disable;
        set_z_buffer_mode(_z_buffer_mode_off);
    }

    c_surface::set_all(depth_surface, _surface_distortion, _surface_disable, _surface_disable, _surface_disable);

    vector4d clear_color;
    clear_color.i = 16.0f;
    clear_color.j = 16.0f;
    clear_color.k = 0.0f;
    clear_color.l = 0.0f;
    c_rasterizer::clearf(1, &clear_color, 0.0f, 0);

    set_viewport(*pixel_bounds, 0.0f, 1.0f);
    set_scissor_rect(pixel_bounds);
}

void c_rasterizer_states::set_npatch_state(float tessellation)
{
}

void c_rasterizer_states::set_tessellation_mode(e_rasterizer_tessellation_mode mode)
{
    switch (mode)
    {
    case _rasterizer_tessellation_mode_none:
        c_rasterizer::get_device()->SetRenderState(D3DRS_TESSELLATIONMODE, D3DTM_DISCRETE);
        break;
    case _rasterizer_tessellation_mode_continuous:
        c_rasterizer::get_device()->SetRenderState(D3DRS_TESSELLATIONMODE, D3DTM_CONTINUOUS);
        break;
    case _rasterizer_tessellation_mode_per_edge:
        c_rasterizer::get_device()->SetRenderState(D3DRS_TESSELLATIONMODE, D3DTM_PEREDGE);
        break;
    default:
        break;
    }
}

void c_rasterizer_states::set_tessellation_level(float max_level, float min_level)
{
    c_rasterizer::get_device()->SetRenderState(D3DRS_MAXTESSELLATIONLEVEL, *reinterpret_cast<unsigned long *>(&max_level));
    c_rasterizer::get_device()->SetRenderState(D3DRS_MINTESSELLATIONLEVEL, *reinterpret_cast<unsigned long *>(&min_level));
}

void c_rasterizer_states::reset_npatch_state(void)
{
}

void c_rasterizer_states::text_setup(void)
{
    set_z_buffer_mode(_z_buffer_mode_off);
    c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_trilinear);
    set_cull_mode(_cull_mode_off);
    set_color_write_enable(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE);
    set_alpha_blend_mode(_alpha_blend_multiply);
}

void c_rasterizer_states::set_viewport(short_rectangle2d const & bounds, float min_z, float max_z)
{
    D3DVIEWPORT9 viewport = { 0 };
    float scale = 1.0f;

    viewport.X = bounds.x0;
    viewport.Y = bounds.y0;
    viewport.Width = bounds.x1 - bounds.x0;
    viewport.Height = bounds.y1 - bounds.y0;
    viewport.MinZ = min_z;
    viewport.MaxZ = max_z;

    scale = ((render_debug_viewport_scale > 0.0f) ? render_debug_viewport_scale : 0.0f) < 1.0f
        ? ((render_debug_viewport_scale > 0.0f) ? render_debug_viewport_scale : 0.0f)
        : 1.0f;

    viewport.X = static_cast<long>(viewport.X * scale);
    viewport.Y = static_cast<long>(viewport.Y * scale);
    viewport.Width = static_cast<long>(viewport.Width * scale);
    viewport.Height = static_cast<long>(viewport.Height * scale);

    D3DVIEWPORTF9 viewport_float = { 0 };
    viewport_float.X = viewport.X * scale;
    viewport_float.Y = viewport.Y * scale;
    viewport_float.Width = viewport.Width * scale;
    viewport_float.Height = viewport.Height * scale;
    viewport_float.MinZ = viewport.MinZ;
    viewport_float.MaxZ = viewport.MaxZ;

    c_rasterizer::get_device()->SetViewportF(&viewport_float);
}

void c_rasterizer_states::restore_last_viewport(void)
{
    set_viewport(g_last_viewport, 0.0f, 1.0f);
}

short_rectangle2d const * c_rasterizer_states::get_last_viewport(void)
{
    return &g_last_viewport;
}

void c_rasterizer_states::restore_last_scissor_rect(void)
{
    set_scissor_rect(&g_last_scissor_rect);
}

void c_rasterizer_states::begin_high_quality_blend(void)
{
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIGHPRECISIONBLENDENABLE, TRUE);
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIGHPRECISIONBLENDENABLE1, TRUE);
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIGHPRECISIONBLENDENABLE2, TRUE);
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIGHPRECISIONBLENDENABLE3, TRUE);
}

void c_rasterizer_states::end_high_quality_blend(void)
{
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIGHPRECISIONBLENDENABLE, FALSE);
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIGHPRECISIONBLENDENABLE1, FALSE);
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIGHPRECISIONBLENDENABLE2, FALSE);
    c_rasterizer::get_device()->SetRenderState_Inline(D3DRS_HIGHPRECISIONBLENDENABLE3, FALSE);
}
