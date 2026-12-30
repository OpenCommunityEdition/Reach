#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_samplers.cpp"

#include <xtl.h>
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_samplers.h"

extern bool screenshot_full_anisotropic(void);
extern long screenshot_get_anisotropic_level(void);
extern long game_time_get(void);
extern bool g_debug_turn_on_cache_render_state;

static D3DTEXTUREADDRESS x_sampler_address_modes[] =
{
    D3DTADDRESS_WRAP, D3DTADDRESS_CLAMP, D3DTADDRESS_MIRROR,
    D3DTADDRESS_BORDER, D3DTADDRESS_MIRRORONCE, D3DTADDRESS_MIRRORONCE_BORDER,
};

int c_rasterizer_samplers::g_render_force_anisotropic_level = 8;
int c_rasterizer_samplers::g_render_force_min_mipmap_level = -1;
int c_rasterizer_samplers::g_render_force_max_mipmap_level = -1;
float c_rasterizer_samplers::g_render_force_mipmap_lodbias = -18.0f;
int c_rasterizer_samplers::g_alpha_test_reference = 128;
int c_rasterizer_samplers::g_render_force_anisotropic_mode;
bool g_debug_show_missing_hi_res_textures;
bool g_debug_show_missing_hi_res_textures_no_flashing;

long c_rasterizer_samplers::x_last_sampler_textures[26] =
{
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
};

static long x_last_sampler_address_modes[26] =
{
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
};

static long x_last_sampler_filter_modes[26] =
{
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
};

void c_rasterizer_samplers::set_sampler_address_mode_custom_device_no_cache(D3DDevice * device, long sampler_index, e_sampler_address_mode address_u, e_sampler_address_mode address_v, e_sampler_address_mode address_w)
{
    device->SetSamplerState_Inline(sampler_index, D3DSAMP_ADDRESSU, x_sampler_address_modes[address_u]);
    device->SetSamplerState_Inline(sampler_index, D3DSAMP_ADDRESSV, x_sampler_address_modes[address_v]);
    device->SetSamplerState_Inline(sampler_index, D3DSAMP_ADDRESSW, x_sampler_address_modes[address_w]);
}

void c_rasterizer_samplers::set_sampler_address_mode(long sampler_index, e_sampler_address_mode address_u, e_sampler_address_mode address_v, e_sampler_address_mode address_w)
{
    long address_mode = (address_u << 8) | (address_v << 4) | address_w;
    if ((!g_debug_turn_on_cache_render_state || x_last_sampler_address_modes[sampler_index] != address_mode)
        && VALID_INDEX(sampler_index, NUMBEROF(x_last_sampler_address_modes)))
    {
        D3DDevice * device = c_rasterizer::get_device();
        x_last_sampler_address_modes[sampler_index] = address_mode;
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_ADDRESSU, x_sampler_address_modes[address_u]);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_ADDRESSV, x_sampler_address_modes[address_v]);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_ADDRESSW, x_sampler_address_modes[address_w]);
    }
}

void c_rasterizer_samplers::set_sampler_filter_mode_custom_device_no_cache(D3DDevice * device, long sampler_index, e_sampler_filter_mode mode)
{
    switch (mode)
    {
    case _sampler_filter_trilinear:
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
        break;
    case _sampler_filter_point:
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_POINT);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
        break;
    case _sampler_filter_anisotropic_2x:
    case _sampler_filter_anisotropic_4x:
    case _sampler_filter_anisotropic_8x:
    case _sampler_filter_anisotropic_16x:
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAXANISOTROPY, mode + 1 - _sampler_filter_anisotropic_2x);
        break;
    case _sampler_filter_bilinear:
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
        break;
    case _sampler_filter_bilinear_point_z:
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_SEPARATEZFILTERENABLE, TRUE);
        device->SetSamplerState(sampler_index, D3DSAMP_MAGFILTERZ, D3DTEXF_POINT);
        device->SetSamplerState(sampler_index, D3DSAMP_MINFILTERZ, D3DTEXF_POINT);
        break;
    case _sampler_filter_trilinear_linear_z:
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_SEPARATEZFILTERENABLE, TRUE);
        device->SetSamplerState(sampler_index, D3DSAMP_MAGFILTERZ, D3DTEXF_LINEAR);
        device->SetSamplerState(sampler_index, D3DSAMP_MINFILTERZ, D3DTEXF_LINEAR);
        break;
    case _sampler_filter_anisotropic_linear_z:
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_SEPARATEZFILTERENABLE, TRUE);
        device->SetSamplerState(sampler_index, D3DSAMP_MAGFILTERZ, D3DTEXF_LINEAR);
        device->SetSamplerState(sampler_index, D3DSAMP_MINFILTERZ, D3DTEXF_LINEAR);
        device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAXANISOTROPY, 2);
        break;
    }
}

void c_rasterizer_samplers::set_sampler_mip_bias_mode(long sampler_index, e_sampler_mip_bias_mode mode)
{
    D3DDevice * device = c_rasterizer::get_device();
    set_sampler_mip_bias_mode_custom_device_no_cache(device, sampler_index, mode);
}

