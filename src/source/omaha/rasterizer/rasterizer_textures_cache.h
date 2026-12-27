#pragma once
#ifndef __RASTERIZER_TEXTURES_CACHE_H__
#define __RASTERIZER_TEXTURES_CACHE_H__

/* ---------- definitions */

struct bitmap_data;
class c_rasterizer_texture_ref;
class c_font_cache_base;

/* ---------- prototypes */

extern bitmap_data * rasterizer_text_cache_get_bitmap(void);
extern c_rasterizer_texture_ref rasterizer_text_cache_get_hardware_format(void);
extern void rasterizer_text_cache_flush(void);
extern void rasterizer_text_flush_hardware_character(c_font_cache_base * font_cache, long hardware_block_index);

#endif // __RASTERIZER_TEXTURES_CACHE_H__
