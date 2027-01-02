/* jpegint.h - IJG libjpeg 7.0 internal declarations */
#ifndef JPEGINT_H
#define JPEGINT_H

#ifndef C_ARITH_CODING_SUPPORTED
#define C_ARITH_CODING_SUPPORTED 1
#endif
#ifndef D_ARITH_CODING_SUPPORTED
#define D_ARITH_CODING_SUPPORTED 1
#endif
#ifndef C_PROGRESSIVE_SUPPORTED
#define C_PROGRESSIVE_SUPPORTED 1
#endif
#ifndef C_MULTISCAN_FILES_SUPPORTED
#define C_MULTISCAN_FILES_SUPPORTED 1
#endif
#ifndef D_MULTISCAN_FILES_SUPPORTED
#define D_MULTISCAN_FILES_SUPPORTED 1
#endif
#ifndef ENTROPY_OPT_SUPPORTED
#define ENTROPY_OPT_SUPPORTED 1
#endif
#ifndef DCT_SCALING_SUPPORTED
#define DCT_SCALING_SUPPORTED 1
#endif
#ifndef IDCT_SCALING_SUPPORTED
#define IDCT_SCALING_SUPPORTED 1
#endif
#ifndef BLOCK_SMOOTHING_SUPPORTED
#define BLOCK_SMOOTHING_SUPPORTED 1
#endif
#ifndef QUANT_1PASS_SUPPORTED
#define QUANT_1PASS_SUPPORTED 1
#endif
#ifndef QUANT_2PASS_SUPPORTED
#define QUANT_2PASS_SUPPORTED 1
#endif
#ifndef DCT_ISLOW_SUPPORTED
#define DCT_ISLOW_SUPPORTED 1
#endif
#ifndef DCT_IFAST_SUPPORTED
#define DCT_IFAST_SUPPORTED 1
#endif
#ifndef DCT_FLOAT_SUPPORTED
#define DCT_FLOAT_SUPPORTED 1
#endif
#ifndef UPSAMPLE_MERGING_SUPPORTED
#define UPSAMPLE_MERGING_SUPPORTED 1
#endif
#ifndef UPSAMPLE_SCALING_SUPPORTED
#define UPSAMPLE_SCALING_SUPPORTED 1
#endif
#ifndef RGB_RED
#define RGB_RED 0
#define RGB_GREEN 1
#define RGB_BLUE 2
#define RGB_PIXELSIZE 3
#endif
#ifndef DCTSIZE
#define DCTSIZE 8
#define DCTSIZE2 64
#endif

typedef enum {
    JBUF_PASS_THRU,
    JBUF_SAVE_SOURCE,
    JBUF_CRANK_DEST,
    JBUF_SAVE_AND_PASS
} J_BUF_MODE;

#define CSTATE_START    100
#define CSTATE_SCANNING 101
#define CSTATE_RAW_OK   102
#define CSTATE_WRCOEFS  103

#define DSTATE_START    200
#define DSTATE_INHEADER 201
#define DSTATE_READY    202
#define DSTATE_PRELOAD  203
#define DSTATE_PRESCAN  204
#define DSTATE_SCANNING 205
#define DSTATE_RAW_OK   206
#define DSTATE_BUFIMAGE 207
#define DSTATE_BUFPOST  208
#define DSTATE_RDCOEFS  209
#define DSTATE_STOPPING 210

#define JPEG_REACHED_SOS   1
#define JPEG_REACHED_EOI   2
#define JPEG_ROW_COMPLETED 3
#define JPEG_SCAN_COMPLETED 4

#define JPEG_RST0 0xD0
#define JPEG_EOI  0xD9
#define JPEG_APP0 0xE0
#define JPEG_COM  0xFE

typedef long INT32;
typedef unsigned char JOCTET;
#ifndef DCTELEM
typedef int DCTELEM;
#endif
#ifndef FAST_FLOAT
typedef float FAST_FLOAT;
#endif
#ifndef GLOBAL
#define GLOBAL(type) type
#endif
#ifndef LOCAL
#define LOCAL(type) static type
#endif
#ifndef METHODDEF
#define METHODDEF(type) static type
#endif
#ifndef EXTERN
#define EXTERN(type) extern type
#endif
#ifndef FAR
#define FAR
#endif
#ifndef SIZEOF
#define SIZEOF(object) ((size_t)sizeof(object))
#endif
#ifndef SHIFT_TEMPS
#define SHIFT_TEMPS
#endif
#ifndef RIGHT_SHIFT
#define RIGHT_SHIFT(x, shft) ((x) >> (shft))
#endif
#ifndef DESCALE
#define DESCALE(x, n) RIGHT_SHIFT((x) + (1L << ((n) - 1)), n)
#endif
#ifndef JMETHOD
#define JMETHOD(type, methodname, arglist) type (*methodname) arglist
#endif

