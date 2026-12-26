#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_textures_xenon_formats.cpp"

/* ---------- headers */

#include "omaha\rasterizer\rasterizer_textures_xenon_formats.h"

#include "blamlib\xenon_d3d_library.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\rasterizer\rasterizer_primitives.h"

/* ---------- prototypes */

namespace xenon_d3d
{
    bool initialize(void);
}

/* ---------- constants */

enum
{
    k_gpu_sign_all_bias = GPUSIGN_BIAS | (GPUSIGN_BIAS << 2) | (GPUSIGN_BIAS << 4) | (GPUSIGN_BIAS << 6),
    k_gpu_swizzle_alpha = GPUSWIZZLE_0 | (GPUSWIZZLE_0 << 3) | (GPUSWIZZLE_0 << 6) | (GPUSWIZZLE_W << 9),
    k_gpu_swizzle_dxt5_red = GPUSWIZZLE_W | (GPUSWIZZLE_Y << 3) | (GPUSWIZZLE_Z << 6) | (GPUSWIZZLE_X << 9),
    k_gpu_swizzle_dxt5_green = GPUSWIZZLE_X | (GPUSWIZZLE_W << 3) | (GPUSWIZZLE_Z << 6) | (GPUSWIZZLE_Y << 9),
    k_gpu_swizzle_dxt5_blue = GPUSWIZZLE_X | (GPUSWIZZLE_Y << 3) | (GPUSWIZZLE_W << 6) | (GPUSWIZZLE_Z << 9)
};

/* ---------- globals */

unsigned long const g_gputextureformat_to_srgb_gputextureformat_table[64] =
{
    0, 1, 2, 3, 4, 5,
    GPUTEXTUREFORMAT_8_8_8_8_AS_16_16_16_16,
    GPUTEXTUREFORMAT_2_10_10_10_AS_16_16_16_16,
    8, 9, 10, 11, 12, 13, 14, 15,
    GPUTEXTUREFORMAT_10_11_11_AS_16_16_16_16,
    GPUTEXTUREFORMAT_11_11_10_AS_16_16_16_16,
    GPUTEXTUREFORMAT_DXT1_AS_16_16_16_16,
    GPUTEXTUREFORMAT_DXT2_3_AS_16_16_16_16,
    GPUTEXTUREFORMAT_DXT4_5_AS_16_16_16_16,
    21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63
};

/* ---------- public code */

