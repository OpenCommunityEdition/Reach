#pragma once
#ifndef __ERROR_REPORT_RENDER_H__
#define __ERROR_REPORT_RENDER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\errors\error_report_definitions.h"
#include "omaha\math\color_math.h"
#include "omaha\models\model_skinning.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_error_report_source
{
    _error_report_source_default = 0,
    _error_report_source_environment,
    _error_report_source_instance,
    _error_report_source_lightmap
};

/* ---------- definitions */

template<typename t_type, long k_element_count> class s_static_array;

enum
{
    k_error_substring_count = 32,
    k_error_category_count = 30,
    k_tag_long_string_length = 256
};

struct s_error_geometry_enabled_mapping
{
    char scenario_name[k_tag_long_string_length];
    s_static_array<bool, 16> enabled;
    s_static_array<s_static_array<char, k_tag_long_string_length>, 16> structure_names;
};

struct s_error_report_render_globals
{
    bool hide_all;
    bool show_all;
    char hidden[k_error_substring_count][k_tag_long_string_length];
    char shown[k_error_substring_count][k_tag_long_string_length];
    bool inside_frame;
    long unrenderable_count;
    long geometry_count;
    long tangent_space_count;
    long lightmap_light_count;
    bool too_many_categories;
    long category_count;
    char const * category_names[k_error_category_count];
    long unrenderable_counts[k_error_category_count];
    long geometry_counts[k_error_category_count];
    long tangent_space_counts[k_error_category_count];
    long lightmap_light_counts[k_error_category_count];
};

struct error_report_point
{
    real_point3d position;
    unsigned char node_indices[4];
    float node_weights[4];
};

struct error_report_line
{
    error_report_point points[2];
    argb_color color;
};

struct error_report_triangle
{
    error_report_point points[3];
    argb_color color;
};

struct error_report_comment
{
    s_tag_data text;
    error_report_point point;
    argb_color color;
};

struct error_report
{
    unsigned char type;
    unsigned char source;
    unsigned short flags;
    s_tag_data text;
    unsigned char report_metadata[0x40 - 0x18];
    s_tag_block vertices;
    s_tag_block vectors;
    s_tag_block lines;
    s_tag_block triangles;
    s_tag_block quads;
    s_tag_block comments;
    long report_key;
    long node_index;
    real_rectangle3d bounds;
    argb_color color;
};

/* ---------- prototypes */

extern s_static_array<bool, 16> & error_geometry_structure_enabled_get(void);
extern void error_report_render_mapping_get(s_error_geometry_enabled_mapping * mapping);
extern bool error_report_hidden(error_report_category const * report_category, error_report const * report);
extern bool error_report_shown(error_report_category const * report_category, error_report const * report);
extern bool error_report_visible(error_report_category const * report_category, error_report const * report);
extern void error_report_get_render_properties(error_report_category const *, error_report const *, s_model_skinning const *, long, bool *, bool *, bool *, real_point3d *, float *);
extern real_point3d error_report_skin_point(error_report_point const *, s_model_skinning const *, long, long, real_matrix4x3 *);
extern real_matrix4x3 * object_get_world_matrix(long, real_matrix4x3 *);
extern real_matrix4x3 const * object_get_node_matrix(long, short);
extern void render_debug_triangle(bool, real_point3d const *, real_point3d const *, real_point3d const *, argb_color const *);
extern void output_message(char const * format, ...);
extern void output_message_block_begin(void);
extern void output_message_block_end(void);
extern void error_report_begin_frame(void);
extern void error_report_end_frame(void);
extern bool error_report_active(void);
extern bool error_report_requires_skinning(s_tag_block const * error_block);
extern void error_report_render(s_tag_block const * error_block, s_model_skinning const * skinning, long object_index, e_error_report_source source);
extern void calculate_model_resource_usage(long object_index, long model_definition_index, long render_model_index, long * out_triangle_count, s_static_array<long, 2048> * out_a, s_static_array<long, 2048> * out_b, long * out_current_vertices, long * out_hidden_vertices, long * out_current_bitmap_k, long * out_hidden_bitmap_k);

/* ---------- globals */

extern bool error_geometry_lightmap_enabled;
extern bool error_geometry_object_enabled;
extern bool error_geometry_seam_enabled;

/* ---------- public code */

#endif // __ERROR_REPORT_RENDER_H__

