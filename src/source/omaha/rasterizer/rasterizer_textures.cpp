/* ---------- headers */

#include "omaha\rasterizer\rasterizer_textures.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\bitmaps\bitmaps.h"
#include "omaha\cseries\cseries.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_primitives.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_textures.cpp"

/* ---------- constants */

#ifndef FLAG
#define FLAG(bit) (1 << (bit))
#endif

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void * c_rasterizer::texture_lock(
    c_rasterizer_texture_ref texture,
    long flags,
    long * pitch)
{
    D3DTexture * d3d_texture = static_cast<D3DTexture *>(texture.get_d3d_texture());
    void * address = NULL;
    *pitch = 0;

    if (d3d_texture != NULL)
    {
        D3DLOCKED_RECT locked_rect;
        HRESULT result;
        unsigned long lock_flags = 0;
        if (flags == 0)
        {
            lock_flags = D3DLOCK_NOOVERWRITE;
        }

        result = d3d_texture->LockRect(0, &locked_rect, NULL, lock_flags);
        if (SUCCEEDED(result))
        {
            *pitch = locked_rect.Pitch;
            address = locked_rect.pBits;
        }
    }

    return address;
}

void c_rasterizer::texture_unlock(
    c_rasterizer_texture_ref texture)
{
    D3DTexture * d3d_texture = static_cast<D3DTexture *>(texture.get_d3d_texture());
    if (d3d_texture != NULL)
    {
        HRESULT hr = d3d_texture->UnlockRect(0);
    }
}

unsigned long c_rasterizer_texture_ref::get_xenon_d3d_format(
    bitmap_data const * bitmap)
{
    bool color_srgb = false;
    bool alpha_srgb = false;

    if (bitmap->curve == _bitmap_curve_unknown)
    {
        color_srgb = bitmap_format_is_default_srgb(bitmap->format);
    }
    else
    {
        color_srgb = bitmap->curve == _bitmap_curve_xrgb || bitmap->curve == _bitmap_curve_srgb;
    }

    unsigned long d3d_format = c_rasterizer::bitmap_format_to_hardware_format_xenon_unchecked(
        bitmap->format,
        TEST_BIT(bitmap->more_flags, _bitmap_xenon_tiled_bit) != 0,
        color_srgb,
        alpha_srgb);
    return d3d_format;
}

void * c_rasterizer_texture_ref::lock(
    long * pitch)
{
    void * address = NULL;
    D3DTexture * d3d_texture = static_cast<D3DTexture *>(get_d3d_texture());
    D3DLOCKED_RECT locked_rect;
    HRESULT result = d3d_texture->LockRect(0, &locked_rect, NULL, 0);
    if (SUCCEEDED(result))
    {
        *pitch = locked_rect.Pitch;
        address = locked_rect.pBits;
    }
    return address;
}

void c_rasterizer_texture_ref::unlock(void)
{
    D3DTexture * d3d_texture = static_cast<D3DTexture *>(get_d3d_texture());
    d3d_texture->UnlockRect(0);
}