void c_rasterizer_samplers::set_sampler_mip_bias_mode_custom_device_no_cache(D3DDevice * device, long sampler_index, e_sampler_mip_bias_mode mode)
{
    float bias = 2.0f + float(mode) * -0.25f;
    device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPMAPLODBIAS, *reinterpret_cast<DWORD *>(&bias));
}

void c_rasterizer_samplers::set_sampler_filter_mode(long sampler_index, e_sampler_filter_mode mode)
{
    D3DDevice * device = c_rasterizer::get_device();
    assert_tag_debug_untracked_jul_11_2011(217, !g_debug_turn_on_cache_render_state || VALID_INDEX(sampler_index, NUMBEROF(x_last_sampler_filter_modes)));
    if (!g_debug_turn_on_cache_render_state || x_last_sampler_filter_modes[sampler_index] != mode)
    {
        if (VALID_INDEX(sampler_index, NUMBEROF(x_last_sampler_filter_modes)))
            x_last_sampler_filter_modes[sampler_index] = mode;
        set_sampler_filter_mode_custom_device_no_cache(device, sampler_index, mode);
        if (mode != _sampler_filter_point && screenshot_full_anisotropic())
        {
            device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
            device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
            device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
            device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAXANISOTROPY, screenshot_get_anisotropic_level());
        }
    }
    if (mode != _sampler_filter_point)
    {
        if (g_render_force_anisotropic_mode == 2)
        {
            if (g_render_force_anisotropic_level > 0)
            {
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAXANISOTROPY, g_render_force_anisotropic_level);
            }
            else if (g_render_force_anisotropic_level == 0)
            {
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
            }
            else
            {
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_POINT);
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
                device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
            }
        }
        if (g_render_force_min_mipmap_level >= 0)
            device->SetSamplerState_Inline(sampler_index, D3DSAMP_MINMIPLEVEL, g_render_force_min_mipmap_level);
        if (g_render_force_max_mipmap_level >= 0)
            device->SetSamplerState_Inline(sampler_index, D3DSAMP_MAXMIPLEVEL, g_render_force_max_mipmap_level);
        if (g_render_force_mipmap_lodbias > -17.0f)
            device->SetSamplerState_Inline(sampler_index, D3DSAMP_MIPMAPLODBIAS, *reinterpret_cast<DWORD *>(&g_render_force_mipmap_lodbias));
    }
}

void c_rasterizer_samplers::clear_sampler_texture_cache(long sampler_index)
{
    assert_tag_debug_untracked_jul_11_2011(317, VALID_INDEX(sampler_index, NUMBEROF(x_last_sampler_textures)));
    x_last_sampler_textures[sampler_index] = NONE;
}

void c_rasterizer_samplers::set_sampler_texture_custom_device_no_cache(D3DDevice * device, long sampler_index, c_rasterizer_texture_ref texture)
{
    if (texture.get_datum_ref() == NONE || !texture.valid())
        device->SetTexture(sampler_index, NULL);
    else
    {
        D3DBaseTexture * d3d_texture = texture.get_d3d_texture();
        device->SetTexture(sampler_index, d3d_texture);
    }
}

long const c_rasterizer_texture_ref::get_datum_ref(void) const
{
    return m_datum_index;
}

bool c_rasterizer_texture_ref::valid(void) const
{
    return m_datum_index != 0 && m_datum_index != NONE;
}