typedef JMETHOD(boolean, jpeg_marker_parser_method, (j_decompress_ptr cinfo));
typedef JMETHOD(void, forward_DCT_method_ptr, (DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col));
typedef JMETHOD(void, float_DCT_method_ptr, (FAST_FLOAT *data, JSAMPARRAY sample_data, JDIMENSION start_col));

struct jpeg_progress_mgr {
    JMETHOD(void, progress_monitor, (j_common_ptr cinfo));
    long pass_counter;
    long pass_limit;
    int completed_passes;
    int total_passes;
};

struct jpeg_destination_mgr {
    JOCTET * next_output_byte;
    size_t free_in_buffer;
    JMETHOD(void, init_destination, (j_compress_ptr cinfo));
    JMETHOD(boolean, empty_output_buffer, (j_compress_ptr cinfo));
    JMETHOD(void, term_destination, (j_compress_ptr cinfo));
};

struct jpeg_source_mgr {
    const JOCTET * next_input_byte;
    size_t bytes_in_buffer;
    JMETHOD(void, init_source, (j_decompress_ptr cinfo));
    JMETHOD(boolean, fill_input_buffer, (j_decompress_ptr cinfo));
    JMETHOD(void, skip_input_data, (j_decompress_ptr cinfo, long num_bytes));
    JMETHOD(boolean, resync_to_restart, (j_decompress_ptr cinfo, int desired));
    JMETHOD(void, term_source, (j_decompress_ptr cinfo));
};

struct jpeg_comp_master {
    JMETHOD(void, prepare_for_pass, (j_compress_ptr cinfo));
    JMETHOD(void, pass_startup, (j_compress_ptr cinfo));
    JMETHOD(void, finish_pass, (j_compress_ptr cinfo));
    boolean call_pass_startup;
    boolean is_last_pass;
};

struct jpeg_c_main_controller {
    JMETHOD(void, start_pass, (j_compress_ptr cinfo, J_BUF_MODE pass_mode));
    JMETHOD(void, process_data, (j_compress_ptr cinfo, JSAMPARRAY input_buf,
                                 JDIMENSION *in_row_ctr, JDIMENSION in_rows_avail));
};

struct jpeg_c_prep_controller {
    JMETHOD(void, start_pass, (j_compress_ptr cinfo, J_BUF_MODE pass_mode));
    JMETHOD(void, pre_process_data, (j_compress_ptr cinfo, JSAMPARRAY input_buf,
                                     JDIMENSION *in_row_ctr, JDIMENSION in_rows_avail,
                                     JSAMPIMAGE output_buf, JDIMENSION *out_row_group_ctr,
                                     JDIMENSION out_row_groups_avail));
};

struct jpeg_c_coef_controller {
    JMETHOD(void, start_pass, (j_compress_ptr cinfo, J_BUF_MODE pass_mode));
    JMETHOD(boolean, compress_data, (j_compress_ptr cinfo, JSAMPIMAGE input_buf));
};

struct jpeg_color_converter {
    JMETHOD(void, start_pass, (j_compress_ptr cinfo));
    JMETHOD(void, color_convert, (j_compress_ptr cinfo, JSAMPARRAY input_buf,
                                  JSAMPIMAGE output_buf, JDIMENSION output_row, int num_rows));
};

struct jpeg_downsampler {
    JMETHOD(void, start_pass, (j_compress_ptr cinfo));
    JMETHOD(void, downsample, (j_compress_ptr cinfo, JSAMPIMAGE input_buf,
                               JDIMENSION in_row_index, JSAMPIMAGE output_buf,
                               JDIMENSION out_row_group_index));
    boolean need_context_rows;
};

