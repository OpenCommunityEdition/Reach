#pragma once
#ifndef __JPEG_INTERNAL_H__
#define __JPEG_INTERNAL_H__

/* ---------- headers */

#include <stdio.h>
#include "libjpeg\jpeglib.h"
#include "interfacelib\jpeg_error.h"
#include "omaha\interface\jpeg\jpeg_argb_image.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern "C" long jpeg_target_compressor_init(void * client_data, s_jpeg_error_manager * error_manager, j_compress_ptr cinfo, jpeg_destination_mgr * destination);
extern "C" long jpeg_file_compressor_init(void * client_data, s_jpeg_error_manager * error_manager, j_compress_ptr cinfo, FILE * file);
extern "C" long jpeg_compressor_compress_argb_as_rgb(j_compress_ptr cinfo, s_jpeg_const_argb_image const * image, char const * comment, unsigned int comment_length);
extern "C" void jpeg_compressor_set_rgb_parameters(j_compress_ptr cinfo, s_jpeg_const_argb_image const * image);
extern "C" long jpeg_source_decompressor_init(void * client_data, s_jpeg_error_manager * error_manager, j_decompress_ptr cinfo, jpeg_source_mgr * source);
extern "C" long jpeg_file_decompressor_init(void * client_data, s_jpeg_error_manager * error_manager, j_decompress_ptr cinfo, FILE * file);
extern "C" long jpeg_decompressor_read_header(j_decompress_ptr cinfo);
extern "C" long jpeg_decompressor_decompress_complete_as_argb(j_decompress_ptr cinfo, s_jpeg_argb_image * image);
extern "C" long jpeg_decompressor_start(j_decompress_ptr cinfo, JSAMPARRAY * buffer);
extern "C" long jpeg_decompressor_decompress_partial_as_argb(j_decompress_ptr cinfo, JSAMPARRAY buffer, s_jpeg_argb_image * image);
extern "C" long jpeg_decompressor_finish(j_decompress_ptr cinfo);

/* ---------- globals */

/* ---------- public code */

#endif // __JPEG_INTERNAL_H__

