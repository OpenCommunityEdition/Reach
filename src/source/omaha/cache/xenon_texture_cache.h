#pragma once
#ifndef __XENON_TEXTURE_CACHE_H__
#define __XENON_TEXTURE_CACHE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

struct bitmap_data;

extern void * _texture_cache_bitmap_get_hardware_format(bitmap_data const * bitmap, long mipmap_index, float lod);
extern void texture_cache_debug_render(void);
extern void texture_cache_open_pregame(void);
extern void texture_cache_close_pregame(void);
extern void texture_cache_open(void);
extern void texture_cache_close(void);
extern void texture_cache_block_for_one_frame(enum e_texture_cache_block_type block_type);
extern void texture_cache_update_for_render(void);
extern void texture_cache_idle(void);
extern void texture_cache_enable_game_texture(bool enable);
extern void texture_cache_flush(void);
extern bool texture_cache_is_open(void);
extern void texture_cache_test_malloc(void);
extern void * texture_cache_malloc(long size, enum e_texture_cache_allocation allocation, char const * file, long line,
    void * context, void (*lock)(void *, void *), void (*unlock)(void *, void *));
extern void texture_cache_free(void * address, char const * file, long line);
extern bool texture_cache_bitmap_new(long bitmap_index, bitmap_data * bitmap);
extern void texture_cache_bitmap_delete(bitmap_data * bitmap);
extern void texture_cache_bitmap_reset(long bitmap_index, bitmap_data * bitmap);
extern void texture_cache_bitmap_downsample(long bitmap_index, bitmap_data * bitmap);
extern bool texture_cache_bitmap_permanently_lock(bitmap_data * bitmap);
extern void texture_cache_report_to_file(void);
extern bool texture_cache_is_blocking(void);
extern bool texture_cache_predict(bitmap_data * bitmap);
extern long texture_cache_get_locked_size(void);

/* ---------- globals */

/* ---------- public code */

#endif // __XENON_TEXTURE_CACHE_H__