typedef JMETHOD(void, forward_DCT_ptr, (j_compress_ptr cinfo,
                                        jpeg_component_info *compptr,
                                        JSAMPARRAY sample_data, JBLOCKROW coef_blocks,
                                        JDIMENSION start_row, JDIMENSION start_col,
                                        JDIMENSION num_blocks));

struct jpeg_forward_dct {
    JMETHOD(void, start_pass, (j_compress_ptr cinfo));
    forward_DCT_ptr forward_DCT[MAX_COMPONENTS];
};

struct jpeg_entropy_encoder {
    JMETHOD(void, start_pass, (j_compress_ptr cinfo, boolean gather_statistics));
    JMETHOD(boolean, encode_mcu, (j_compress_ptr cinfo, JBLOCKROW *MCU_data));
    JMETHOD(void, finish_pass, (j_compress_ptr cinfo));
};

struct jpeg_marker_writer {
    JMETHOD(void, write_file_header, (j_compress_ptr cinfo));
    JMETHOD(void, write_frame_header, (j_compress_ptr cinfo));
    JMETHOD(void, write_scan_header, (j_compress_ptr cinfo));
    JMETHOD(void, write_file_trailer, (j_compress_ptr cinfo));
    JMETHOD(void, write_tables_only, (j_compress_ptr cinfo));
    JMETHOD(void, write_marker_header, (j_compress_ptr cinfo, int marker, unsigned int datalen));
    JMETHOD(void, write_marker_byte, (j_compress_ptr cinfo, int val));
};

struct jpeg_decomp_master {
    JMETHOD(void, prepare_for_output_pass, (j_decompress_ptr cinfo));
    JMETHOD(void, finish_output_pass, (j_decompress_ptr cinfo));
    boolean is_dummy_pass;
};

struct jpeg_input_controller {
    JMETHOD(int, consume_input, (j_decompress_ptr cinfo));
    JMETHOD(void, reset_input_controller, (j_decompress_ptr cinfo));
    JMETHOD(void, start_input_pass, (j_decompress_ptr cinfo));
    JMETHOD(void, finish_input_pass, (j_decompress_ptr cinfo));
    boolean has_multiple_scans;
    boolean eoi_reached;
};

struct jpeg_d_main_controller {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo, J_BUF_MODE pass_mode));
    JMETHOD(void, process_data, (j_decompress_ptr cinfo, JSAMPARRAY output_buf,
                                 JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail));
};

struct jpeg_d_coef_controller {
    JMETHOD(void, start_input_pass, (j_decompress_ptr cinfo));
    JMETHOD(int, consume_data, (j_decompress_ptr cinfo));
    JMETHOD(void, start_output_pass, (j_decompress_ptr cinfo));
    JMETHOD(int, decompress_data, (j_decompress_ptr cinfo, JSAMPIMAGE output_buf));
    jvirt_barray_ptr *coef_arrays;
};

struct jpeg_d_post_controller {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo, J_BUF_MODE pass_mode));
    JMETHOD(void, post_process_data, (j_decompress_ptr cinfo, JSAMPIMAGE input_buf,
                                      JDIMENSION *in_row_group_ctr, JDIMENSION in_row_groups_avail,
                                      JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
                                      JDIMENSION out_rows_avail));
};

struct jpeg_marker_reader {
    JMETHOD(void, reset_marker_reader, (j_decompress_ptr cinfo));
    JMETHOD(int, read_markers, (j_decompress_ptr cinfo));
    jpeg_marker_parser_method read_restart_marker;
    boolean saw_SOI;
    boolean saw_SOF;
    int next_restart_num;
    unsigned int discarded_bytes;
};

struct jpeg_entropy_decoder {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo));
    JMETHOD(boolean, decode_mcu, (j_decompress_ptr cinfo, JBLOCKROW *MCU_data));
    boolean insufficient_data;
};

typedef JMETHOD(void, inverse_DCT_method_ptr, (j_decompress_ptr cinfo,
                                               jpeg_component_info *compptr,
                                               JCOEFPTR coef_block,
                                               JSAMPARRAY output_buf,
                                               JDIMENSION output_col));

struct jpeg_inverse_dct {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo));
    inverse_DCT_method_ptr inverse_DCT[MAX_COMPONENTS];
};

