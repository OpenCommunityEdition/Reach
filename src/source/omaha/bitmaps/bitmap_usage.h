#pragma once
#ifndef __BITMAP_USAGE_H__
#define __BITMAP_USAGE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitmap_usage
{
public:
    enum e_format
    {
        _format_use_default = 0,
        _format_best_compressed_color,
        _format_best_uncompressed_color,
        _format_best_compressed_bump,
        _format_best_uncompressed_bump,
        _format_best_compressed_monochrome,
        _format_best_uncompressed_monochrome,
        _format_best_compressed_monochrome_without_alpha,
        _format_unused2,
        _format_unused3,
        _format_unused4,
        _format_unused5,
        _format_unused6,
        _format_color_and_alpha_formats_header,
        _format_dxt1_color_key_alpha,
        _format_dxt3_color_alpha,
        _format_dxt5_color_alpha,
        _format_color_24bit_alpha_8bit,
        _format_monochrome_8bit_alpha_8bit,
        _format_channel_mask,
        _format_color_30bit_alpha_2bit,
        _format_color_48bit_alpha_16bit,
        _format_half_color_alpha,
        _format_float_color_alpha,
        _format_ay8_intensity,
        _format_dxt3a_intensity,
        _format_dxt5a_intensity,
        _format_compressed_monochrome_alpha,
        _format_a4r4g4b4,
        _format_color_only_formats_header,
        _format_monochrome_8bit,
        _format_compressed_color_24bit,
        _format_color_32bit_r11g11b10,
        _format_monochrome_16bit,
        _format_red_green_16bit,
        _format_signed_argb_16bit,
        _format_half_red,
        _format_float_red,
        _format_half_red_green,
        _format_float_red_green,
        _format_half_monochrome,
        _format_compressed_monochrome_4bit,
        _format_compressed_interpolated_monochrome,
        _format_dxt5_red,
        _format_dxt5_green,
        _format_dxt5_blue,
        _format_alpha_only_formats_header,
        _format_dxt3a_alpha,
        _format_dxt5a_alpha,
        _format_alpha_8bit,
        _format_unused13,
        _format_unused14,
        _format_unused15,
        _format_normal_map_formats_header,
        _format_dxn_compressed_normals,
        _format_ctx1_compressed_normals,
        _format_normals_16bit,
        _format_normals_32bit,
        _format_vector_8bit_4channel,
        k_format_count,
    };

    static long get_pc_bitmap_format(e_format format);
    static long get_xenon_bitmap_format(e_format format);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BITMAP_USAGE_H__

