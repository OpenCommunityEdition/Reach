#pragma once
#ifndef __RASTERIZER_CACHE_FILE_GLOBALS_H__
#define __RASTERIZER_CACHE_FILE_GLOBALS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cache_file_global_tag_registry;
class c_rasterizer_texture_ref;

struct s_rasterizer_cache_file_globals
{
    long texture_header_count;
    long maximum_vertex_shader_gprs;
    long maximum_pixel_shader_gprs;
};

/* ---------- prototypes */

extern c_rasterizer_texture_ref rasterizer_cache_file_globals_allocate_texture_header(c_cache_file_global_tag_registry * global_tag_registry);

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_CACHE_FILE_GLOBALS_H__

