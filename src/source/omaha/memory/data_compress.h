#ifndef __DATA_COMPRESS_H__
#define __DATA_COMPRESS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_zlib_compression_level
{
    _zlib_compression_level_default = -1,
    _zlib_compression_level_fast = 1,
    _zlib_compression_level_good = 3,
    _zlib_compression_level_best = 9,
};

enum
{
    k_data_compression_scratch_size = 307200,
    k_data_decompression_scratch_size = 65536,
};

/* ---------- definitions */

struct s_file_reference;
struct s_blam_zlib_memory;
struct z_stream_s;

struct s_compressed_header
{
    unsigned long size;
};

/* ---------- prototypes */

extern bool data_compress(
    void const * input_buffer,
    unsigned long input_size_bytes,
    void * output_buffer,
    unsigned long * output_size_bytes,
    unsigned long output_buffer_size_bytes);

extern bool data_decompress(
    void const * input_buffer,
    unsigned long input_size_bytes,
    void * output_buffer,
    unsigned long * output_size_bytes,
    unsigned long output_buffer_size_bytes);

extern unsigned long data_decompressed_size(
    void const * compressed_buffer,
    unsigned long compressed_size);

extern bool runtime_data_compress(
    void const * input_buffer,
    unsigned long input_size_bytes,
    void * output_buffer,
    unsigned long * output_size_bytes,
    unsigned long output_buffer_size_bytes,
    e_zlib_compression_level compression_level,
    unsigned long scratch_size_bytes,
    void * scratch_buffer);

extern bool runtime_data_decompress(
    void const * input_buffer,
    unsigned long input_size_bytes,
    void * output_buffer,
    unsigned long * output_size_bytes,
    unsigned long output_buffer_size_bytes,
    unsigned long scratch_size_bytes,
    void * scratch_buffer);

extern bool runtime_data_compress_file_to_file(
    s_file_reference * source_file,
    s_file_reference * destination_file,
    e_zlib_compression_level compression_level);

extern bool runtime_data_compress_stream_start(
    s_blam_zlib_memory * zlib_memory_pool_storage,
    char * scratch_buffer,
    long scratch_size,
    z_stream_s * stream,
    e_zlib_compression_level compression_level);

extern bool runtime_data_compress_stream_write(
    s_blam_zlib_memory * zlib_memory_pool_storage,
    z_stream_s * stream,
    char * input_buffer,
    long input_buffer_size,
    long * input_bytes_read,
    char * output_buffer,
    long output_buffer_size,
    long * output_bytes_written,
    bool end_of_input,
    bool * completed);

extern void runtime_data_compress_stream_end(
    z_stream_s * stream,
    s_blam_zlib_memory * zlib_memory_pool_storage);

extern bool runtime_data_decompress_stream_start(
    s_blam_zlib_memory * zlib_memory_pool_storage,
    char * scratch_buffer,
    long scratch_size,
    z_stream_s * stream);

extern bool runtime_data_decompress_stream_write(
    s_blam_zlib_memory * zlib_memory_pool_storage,
    z_stream_s * stream,
    char * input_buffer,
    long input_buffer_size,
    long * input_bytes_read,
    char * output_buffer,
    long output_buffer_size,
    long * output_bytes_written,
    bool end_of_input,
    bool * completed);

extern void runtime_data_decompress_stream_end(
    z_stream_s * stream,
    s_blam_zlib_memory * zlib_memory_pool_storage);

#endif // __DATA_COMPRESS_H__
