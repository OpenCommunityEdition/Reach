#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_dynamic_render_targets.cpp"

/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>
#include <math.h>

#include "omaha\rasterizer\rasterizer_dynamic_render_targets.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\bitmaps\bitmap_tag_definition.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\runtime_state.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

D3DSurface * x_global_accumulation_surface;
D3DSurface * x_global_normal_surface;
D3DSurface * x_global_albedo_surface;
D3DSurface * x_global_depth_stencil_surface;

s_static_array<long, c_dynamic_render_targets::k_maximum_dynamic_render_targets> c_dynamic_render_targets::m_used_targets;
s_data_array * c_dynamic_render_targets::m_targets;
long c_dynamic_render_targets::allocated_flags;

c_rasterizer_texture_ref x_global_depth_texture;
c_rasterizer_texture_ref x_global_accumulation_texture;
c_rasterizer_texture_ref x_global_albedo_texture;
c_rasterizer_texture_ref x_global_normal_texture;

/* ---------- public code */

void c_dynamic_render_targets::shell_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(43, m_targets==NULL);
    m_targets = data_new("dynamic render targets", k_maximum_dynamic_render_targets, sizeof(s_dynamic_render_target), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 44, g_runtime_state_allocation);
}

void c_dynamic_render_targets::initialize(void)
{
    data_make_valid(m_targets);
    m_used_targets.set_all(NONE);
    allocate_global_temporary_buffers();
}

void c_dynamic_render_targets::dispose(void)
{
    if (m_targets != NULL)
    {
        data_make_invalid(m_targets);
    }
    c_rasterizer_texture_ref::release(x_global_accumulation_texture);
    c_rasterizer_texture_ref::release(x_global_normal_texture);
    c_rasterizer_texture_ref::release(x_global_depth_texture);
}

void c_dynamic_render_targets::shell_dispose(void)
{
    if (m_targets != NULL)
    {
        data_dispose(m_targets, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 83);
        m_targets = NULL;
    }
}

void c_dynamic_render_targets::idle(void)
{
}

long c_dynamic_render_targets::allocate_target(
    e_render_target_type target_type,
    long width,
    long height,
    long target_handle,
    long frame_index,
    char const * name)
{
    long datum_index = NONE;
    bool allowed = target_type == _dynamic_render_target_type_code || !TEST_BIT(allocated_flags, target_type);
    if (allowed)
    {
        SET_FLAG(allocated_flags, target_type, true);

        if (target_handle == NONE)
        {
            datum_index = datum_new(m_targets);
            m_used_targets[target_type] = datum_index;
        }
        else
        {
            datum_index = datum_try_and_get(m_targets, target_handle) == NULL ? NONE : target_handle;
        }

        if (datum_index != NONE)
        {
            s_dynamic_render_target * target = static_cast<s_dynamic_render_target *>(datum_get(m_targets, datum_index));
            target->target_type = target_type;
            target->frame_allocated = frame_index;

            {
                long tex_width;
                long tex_height;
                x_global_albedo_texture.get_width_height(0, &tex_width, &tex_height);
                assert_tag_debug_untracked_jul_11_2011(155, tex_width==width && tex_height==height);
                x_global_normal_texture.get_width_height(0, &tex_width, &tex_height);
                assert_tag_debug_untracked_jul_11_2011(157, tex_width==width && tex_height==height);
                x_global_accumulation_texture.get_width_height(0, &tex_width, &tex_height);
                assert_tag_debug_untracked_jul_11_2011(159, tex_width==width && tex_height==height);
            }

            target->accumulation_texture = x_global_accumulation_texture;
            target->albedo_texture = x_global_albedo_texture;
            target->normal_texture = x_global_normal_texture;
            target->depth_texture = x_global_depth_texture;
            target->depth_stencil_surface = x_global_depth_stencil_surface;
            target->albedo_surface = x_global_albedo_surface;
            target->normal_surface = x_global_normal_surface;
            target->accumulation_surface = x_global_accumulation_surface;
            csstrnzcpy(target->name, name, sizeof(target->name));
        }
    }
    return datum_index;
}

bool c_dynamic_render_targets::target_allocated(e_render_target_type target_type)
{
    return m_used_targets[static_cast<long>(target_type)] != NONE;
}

long c_dynamic_render_targets::get_target_index_from_type(e_render_target_type target_type)
{
    return m_used_targets[static_cast<long>(target_type)];
}

s_dynamic_render_target * c_dynamic_render_targets::get_target_from_target_type(e_render_target_type target_type)
{
    vassert_tag_debug_untracked_jul_11_2011(197, target_type != _dynamic_render_target_type_code, "code must maintain it's own reference to a target datum");

    long index = m_used_targets[static_cast<long>(target_type)];
    if (index != NONE)
    {
        return get_target(index);
    }
    return NULL;
}

