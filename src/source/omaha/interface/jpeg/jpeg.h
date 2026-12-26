#pragma once
#ifndef __JPEG_H__
#define __JPEG_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_jpeg_allocator;
struct s_jpeg_const_argb_image;
struct s_jpeg_image_details;

/* ---------- prototypes */

bool jpeg_compress_to_file(
    c_jpeg_allocator * allocator,
    s_jpeg_const_argb_image const * argb_image,
    char const * comment,
    unsigned int comment_length,
    char const * filename);

bool jpeg_compress_to_buffer(
    c_jpeg_allocator * allocator,
    s_jpeg_const_argb_image const * argb_image,
    char const * comment,
    unsigned int comment_length,
    unsigned char * out_compressed_buffer,
    unsigned int * in_out_compressed_buffer_size);

bool jpeg_read_image_details_from_buffer(
    c_jpeg_allocator * allocator,
    unsigned char const * compressed_buffer,
    unsigned int compressed_buffer_size,
    s_jpeg_image_details * out_image_details);

/* ---------- globals */

/* ---------- public code */

#endif // __JPEG_H__

