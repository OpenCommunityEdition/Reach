#pragma once
#ifndef __BLAM_ZLIB_MEMORY_H__
#define __BLAM_ZLIB_MEMORY_H__

/* ---------- headers */

/* ---------- definitions */

struct z_stream_s;
struct s_memory_pool;

struct s_blam_zlib_memory
{
    s_memory_pool * heap;
};

/* ---------- prototypes */

extern void blam_zlib_initialize(s_memory_pool * heap, s_blam_zlib_memory * out_zlib_memory_tracker);
extern void blam_zlib_dispose(s_blam_zlib_memory * zlib_memory_tracker);
extern bool blam_zlib_stream_setup(z_stream_s * out_zlib_stream, s_blam_zlib_memory * zlib_memory_tracker);
extern void * blam_zlib_malloc(void * context, unsigned int count, unsigned int size);
extern void blam_zlib_free(void * context, void * pointer);

#endif // __BLAM_ZLIB_MEMORY_H__