s_dynamic_render_target * c_dynamic_render_targets::get_target(long target_handle)
{
    return static_cast<s_dynamic_render_target *>(datum_get(m_targets, target_handle));
}

void c_dynamic_render_targets::allocate_global_temporary_buffers(void)
{
    enum
    {
        k_buffer_width = 384,
        k_buffer_height = 384,
    };
    long const width = k_buffer_width;
    long const height = k_buffer_height;
    long buffer_width = width;
    long texture_height = height;
    D3DMULTISAMPLE_TYPE multisample = D3DMULTISAMPLE_NONE;
    long edram_offset = static_cast<long>(ceil(static_cast<float>(k_buffer_width) / 80.0f) * ceil(static_cast<float>(k_buffer_height) / 16.0f));
    void * alias_buffer = NULL;

    x_global_albedo_texture = c_rasterizer_texture_ref::allocate(
        buffer_width,
        texture_height,
        1,
        D3DFMT_A8R8G8B8,
        D3DMULTISAMPLE_NONE,
        false,
        _bitmap_type_2d,
        true,
        NULL);
    x_global_accumulation_texture = x_global_albedo_texture;

    D3DTexture * alias_d3d_texture = c_render_surfaces_interface::get_surface_default(_surface_normal)->get_d3d_texture();
    assert_tag_debug_untracked_jul_11_2011(268, alias_d3d_texture);
    alias_buffer = reinterpret_cast<void *>(alias_d3d_texture->Format.BaseAddress << 12);

    x_global_normal_texture = c_rasterizer_texture_ref::allocate(
        buffer_width,
        texture_height,
        1,
        MAKED3DFMT(GPUTEXTUREFORMAT_2_10_10_10, GPUENDIAN_8IN32, TRUE, GPUSIGN_ALL_UNSIGNED, GPUNUMFORMAT_FRACTION, GPUSWIZZLE_ABGR),
        D3DMULTISAMPLE_NONE,
        false,
        _bitmap_type_2d,
        true,
        alias_buffer);

    alias_buffer = NULL;
    {
        D3DTexture * alias_d3d_texture = c_render_surfaces_interface::get_surface_default(_surface_depth_stencil)->get_d3d_texture();
        assert_tag_debug_untracked_jul_11_2011(287, alias_d3d_texture);
        alias_buffer = reinterpret_cast<void *>(alias_d3d_texture->Format.BaseAddress << 12);
    }

    x_global_depth_texture = c_rasterizer_texture_ref::allocate(
        buffer_width,
        texture_height,
        1,
        D3DFMT_D24FS8,
        D3DMULTISAMPLE_NONE,
        false,
        _bitmap_type_2d,
        true,
        alias_buffer);

    D3DSURFACE_PARAMETERS params;
    memset(&params, 0, sizeof(params));
    params.Base = 0;
    params.ColorExpBias = 0;
    params.HierarchicalZBase = 0;
    HRESULT hr = c_rasterizer::get_device()->CreateDepthStencilSurface(
        buffer_width,
        texture_height,
        D3DFMT_D24FS8,
        multisample,
        0,
        FALSE,
        &x_global_depth_stencil_surface,
        &params);

    params.Base = edram_offset;
    params.HierarchicalZBase = 0xFFFFFFFF;
    hr &= c_rasterizer::get_device()->CreateRenderTarget(
        buffer_width,
        texture_height,
        static_cast<D3DFORMAT>(MAKESRGBFMT(D3DFMT_A8R8G8B8)),
        multisample,
        0,
        FALSE,
        &x_global_albedo_surface,
        &params);

    hr &= c_rasterizer::get_device()->CreateRenderTarget(
        buffer_width,
        texture_height,
        static_cast<D3DFORMAT>(MAKESRGBFMT(D3DFMT_A8R8G8B8)),
        multisample,
        0,
        FALSE,
        &x_global_accumulation_surface,
        &params);

    params.Base = edram_offset * 2;
    hr &= c_rasterizer::get_device()->CreateRenderTarget(
        buffer_width,
        texture_height,
        static_cast<D3DFORMAT>(MAKED3DFMT(GPUTEXTUREFORMAT_2_10_10_10, GPUENDIAN_8IN32, TRUE, GPUSIGN_ALL_UNSIGNED, GPUNUMFORMAT_FRACTION, GPUSWIZZLE_ABGR)),
        multisample,
        0,
        FALSE,
        &x_global_normal_surface,
        &params);

    params.Base = edram_offset;
    params.HierarchicalZBase = 0xFFFFFFFF;
    assert_tag_debug_untracked_jul_11_2011(357, SUCCEEDED(hr));
}

/* ---------- private code */
