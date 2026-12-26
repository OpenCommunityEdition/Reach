#pragma once
#ifndef __CACHE_FILE_BUILDER_REPORTS_H__
#define __CACHE_FILE_BUILDER_REPORTS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

/* ---------- definitions */

struct s_structure_geometry_resources
{
    long vert_count;
    long index_count;
    long geometry_k;
    long bitmap_k;
    long unknown_10;
    long collision_size_k;
    long collision_surface_count;
    long instanced_collision_size_k;
    long instanced_collision_surface_count;
    long mopp_size_k;
};

/* ---------- prototypes */

extern void clear_substring(char const * substring, char * string);
extern void print_bitmap_usage_information(long bitmap_count, s_static_array<long, 2048> * bitmap_group_indices, s_static_array<long, 2048> * bitmap_indices, bool to_event);
extern void calculate_model_resource_usage(long object_index, long model_index, long render_model_index, long * bitmap_count, s_static_array<long, 2048> * bitmap_group_indices, s_static_array<long, 2048> * bitmap_indices, long * rendered_vertices, long * total_vertices, long * rendered_bitmap_k, long * total_bitmap_k);
extern void output_model_report(long model_index, long render_model_index);
extern void render_debug_query_object_bitmap_usage(char const * string_subsection);
extern void render_debug_query_bsp_resource_usage(long bsp_index, bool print_bitmap_usage);
extern void calculate_loaded_object_resource_usage(long * texture_k, long * geometry_k);
extern void render_debug_calculate_object_resource_usage(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_BUILDER_REPORTS_H__