unsigned long c_rasterizer::bitmap_format_to_hardware_format_pc_unchecked(
    short format,
    bool tiled,
    bool color_srgb,
    bool alpha_srgb)
{
    static D3DFORMAT const hardware_formats[k_bitmap_format_count] =
    {
        D3DFMT_A8,                  // _bitmap_format_a8
        D3DFMT_L8,                  // _bitmap_format_y8
        D3DFMT_L8,                  // _bitmap_format_ay8
        D3DFMT_A8L8,                // _bitmap_format_a8y8
        D3DFMT_UNKNOWN,             // _bitmap_format_unused1
        D3DFMT_UNKNOWN,             // _bitmap_format_unused2
        D3DFMT_R5G6B5,              // _bitmap_format_r5g6b5
        D3DFMT_UNKNOWN,             // _bitmap_format_unused3
        D3DFMT_A1R5G5B5,            // _bitmap_format_a1r5g5b5
        D3DFMT_A4R4G4B4,            // _bitmap_format_a4r4g4b4
        D3DFMT_X8R8G8B8,            // _bitmap_format_x8r8g8b8
        D3DFMT_A8R8G8B8,            // _bitmap_format_a8r8g8b8
        D3DFMT_UNKNOWN,             // _bitmap_format_unused4
        D3DFMT_UNKNOWN,             // _bitmap_format_unused5
        D3DFMT_DXT1,                // _bitmap_format_dxt1
        D3DFMT_DXT3,                // _bitmap_format_dxt3
        D3DFMT_DXT5,                // _bitmap_format_dxt5
        D3DFMT_A4R4G4B4,            // _bitmap_format_a4r4g4b4_font
        D3DFMT_UNKNOWN,             // _bitmap_format_unused6
        D3DFMT_UNKNOWN,             // _bitmap_format_unused7
        D3DFMT_UNKNOWN,             // _bitmap_format_software_rgbfp32
        D3DFMT_UNKNOWN,             // _bitmap_format_unused8
        D3DFMT_V8U8,                // _bitmap_format_v8u8
        D3DFMT_UNKNOWN,             // _bitmap_format_g8b8
        D3DFMT_A32B32G32R32F,       // _bitmap_format_abgrfp32
        D3DFMT_A16B16G16R16F,       // _bitmap_format_abgrfp16
        D3DFMT_UNKNOWN,             // _bitmap_format_16f_mono
        D3DFMT_R16F,                // _bitmap_format_16f_red
        D3DFMT_Q8W8V8U8,            // _bitmap_format_q8w8v8u8
        D3DFMT_A2R10G10B10,         // _bitmap_format_a2r10g10b10
        D3DFMT_A16B16G16R16,        // _bitmap_format_a16b16g16r16
        D3DFMT_V16U16,              // _bitmap_format_v16u16
        D3DFMT_L16,                 // _bitmap_format_l16
        D3DFMT_G16R16,              // _bitmap_format_r16g16
        D3DFMT_A16B16G16R16,        // _bitmap_format_abgr16
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt3a
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt5a
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt3a_1111
        D3DFMT_UNKNOWN,             // _bitmap_format_dxn
        D3DFMT_UNKNOWN,             // _bitmap_format_ctx1
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt3a_alpha
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt3a_mono
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt5a_alpha
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt5a_mono
        D3DFMT_UNKNOWN,             // _bitmap_format_dxn_mono_alpha
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt5_red
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt5_green
        D3DFMT_UNKNOWN,             // _bitmap_format_dxt5_blue
        D3DFMT_UNKNOWN,             // _bitmap_format_depth24
    };

    assert_tag_debug_untracked_jul_11_2011(187, format>=0 && format<k_bitmap_format_count);
    unsigned long hardware_format = hardware_formats[format];

    if (tiled)
    {
        assert_tag_debug_untracked_jul_11_2011(193, !tiled && "###ctchou - bug this to me - xenon tiled texture was used on a PC build");
        hardware_format = D3DFMT_UNKNOWN;
    }

    if (alpha_srgb)
    {
        vassert_tag_debug_untracked_jul_11_2011(198, !alpha_srgb, "###ctchou - gamma-corrected alpha channel is not supported on the PC - ");
    }

    return hardware_format;
}

unsigned long c_rasterizer::bitmap_format_to_hardware_format(
    short format,
    bool tiled,
    bool color_srgb,
    bool alpha_srgb)
{
    unsigned long result = bitmap_format_to_hardware_format_xenon_unchecked(
        format,
        tiled,
        color_srgb,
        alpha_srgb);

    if (result != D3DFMT_UNKNOWN)
    {
        HRESULT hr = Direct3D::CheckDeviceFormat(
            get_global_device_caps()->AdapterOrdinal,
            get_global_device_caps()->DeviceType,
            get_global_display_mode()->Format,
            0,
            D3DRTYPE_TEXTURE,
            static_cast<D3DFORMAT>(result));
        if (FAILED(hr))
        {
            result = D3DFMT_UNKNOWN;
        }
    }

    return result;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
