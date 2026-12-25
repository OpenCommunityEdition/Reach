#ifndef __RASTERIZER_OCCLUSION_QUERIES_H__
#define __RASTERIZER_OCCLUSION_QUERIES_H__
#pragma once

/* ---------- headers */

#include <xtl.h>
#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\static_hash_table.h"

/* ---------- constants */

enum
{
    MAXIMUM_PLAYER_WINDOWS = 4,
    k_maximum_occlusion_queries_per_window = 256,
    k_occlusion_query_timeout_frames = 3,
    k_starting_conditional_survey_index = 0,
    k_ending_conditional_survey_index = 33,
};

enum e_occlusion_query_types
{
    _occlusion_query_type_none = 0,
};

enum e_occlusion_query_flags
{
    _occlusion_query_rendering_type_occlusion_bit = 0,
    _occlusion_query_rendering_type_conditional_bit = 1,
    _occlusion_query_dont_cull_geometry_bit = 2,
};

/* ---------- definitions */

struct s_occlusion_query
{
    bool occlusion_submitted_not_returned;
    bool valid_result;
    long pixels_visible;
    long frame_last_submitted;
    long conditional_rendering_index;
    D3DQuery * d3d_occlusion_query;
};

struct s_occlusion_profile
{
    long queries_total;
    long cache_lookups;
    long entry_created;
    long entry_failed;
    long collisions;
    long optimizations;
    long results_total_tests;
    long results_no_cache_entry;
    long results_complete;
    long results_visible;
    long results_occluded;
    long results_not_complete;
    long entries_retired;
    long instance_queries_total;
    long instance_cache_lookups;
    long instance_entry_created;
    long instance_entry_failed;
    long instance_queries_rendered;
    long instance_results_total_tests;
    long instance_results_no_cache_entry;
    long instance_results_complete;
    long instance_results_visible;
    long instance_results_occluded;
    long instance_results_not_complete;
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

struct s_occlusion_query_globals
{
    c_simple_hash_table<s_occlusion_query, 256, 3307, 3, 337> occlusion_queries[MAXIMUM_PLAYER_WINDOWS];
    char conditional_rendering_count;
    s_occlusion_profile profile;
};

/* ---------- prototypes */

void rasterizer_occlusion_initialize(void);
void rasterizer_occlusion_dispose(void);
void rasterizer_occlusion_window_reset(void);
long rasterizer_occlusion_submit(e_occlusion_query_types type, long flags, long user_index, long key_b, long player_window_index, void (*render_callback)(long));
bool rasterizer_occlusion_begin(e_occlusion_query_types type, long flags, long user_index, long key_b, long player_window_index, long * occlusion_query_index);
long rasterizer_occlusion_find_or_create_cache_entry(long player_window_index, long type, long user_index, long key_b);
void rasterizer_occlusion_end(long flags, long player_window_index, long occlusion_query_index);
long rasterizer_occlusions_retrieve(long player_window_index, unsigned long type_mask, bool expire_old_entries);
bool rasterizer_occlusions_get_result(e_occlusion_query_types type, long user_index, long key_b, long player_window_index, long * pixels_visible, long * conditional_rendering_index);
bool rasterizer_occlusion_try_and_delete_entry(e_occlusion_query_types type, long user_index, long key_b, long player_window_index);
s_occlusion_profile * occlusion_profile_get(void);

/* ---------- globals */

extern s_occlusion_query_globals g_occlusion_query_globals;

/* ---------- public code */

#endif // __RASTERIZER_OCCLUSION_QUERIES_H__
