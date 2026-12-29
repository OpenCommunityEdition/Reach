#pragma once
#ifndef __RASTERIZER_OCCLUSION_QUERIES_H__
#define __RASTERIZER_OCCLUSION_QUERIES_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_hash_table_data.h"
#include "omaha\main\main_render.h"

#include <xtl.h>
#include <d3d9.h>

/* ---------- constants */

enum e_occlusion_query_types;

enum
{
    k_occlusion_query_cache_size = 256,
    k_occlusion_query_tile_count = 6,
    k_occlusion_conditional_survey_max = 33,
    k_occlusion_query_expire_frames = 3,
};

/* ---------- definitions */

struct s_occlusion_query
{
    bool issued;
    bool result_valid;
    long pixels_visible;
    long issue_frame_index;
    long conditional_survey_index;
    D3DQuery * d3d_query;
};

struct s_occlusion_profile
{
    long misc_total_queries;
    long misc_cache_lookups;
    long misc_entry_created;
    long misc_entry_failed;
    long instance_collisions;
    long instance_optimizations;
    long misc_total_tests;
    long misc_no_cache_entry;
    long misc_complete;
    long misc_visible;
    long misc_occluded;
    long misc_not_complete;
    long misc_entries_retired;
    long instance_total_queries;
    long instance_cache_lookups;
    long instance_entry_created;
    long instance_entry_failed;
    long instance_queries_rendered;
    long instance_total_tests;
    long instance_no_cache_entry;
    long instance_complete;
    long instance_visible;
    long instance_occluded;
    long instance_not_complete;
    long instance_entries_retired;
    long instance_too_close;
    long instance_total_culled;
    long instance_skip_counters_found;
    long instance_skip_remaining_frames;
    long instance_skip_new_frames;
    long instance_skip_expired;
    void display(char * buffer, long buffer_size);
    void clear(void);
};

typedef c_simple_hash_table<s_occlusion_query, k_occlusion_query_cache_size, 3307, 3, 337> t_occlusion_query_hash_table;

struct s_occlusion_query_globals
{
    t_occlusion_query_hash_table query_cache[MAXIMUM_PLAYER_WINDOWS];
    signed char next_survey_index;
    s_occlusion_profile profile;
};

/* ---------- prototypes */

extern s_occlusion_profile * occlusion_profile_get(void);
extern long rasterizer_occlusions_retrieve(long player_window_index, unsigned long type_mask, bool expire_old_entries);
extern void rasterizer_occlusion_initialize(void);
extern void rasterizer_occlusion_dispose(void);
extern void rasterizer_occlusion_window_reset(void);
extern long rasterizer_occlusion_submit(e_occlusion_query_types query_type, long flags, long key_a, long key_b, long player_window_index, void (* callback)(long));
extern bool rasterizer_occlusion_begin(e_occlusion_query_types query_type, long flags, long key_a, long key_b, long player_window_index, long * out_cache_index);
extern long rasterizer_occlusion_find_or_create_cache_entry(long player_window_index, long query_type, long key_a, long key_b);
extern void rasterizer_occlusion_end(long flags, long player_window_index, long cache_index);
extern bool rasterizer_occlusions_get_result(e_occlusion_query_types query_type, long key_a, long key_b, long player_window_index, long * out_pixels, long * out_survey_index);
extern bool rasterizer_occlusion_try_and_delete_entry(e_occlusion_query_types query_type, long key_a, long key_b, long player_window_index);

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_OCCLUSION_QUERIES_H__