struct jpeg_upsampler {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo));
    JMETHOD(void, upsample, (j_decompress_ptr cinfo, JSAMPIMAGE input_buf,
                             JDIMENSION *in_row_group_ctr, JDIMENSION in_row_groups_avail,
                             JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
                             JDIMENSION out_rows_avail));
    boolean need_context_rows;
};

struct jpeg_color_deconverter {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo));
    JMETHOD(void, color_convert, (j_decompress_ptr cinfo, JSAMPIMAGE input_buf,
                                  JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows));
};

struct jpeg_color_quantizer {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo, boolean is_pre_scan));
    JMETHOD(void, color_quantize, (j_decompress_ptr cinfo, JSAMPARRAY input_buf,
                                   JSAMPARRAY output_buf, int num_rows));
    JMETHOD(void, finish_pass, (j_decompress_ptr cinfo));
    JMETHOD(void, new_color_map, (j_decompress_ptr cinfo));
};

extern const int jpeg_natural_order[DCTSIZE2 + 16];
extern void jpeg_fdct_islow(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_ifast(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_float(FAST_FLOAT *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_1x1(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_2x2(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_3x3(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_4x4(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_5x5(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_6x6(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_7x7(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_9x9(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_10x10(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_11x11(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_12x12(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_13x13(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_14x14(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_15x15(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_16x16(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_16x8(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_14x7(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_12x6(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_10x5(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_8x4(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_6x3(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_4x2(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_2x1(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_8x16(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_7x14(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_6x12(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_5x10(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_4x8(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_3x6(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_2x4(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);
extern void jpeg_fdct_1x2(DCTELEM *data, JSAMPARRAY sample_data, JDIMENSION start_col);

extern void jinit_compress_master(j_compress_ptr cinfo);
extern void jinit_c_master_control(j_compress_ptr cinfo, boolean transcode_only);
extern void jinit_c_main_controller(j_compress_ptr cinfo, boolean need_full_buffer);
extern void jinit_c_prep_controller(j_compress_ptr cinfo, boolean need_full_buffer);
extern void jinit_c_coef_controller(j_compress_ptr cinfo, boolean need_full_buffer);
extern void jinit_color_converter(j_compress_ptr cinfo);
extern void jinit_downsampler(j_compress_ptr cinfo);
extern void jinit_forward_dct(j_compress_ptr cinfo);
extern void jinit_huff_encoder(j_compress_ptr cinfo);
extern void jinit_arith_encoder(j_compress_ptr cinfo);
extern void jinit_marker_writer(j_compress_ptr cinfo);

extern void jinit_master_decompress(j_decompress_ptr cinfo);
extern void jinit_d_main_controller(j_decompress_ptr cinfo, boolean need_full_buffer);
extern void jinit_d_coef_controller(j_decompress_ptr cinfo, boolean need_full_buffer);
extern void jinit_d_post_controller(j_decompress_ptr cinfo, boolean need_full_buffer);
extern void jinit_input_controller(j_decompress_ptr cinfo);
extern void jinit_marker_reader(j_decompress_ptr cinfo);
extern void jinit_huff_decoder(j_decompress_ptr cinfo);
extern void jinit_arith_decoder(j_decompress_ptr cinfo);
extern void jinit_inverse_dct(j_decompress_ptr cinfo);
extern void jinit_upsampler(j_decompress_ptr cinfo);
extern void jinit_color_deconverter(j_decompress_ptr cinfo);
extern void jinit_1pass_quantizer(j_decompress_ptr cinfo);
extern void jinit_2pass_quantizer(j_decompress_ptr cinfo);
extern void jinit_merged_upsampler(j_decompress_ptr cinfo);
extern void jinit_memory_mgr(j_common_ptr cinfo);

extern long jdiv_round_up(long a, long b);
extern long jround_up(long a, long b);
extern void jcopy_sample_rows(JSAMPARRAY input_array, int source_row,
                              JSAMPARRAY output_array, int dest_row,
                              int num_rows, JDIMENSION num_cols);
extern void jcopy_block_row(JBLOCKROW input_row, JBLOCKROW output_row, JDIMENSION num_blocks);
extern void jzero_far(void *target, size_t bytestozero);

extern boolean jpeg_start_compress(j_compress_ptr cinfo, boolean write_all_tables);
extern void jpeg_suppress_tables(j_compress_ptr cinfo, boolean suppress);

#endif /* JPEGINT_H */