unsigned long c_rasterizer::bitmap_format_to_hardware_format_xenon_unchecked(short format, bool tiled, bool color_srgb, bool alpha_srgb)
{
    static unsigned long const hardware_formats[k_bitmap_format_count] =
    {
        D3DFMT_A8,
        D3DFMT_L8,
        MAKED3DFMT(GPUTEXTUREFORMAT_8, GPUENDIAN_NONE, TRUE, GPUSIGN_ALL_UNSIGNED, GPUNUMFORMAT_FRACTION, GPUSWIZZLE_ABGR),
        D3DFMT_A8L8,
        -1,
        -1,
        D3DFMT_R5G6B5,
        -1,
        D3DFMT_A1R5G5B5,
        D3DFMT_A4R4G4B4,
        D3DFMT_X8R8G8B8,
        D3DFMT_A8R8G8B8,
        -1,
        -1,
        D3DFMT_DXT1,
        D3DFMT_DXT3,
        D3DFMT_DXT5,
        D3DFMT_A4R4G4B4 | D3DFORMAT_SIGNX_MASK | D3DFORMAT_SIGNY_MASK | D3DFORMAT_SIGNZ_MASK | D3DFORMAT_SIGNW_MASK,
        -1,
        -1,
        -1,
        -1,
        D3DFMT_V8U8,
        -1,
        D3DFMT_A32B32G32R32F,
        D3DFMT_A16B16G16R16F_EXPAND,
        (D3DFMT_R16F_EXPAND & ~D3DFORMAT_SWIZZLE_MASK) | (GPUSWIZZLE_ORRR << D3DFORMAT_SWIZZLE_SHIFT),
        D3DFMT_R16F_EXPAND,
        D3DFMT_Q8W8V8U8,
        D3DFMT_A2R10G10B10,
        D3DFMT_A16B16G16R16,
        D3DFMT_V16U16,
        D3DFMT_L16,
        D3DFMT_G16R16,
        (D3DFMT_Q16W16V16U16 & ~D3DFORMAT_SWIZZLE_MASK) | (GPUSWIZZLE_RGBA << D3DFORMAT_SWIZZLE_SHIFT),
        D3DFMT_DXT3A,
        D3DFMT_DXT5A,
        (D3DFMT_DXT3A_1111 & ~D3DFORMAT_SWIZZLE_MASK) | (GPUSWIZZLE_ARGB << D3DFORMAT_SWIZZLE_SHIFT),
        D3DFMT_DXN | (k_gpu_sign_all_bias << D3DFORMAT_SIGNX_SHIFT),
        D3DFMT_CTX1 | (k_gpu_sign_all_bias << D3DFORMAT_SIGNX_SHIFT),
        (D3DFMT_DXT3A & ~D3DFORMAT_SWIZZLE_MASK) | (k_gpu_swizzle_alpha << D3DFORMAT_SWIZZLE_SHIFT),
        (D3DFMT_DXT3A & ~D3DFORMAT_SWIZZLE_MASK) | (GPUSWIZZLE_OBGR << D3DFORMAT_SWIZZLE_SHIFT),
        (D3DFMT_DXT5A & ~D3DFORMAT_SWIZZLE_MASK) | (k_gpu_swizzle_alpha << D3DFORMAT_SWIZZLE_SHIFT),
        (D3DFMT_DXT5A & ~D3DFORMAT_SWIZZLE_MASK) | (GPUSWIZZLE_OBGR << D3DFORMAT_SWIZZLE_SHIFT),
        (D3DFMT_DXN & ~D3DFORMAT_SWIZZLE_MASK) | (GPUSWIZZLE_GRRR << D3DFORMAT_SWIZZLE_SHIFT),
        (D3DFMT_DXT5 & ~D3DFORMAT_SWIZZLE_MASK) | (k_gpu_swizzle_dxt5_red << D3DFORMAT_SWIZZLE_SHIFT),
        (D3DFMT_DXT5 & ~D3DFORMAT_SWIZZLE_MASK) | (k_gpu_swizzle_dxt5_green << D3DFORMAT_SWIZZLE_SHIFT),
        (D3DFMT_DXT5 & ~D3DFORMAT_SWIZZLE_MASK) | (k_gpu_swizzle_dxt5_blue << D3DFORMAT_SWIZZLE_SHIFT),
        D3DFMT_D24S8
    };

    assert_tag_debug_untracked_jul_11_2011(149, format>=0 && format<k_bitmap_format_count);

    unsigned long hardware_format = hardware_formats[format];
    if (hardware_format != -1)
    {
        if (!tiled)
            hardware_format = MAKELINFMT(hardware_format);
        if (color_srgb)
            hardware_format = MAKE_GOOD_SRGB_FMT(hardware_format);
        if (alpha_srgb)
            hardware_format = (hardware_format & ~D3DFORMAT_SIGNW_MASK) | (GPUSIGN_GAMMA << D3DFORMAT_SIGNW_SHIFT);
    }
    return hardware_format;
}

unsigned long bitmap_clear_special_flags(unsigned long format)
{
    format = MAKELINFMT(format);
    format = (format & ~(D3DFORMAT_TEXTUREFORMAT_MASK | D3DFORMAT_SIGNX_MASK | D3DFORMAT_SIGNY_MASK | D3DFORMAT_SIGNZ_MASK)) |
        g_gputextureformat_to_srgb_gputextureformat_table[format & D3DFORMAT_TEXTUREFORMAT_MASK];
    format &= ~D3DFORMAT_SIGNW_MASK;
    return format;
}

short c_rasterizer::bitmap_guess_raw_format_from_xenon_d3d_format(unsigned long format)
{
    short result = -1;
    if (format != -1)
    {
        unsigned long raw_format = bitmap_clear_special_flags(format);
        for (short bitmap_format = 0; bitmap_format < k_bitmap_format_count; ++bitmap_format)
        {
            unsigned long candidate_format = bitmap_format_to_hardware_format_xenon_unchecked(bitmap_format, true, false, false);
            unsigned long hardware_format = bitmap_clear_special_flags(candidate_format);
            if (raw_format == hardware_format)
            {
                result = bitmap_format;
                break;
            }
        }
    }
    return result;
}

long c_rasterizer::get_bitmap_size(long bitmap_group_index, long bitmap_index, long * format)
{
    bitmap_group const * bitmap = static_cast<bitmap_group const *>(tag_get(BITMAP_GROUP_TAG, bitmap_group_index));
    struct bitmap_data const * image = static_cast<struct bitmap_data const *>(tag_block_get_element_with_size(
        &bitmap->bitmaps, PIN(bitmap_index, 0, bitmap->bitmaps.count - 1), sizeof(struct bitmap_data)));
    *format = static_cast<short>(image->format);
    unsigned long d3d_format = bitmap_format_to_hardware_format_xenon_unchecked(image->format, true, true, true);
    unsigned int size = 0;
    if (xenon_d3d::initialize())
    {
        xenon_d3d::create_texture(image->type, image->width, image->height, image->depth,
            image->mipmap_count_excluding_highest + 1, static_cast<D3DFORMAT>(d3d_format), &size, NULL, -1);
    }
    return size;
}
