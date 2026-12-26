#pragma once
#ifndef __XENON_GEOMETRY_CACHE_H__
#define __XENON_GEOMETRY_CACHE_H__

/* ---------- headers */

#include "omaha\cache\optional_cache_constants.h"

/* ---------- constants */

enum e_geometry_block_type;

/* ---------- definitions */

struct geometry_block_info;

struct geometry_cache_debug_options_definition
{
    bool display_cache_graph;
    bool display_cache_list;
    bool status;
    bool block_warning;
    bool never_block;
    bool debug_display;
};

/* ---------- prototypes */

extern void geometry_cache_new(void);
extern void geometry_cache_delete(void);
extern void geometry_cache_memory_initialize(e_map_memory_configuration configuration);
extern void geometry_cache_memory_dispose(void);
extern void geometry_cache_open(void);
extern void geometry_cache_close(void);
extern bool geometry_cache_in_use(void);
extern void geometry_cache_block_for_one_frame(e_geometry_block_type block_type);
extern void geometry_cache_update_for_render(void);
extern void geometry_cache_idle(void);
extern void geometry_cache_clear_structure_block_pending_count(void);
extern long geometry_cache_get_structure_block_pending_count(void);
extern bool _geometry_cache_block_query(geometry_block_info * block_info, long flags);
extern void geometry_cache_block_new(geometry_block_info * block_info);
extern void geometry_cache_block_delete(geometry_block_info * block_info);
extern void geometry_cache_set_blocking(bool blocking);
extern void geometry_cache_flush(void);
extern void geometry_cache_flush_tag(long owner_tag_index);
extern void geometry_cache_get_base_address_and_size(void ** base_address, long * size);
extern void geometry_cache_debug_render(void);
extern bool geometry_cache_predict(geometry_block_info * block_info);
extern bool geometry_cache_is_blocking(void);
extern long geometry_cache_get_locked_size(void);

/* ---------- globals */

extern geometry_cache_debug_options_definition geometry_cache_debug_options;
extern bool debug_geometry_cache;

/* ---------- public code */

#endif // __XENON_GEOMETRY_CACHE_H__

