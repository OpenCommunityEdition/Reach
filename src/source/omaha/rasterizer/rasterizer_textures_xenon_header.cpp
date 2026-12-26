/* ---------- headers */

#include "omaha\rasterizer\rasterizer_textures_xenon_header.h"

#include <xtl.h>
#include <xgraphics.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\bitmaps\bitmaps.h"
#include "omaha\cseries\cseries.h"
#include "omaha\rasterizer\rasterizer_textures.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_textures_xenon_header.cpp"

/* ---------- constants */

#ifndef FLAG
#define FLAG(bit) (1 << (bit))
#endif

/* ---------- definitions */

/* ---------- prototypes */

void initialize_xenon_texture_header_internal(
    bitmap_data const * tag_bitmap_data,
    D3DBaseTexture * texture_header,
    unsigned long * out_base_size,
    unsigned long * out_mip_size,
    bool high_res);

/* ---------- globals */

/* ---------- public code */

void c_rasterizer_texture_ref::initialize_xenon_texture_header(
    bitmap_data const * tag_bitmap_data,
    D3DBaseTexture * texture_header)
{
    initialize_xenon_texture_header_internal(tag_bitmap_data, texture_header, NULL, NULL, true);
}

void initialize_xenon_texture_header_internal(
    bitmap_data const * tag_bitmap_data,
    D3DBaseTexture * texture_header,
    unsigned long * out_base_size,
    unsigned long * out_mip_size,
    bool high_res)
{
    assert_tag_debug_untracked_jul_11_2011(23, tag_bitmap_data);
    assert_tag_debug_untracked_jul_11_2011(24, texture_header);

    unsigned long xenon_d3d_format = c_rasterizer_texture_ref::get_xenon_d3d_format(tag_bitmap_data);
    bool high_res_valid = TEST_BIT(tag_bitmap_data->more_flags, _bitmap_high_res_offset_valid_bit) != 0;
    unsigned long mipmap_offset = (high_res_valid && high_res) ? tag_bitmap_data->high_res_pixels_offset : XGHEADER_CONTIGUOUS_MIP_OFFSET;
    long base_mip_level = (high_res_valid && !high_res) ? 1 : 0;

    unsigned int base_size = 0;
    unsigned int mips_size = 0;

    unsigned int mip_width = tag_bitmap_data->width >> base_mip_level;
    unsigned int height = tag_bitmap_data->height >> base_mip_level;
    unsigned int levels = (tag_bitmap_data->mipmap_count_excluding_highest + 1) - base_mip_level;
    unsigned long flags = (levels == 1) ? XGHEADEREX_NONPACKED : 0;
    unsigned int pitch = 0;

    switch (static_cast<unsigned char>(tag_bitmap_data->type))
    {
    case _bitmap_type_2d:
        {
            unsigned int size = XGSetTextureHeaderEx(
                mip_width,
                height,
                levels,
                D3DUSAGE_CPU_CACHED_MEMORY,
                static_cast<D3DFORMAT>(xenon_d3d_format),
                tag_bitmap_data->exponent_bias,
                flags,
                tag_bitmap_data->pixels_offset,
                mipmap_offset,
                pitch,
                static_cast<D3DTexture *>(texture_header),
                &base_size,
                &mips_size);
        }
        break;
    case _bitmap_type_3d:
        {
            unsigned int size = XGSetVolumeTextureHeaderEx(
                mip_width,
                height,
                (tag_bitmap_data->depth >> base_mip_level) > 1 ? (tag_bitmap_data->depth >> base_mip_level) : 1,
                levels,
                D3DUSAGE_CPU_CACHED_MEMORY,
                static_cast<D3DFORMAT>(xenon_d3d_format),
                tag_bitmap_data->exponent_bias,
                flags,
                tag_bitmap_data->pixels_offset,
                mipmap_offset,
                static_cast<D3DVolumeTexture *>(texture_header),
                &base_size,
                &mips_size);
        }
        break;
    case _bitmap_type_cube_map:
        {
            unsigned int size = XGSetCubeTextureHeaderEx(
                mip_width,
                levels,
                D3DUSAGE_CPU_CACHED_MEMORY,
                static_cast<D3DFORMAT>(xenon_d3d_format),
                tag_bitmap_data->exponent_bias,
                flags,
                tag_bitmap_data->pixels_offset,
                mipmap_offset,
                static_cast<D3DCubeTexture *>(texture_header),
                &base_size,
                &mips_size);
        }
        break;
    case _bitmap_type_array:
        {
            unsigned int size = XGSetArrayTextureHeaderEx(
                mip_width,
                height,
                tag_bitmap_data->depth,
                levels,
                D3DUSAGE_CPU_CACHED_MEMORY,
                static_cast<D3DFORMAT>(xenon_d3d_format),
                tag_bitmap_data->exponent_bias,
                flags,
                tag_bitmap_data->pixels_offset,
                mipmap_offset,
                pitch,
                static_cast<D3DArrayTexture *>(texture_header),
                &base_size,
                &mips_size);
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(136, "unreachable");
        break;
    }

    if (out_base_size != NULL)
    {
        *out_base_size = base_size;
    }
    if (out_mip_size != NULL)
    {
        *out_mip_size = mips_size;
    }
}

void c_rasterizer_texture_ref::initialize_xenon_texture_header_with_data(
    bitmap_data const * tag_bitmap_data,
    D3DBaseTexture * texture_header,
    void * base_pixels)
{
    initialize_xenon_texture_header(tag_bitmap_data, texture_header);
    if (TEST_BIT(tag_bitmap_data->more_flags, _bitmap_high_res_offset_valid_bit))
    {
        XGOffsetBaseTextureAddress(texture_header, NULL, base_pixels);
        texture_header->Format.MinMipLevel = 1;
    }
    else
    {
        XGOffsetResourceAddress(texture_header, base_pixels);
    }
}

void c_rasterizer_texture_ref::update_xenon_texture_header_with_high_res_data(
    bitmap_data const * tag_bitmap_data,
    D3DBaseTexture * texture_header,
    void * high_res_pixels)
{
    assert_tag_debug_untracked_jul_11_2011(188, TEST_BIT(tag_bitmap_data->more_flags, _bitmap_high_res_offset_valid_bit));
    assert_tag_debug_untracked_jul_11_2011(189, texture_header->Format.BaseAddress==0);

    XGOffsetBaseTextureAddress(texture_header, high_res_pixels, NULL);
    texture_header->Format.MinMipLevel = 0;
}

void c_rasterizer_texture_ref::initialize_xenon_high_res_texture_header(
    bitmap_data const * tag_bitmap_data,
    D3DBaseTexture * texture_header)
{
    assert_tag_debug_untracked_jul_11_2011(203, TEST_BIT(tag_bitmap_data->more_flags, _bitmap_high_res_offset_valid_bit));
    initialize_xenon_texture_header_internal(tag_bitmap_data, texture_header, NULL, NULL, true);
}

void c_rasterizer_texture_ref::initialize_xenon_high_res_texture_header_with_data(
    bitmap_data const * tag_bitmap_data,
    D3DBaseTexture * texture_header,
    void * base_pixels,
    void * high_res_pixels)
{
    initialize_xenon_high_res_texture_header(tag_bitmap_data, texture_header);
    XGOffsetBaseTextureAddress(texture_header, high_res_pixels, base_pixels);
    if (base_pixels == NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(220, texture_header->Format.MinMipLevel==0);
        texture_header->Format.MaxMipLevel = 0;
    }
}

long c_rasterizer_texture_ref::get_high_res_mipmap_size(
    bitmap_data const * tag_bitmap_data)
{
    long result = 0;
    if (tag_bitmap_data->mipmap_count_excluding_highest > 0)
    {
        bitmap_data bitmap_copy(*tag_bitmap_data);
        SET_FLAG(bitmap_copy.more_flags, _bitmap_high_res_offset_valid_bit, false);

        D3DBaseTexture texture_header;
        unsigned long base_mip_size;
        unsigned long mipmap_size;
        initialize_xenon_texture_header_internal(&bitmap_copy, &texture_header, &base_mip_size, &mipmap_size, false);
        if (mipmap_size > 0)
        {
            result = base_mip_size;
        }
    }
    return result;
}

bitmap_data::bitmap_data(bitmap_data const & other) :
    width(other.width),
    height(other.height),
    depth(other.depth),
    more_flags(other.more_flags),
    type(other.type),
    pad7(other.pad7),
    format(other.format),
    flags(other.flags),
    exponent_bias(other.exponent_bias),
    registration_point(other.registration_point),
    mipmap_count_excluding_highest(other.mipmap_count_excluding_highest),
    curve(other.curve),
    interleaved_interop_index(other.interleaved_interop_index),
    interleaved_texture_index(other.interleaved_texture_index),
    pixels_offset(other.pixels_offset),
    pixels_size(other.pixels_size),
    high_res_pixels_offset(other.high_res_pixels_offset),
    high_res_pixels_size(other.high_res_pixels_size),
    internal_hardware_format(other.internal_hardware_format),
    base_address(other.base_address)
{
}

long c_rasterizer_texture_ref::get_base_pixels_size(
    bitmap_data const * tag_bitmap_data)
{
    long result = 0;
    if (tag_bitmap_data->mipmap_count_excluding_highest >= 0)
    {
        bitmap_data bitmap_copy(*tag_bitmap_data);
        SET_FLAG(bitmap_copy.more_flags, _bitmap_high_res_offset_valid_bit, false);

        D3DBaseTexture texture_header;
        unsigned long base_mip_size;
        unsigned long mipmap_size;
        initialize_xenon_texture_header_internal(&bitmap_copy, &texture_header, &base_mip_size, &mipmap_size, false);
        if (mipmap_size > 0)
        {
            result = mipmap_size;
        }
        else
        {
            result = base_mip_size;
        }
    }
    return result;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