void c_rasterizer_samplers::set_sampler_texture(long sampler_index, c_rasterizer_texture_ref texture)
{
    D3DDevice * device = c_rasterizer::get_device();
    assert_tag_debug_untracked_jul_11_2011(342, VALID_INDEX(sampler_index, NUMBEROF(x_last_sampler_textures)));
    if (texture.get_datum_ref() == NONE)
    {
        device->SetTexture(sampler_index, NULL);
        x_last_sampler_textures[sampler_index] = NONE;
    }
    else if (!g_debug_turn_on_cache_render_state || x_last_sampler_textures[sampler_index] != texture.get_datum_ref())
    {
        x_last_sampler_textures[sampler_index] = texture.get_datum_ref();
        HRESULT hr;
        if (texture.valid())
        {
            D3DBaseTexture * d3d_texture = texture.get_d3d_texture();
            if (g_debug_show_missing_hi_res_textures && d3d_texture->Format.Dimension == GPUDIMENSION_2D && d3d_texture->Format.MinMipLevel == 1)
            {
                static D3DTexture replacement_header[26];
                device->SetTexture(sampler_index, NULL);
                long flash_channel = (game_time_get() & 63) / 15;
                long width = d3d_texture->Format.Size.TwoD.Width + 1;
                long height = d3d_texture->Format.Size.TwoD.Height + 1;
                long levels = 1;
                D3DFORMAT format = static_cast<D3DFORMAT>(MAKED3DFMT2(
                    d3d_texture->Format.DataFormat, d3d_texture->Format.Endian, d3d_texture->Format.Tiled,
                    d3d_texture->Format.SignX, d3d_texture->Format.SignY, d3d_texture->Format.SignZ, d3d_texture->Format.SignW,
                    d3d_texture->Format.NumFormat,
                    d3d_texture->Format.SwizzleX, d3d_texture->Format.SwizzleY, d3d_texture->Format.SwizzleZ, d3d_texture->Format.SwizzleW));
                DWORD usage = D3DUSAGE_CPU_CACHED_MEMORY;
                usage |= D3DUSAGE_RUNCOMMANDBUFFER_TIMESTAMP;
                XGSetTextureHeaderEx(width, height, levels, usage, format, 0, 0, 0, 0, 0, &replacement_header[sampler_index], NULL, NULL);
                assert_tag_debug_untracked_jul_11_2011(412, VALID_INDEX(sampler_index, NUMBEROF(replacement_header)));
                replacement_header[sampler_index].Format = d3d_texture->Format;
                if (g_debug_show_missing_hi_res_textures_no_flashing)
                {
                    replacement_header[sampler_index].Format.SwizzleX = GPUSWIZZLE_0;
                    replacement_header[sampler_index].Format.SwizzleY = GPUSWIZZLE_1;
                    replacement_header[sampler_index].Format.SwizzleZ = GPUSWIZZLE_1;
                }
                else
                {
                    switch (flash_channel)
                    {
                    case 0:
                        replacement_header[sampler_index].Format.SwizzleX = GPUSWIZZLE_0;
                        break;
                    case 1:
                        replacement_header[sampler_index].Format.SwizzleY = GPUSWIZZLE_0;
                        break;
                    case 2:
                        replacement_header[sampler_index].Format.SwizzleZ = GPUSWIZZLE_0;
                        break;
                    }
                }
                d3d_texture = &replacement_header[sampler_index];
            }
            hr = device->SetTexture(sampler_index, d3d_texture);
        }
        else
        {
            hr = device->SetTexture(sampler_index, NULL);
        }
    }
}

void c_rasterizer_samplers::set_vertex_sampler_address_mode(long sampler_index, e_sampler_address_mode mode)
{
    assert_tag_debug_untracked_jul_11_2011(462, sampler_index >= 0 && sampler_index< 4);
    sampler_index += 20;
    set_sampler_address_mode(sampler_index, mode);
}

void c_rasterizer_samplers::set_vertex_sampler_filter_mode(long sampler_index, e_sampler_filter_mode mode)
{
    assert_tag_debug_untracked_jul_11_2011(476, sampler_index >= 0 && sampler_index< 4);
    sampler_index += 20;
    set_sampler_filter_mode(sampler_index, mode);
}

void c_rasterizer_samplers::set_vertex_sampler_texture(long sampler_index, c_rasterizer_texture_ref texture)
{
    assert_tag_debug_untracked_jul_11_2011(493, sampler_index >= 0 && sampler_index< 4);
    sampler_index += 20;
    set_sampler_texture(sampler_index, texture);
    set_sampler_filter_mode(sampler_index, _sampler_filter_point);
}

void c_rasterizer_samplers::set_sampler_texture_direct(long sampler_index, D3DTexture * texture)
{
    D3DDevice * device = c_rasterizer::get_device();
    HRESULT hr = device->SetTexture(sampler_index, texture);
}

void c_rasterizer_samplers::set_vertex_sampler_d3d_texture(long sampler_index, D3DTexture * texture)
{
    assert_tag_debug_untracked_jul_11_2011(520, sampler_index >= 0 && sampler_index< 4);
    sampler_index += 20;
    c_rasterizer::get_device()->SetTexture(sampler_index, texture);
    set_sampler_filter_mode(sampler_index, _sampler_filter_point);
}

void c_rasterizer_samplers::set_sampler_aniso_filter_custom_device_no_cache(D3DDevice * device, long sampler_index, long level)
{
    device->SetSamplerState(sampler_index, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
    device->SetSamplerState(sampler_index, D3DSAMP_MAXANISOTROPY, level);
}

long c_rasterizer_samplers::get_forced_aniso_filter(void)
{
    long result = 0;
    result = g_render_force_anisotropic_level;
    return result;
}

void c_rasterizer_samplers::clear_sampler_textures(unsigned long mask)
{
    D3DDevice * device = c_rasterizer::get_device();
    unsigned long bit = 1;
    for (long sampler_index = 0; sampler_index < D3DSAMP_MAXSAMPLERS; ++sampler_index)
    {
        if ((mask & bit) && x_last_sampler_textures[sampler_index] != NONE)
        {
            device->SetTexture(sampler_index, NULL);
            x_last_sampler_textures[sampler_index] = NONE;
        }
        bit <<= 1;
    }
}

void c_rasterizer_samplers::force_clear_sampler_textures(unsigned long mask)
{
    D3DDevice * device = c_rasterizer::get_device();
    unsigned long bit = 1;
    for (long sampler_index = 0; sampler_index < D3DSAMP_MAXSAMPLERS; ++sampler_index)
    {
        if ((mask & bit))
        {
            device->SetTexture(sampler_index, NULL);
            x_last_sampler_textures[sampler_index] = NONE;
        }
        bit <<= 1;
    }
}
