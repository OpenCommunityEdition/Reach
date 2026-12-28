#ifndef __JPEG_DECOMPRESSION_SOURCE_H__
#define __JPEG_DECOMPRESSION_SOURCE_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"

/* ---------- constants */

#ifndef JPEGLIB_H
enum
{
    JERR_INPUT_EMPTY = 44,
    JMSG_LENGTH_MAX = 200,
    JMSG_STR_PARM_MAX = 80,
    NUM_QUANT_TBLS = 4,
    NUM_HUFF_TBLS = 4,
    NUM_ARITH_TBLS = 16,
    MAX_COMPS_IN_SCAN = 4,
};
#endif

/* ---------- definitions */

struct jpeg_common_struct;
struct jpeg_decompress_struct;

#ifndef JPEGLIB_H
typedef int boolean;

struct jpeg_error_mgr
{
    void (*error_exit)(jpeg_common_struct * cinfo);
    void (*emit_message)(jpeg_common_struct * cinfo, int msg_level);
    void (*output_message)(jpeg_common_struct * cinfo);
    void (*format_message)(jpeg_common_struct * cinfo, char * buffer);
    void (*reset_error_mgr)(jpeg_common_struct * cinfo);
    int msg_code;
    union
    {
        int i[8];
        char s[JMSG_STR_PARM_MAX];
    } msg_parm;
    int trace_level;
    long num_warnings;
    char const * const * jpeg_message_table;
    int last_jpeg_message;
    char const * const * addon_message_table;
    int first_addon_message;
    int last_addon_message;
};
#endif

struct jpeg_source_mgr
{
    unsigned char const * next_input_byte;
    unsigned int bytes_in_buffer;
    void (*init_source)(jpeg_decompress_struct * cinfo);
    unsigned char (*fill_input_buffer)(jpeg_decompress_struct * cinfo);
    void (*skip_input_data)(jpeg_decompress_struct * cinfo, long num_bytes);
    unsigned char (*resync_to_restart)(jpeg_decompress_struct * cinfo, int desired);
    void (*term_source)(jpeg_decompress_struct * cinfo);
};

#ifndef JPEGLIB_H
struct jpeg_decompress_struct
{
    jpeg_error_mgr * err;
    void * mem;
    void * progress;
    void * client_data;
    unsigned char is_decompressor;
    int global_state;
    jpeg_source_mgr * src;
    unsigned int image_width;
    unsigned int image_height;
    int num_components;
    int jpeg_color_space;
    int out_color_space;
    unsigned int scale_num;
    unsigned int scale_denom;
    double output_gamma;
    unsigned char buffered_image;
    unsigned char raw_data_out;
    int dct_method;
    unsigned char do_fancy_upsampling;
    unsigned char do_block_smoothing;
    unsigned char quantize_colors;
    int dither_mode;
    unsigned char two_pass_quantize;
    int desired_number_of_colors;
    unsigned char enable_1pass_quant;
    unsigned char enable_external_quant;
    unsigned char enable_2pass_quant;
    unsigned int output_width;
    unsigned int output_height;
    int out_color_components;
    int output_components;
    int rec_outbuf_height;
    int actual_number_of_colors;
    unsigned char ** colormap;
    unsigned int output_scanline;
    int input_scan_number;
    unsigned int input_iMCU_row;
    int output_scan_number;
    unsigned int output_iMCU_row;
    int (*coef_bits)[64];
    void * quant_tbl_ptrs[NUM_QUANT_TBLS];
    void * dc_huff_tbl_ptrs[NUM_HUFF_TBLS];
    void * ac_huff_tbl_ptrs[NUM_HUFF_TBLS];
    int data_precision;
    void * comp_info;
    unsigned char progressive_mode;
    unsigned char arith_code;
    unsigned char arith_dc_L[NUM_ARITH_TBLS];
    unsigned char arith_dc_U[NUM_ARITH_TBLS];
    unsigned char arith_ac_K[NUM_ARITH_TBLS];
    unsigned int restart_interval;
    unsigned char saw_JFIF_marker;
    unsigned char JFIF_major_version;
    unsigned char JFIF_minor_version;
    unsigned char density_unit;
    unsigned short X_density;
    unsigned short Y_density;
    unsigned char saw_Adobe_marker;
    unsigned char Adobe_transform;
    unsigned char CCIR601_sampling;
    void * marker_list;
    int max_h_samp_factor;
    int max_v_samp_factor;
    int min_DCT_h_scaled_size;
    int min_DCT_v_scaled_size;
    unsigned int total_iMCU_rows;
    unsigned char * sample_range_limit;
    int comps_in_scan;
    void * cur_comp_info[MAX_COMPS_IN_SCAN];
    unsigned int MCUs_per_row;
    unsigned int MCU_rows_in_scan;
    int blocks_in_MCU;
    int MCU_membership[10];
    int Ss;
    int Se;
    int Ah;
    int Al;
    int unread_marker;
    void * master;
    void * main;
    void * coef;
    void * post;
    void * inputctl;
    void * marker;
    void * entropy;
    void * idct;
    void * upsample;
    void * cconvert;
    void * cquantize;
};
#endif

class c_jpeg_decompression_source : public jpeg_source_mgr
{
public:
    static void initialize(jpeg_decompress_struct * decompress_info);
    static unsigned char fill(jpeg_decompress_struct * decompress_info);
    static void skip(jpeg_decompress_struct * decompress_info, long byte_count);
    static void shutdown(jpeg_decompress_struct * decompress_info);

    c_jpeg_decompression_source(unsigned char const * buffer, unsigned int buffer_size);

    bool read(void);
    bool skip(unsigned int byte_count);

protected:
    unsigned char const * get_buffer_begin(void) const
    {
        return next_input_byte;
    }

    unsigned char const * get_buffer_end(void) const
    {
        return next_input_byte + bytes_in_buffer;
    }

    unsigned int get_buffer_size(void) const
    {
        return bytes_in_buffer;
    }

    void set_buffer(unsigned char const * buffer_begin, unsigned char const * buffer_end)
    {
        assert_decomp(
            buffer_end >= buffer_begin,
            "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\interface\\jpeg\\jpeg_decompression_source.h",
            57);
        next_input_byte = buffer_begin;
        bytes_in_buffer = buffer_end - buffer_begin;
    }

private:
    virtual bool do_read(void) = 0;
    virtual bool do_skip(unsigned int byte_count);
};

class c_jpeg_buffer_decompression_source : public c_jpeg_decompression_source
{
public:
    c_jpeg_buffer_decompression_source(unsigned char const * buffer, unsigned int buffer_size);

private:
    virtual bool do_read(void);
};

class c_jpeg_file_reference_decompression_source : public c_jpeg_decompression_source
{
public:
    c_jpeg_file_reference_decompression_source(s_file_reference * file_reference);

private:
    virtual bool do_read(void);

    enum
    {
        k_buffer_size = 4096,
    };

    s_file_reference * m_file_reference;
    unsigned char m_buffer[k_buffer_size];
};

/* ---------- prototypes */

extern unsigned long int_min(int a, unsigned long b);

/* ---------- globals */

/* ---------- public code */

inline c_jpeg_buffer_decompression_source::c_jpeg_buffer_decompression_source(
    unsigned char const * buffer,
    unsigned int buffer_size) :
    c_jpeg_decompression_source(buffer, buffer_size)
{
}

#endif // __JPEG_DECOMPRESSION_SOURCE_H__
