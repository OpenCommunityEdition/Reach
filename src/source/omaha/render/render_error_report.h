#pragma once
#ifndef __RENDER_ERROR_REPORT_H__
#define __RENDER_ERROR_REPORT_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_geometry_detail_level_count = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void render_debug_colorbars(long arg);
extern void render_report_render_debug(e_output_user_index user_index, bool draw_environment);
extern bool render_report_needs_model_debug(void);
extern void render_report_error_report_model_end(long object_index, long collision_model_index, long render_model_index, long level_of_detail, long current_vertices, long hidden_vertices, long current_bitmap_k, long hidden_bitmap_k, real_matrix4x3 const * node_matrix);
extern void render_report_draw_environment_error_report(void);
extern void render_model_marker_name_filter(char const * filter);

/* ---------- globals */

extern bool render_debug_safe_frame_bounds;
extern char render_debug_marker_name_filter[32];

/* ---------- public code */

#endif // __RENDER_ERROR_REPORT_H__

