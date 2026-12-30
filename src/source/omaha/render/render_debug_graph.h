#pragma once
#ifndef __RENDER_DEBUG_GRAPH_H__
#define __RENDER_DEBUG_GRAPH_H__

/* ---------- headers */

#include "omaha\cseries\cseries_strings.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_graph_column
{
    k_graph_column_count = 4
};

/* ---------- definitions */

class c_render_debug_graph_iterator
{
public:
    c_render_debug_graph_iterator(void);
    virtual void begin_all_series(void) = 0;
    virtual bool next_series(c_static_string<256> * out_name) = 0;
    virtual bool next_data_point_in_series(real_point2d * out_point) = 0;
    virtual void begin_events(void);
    virtual bool next_event(float * out_x, c_static_string<256> * out_name);
};

struct s_render_debug_graph_config
{
    s_render_debug_graph_config(void);
    void initialize_to_defaults(void);

    c_static_string<64> m_title;
    c_static_string<64> m_y_axis_label;
    c_static_string<64> m_x_axis_label;
    short_rectangle2d m_bounds;
    float m_x_axis_minimum;
    float m_x_axis_maximum;
    float m_y_axis_minimum;
    float m_y_axis_maximum;
    float m_x_axis_grid_spacing;
    float m_y_axis_grid_spacing;
    c_flags<e_graph_column, unsigned short, k_graph_column_count> m_columns;
    long m_legend_position;
    long m_legend_column_count;
    float m_line_thickness;
    c_render_debug_graph_iterator * m_iterator;
};

#include "foundation\baselib\datatypes\static_array.h"

struct s_graph_series_legend
{
    c_static_string<256> name;
    float sum;
    long count;
    float values[k_graph_column_count];
};

struct s_graph_series_legend_set
{
    s_static_array<s_graph_series_legend, 16> series;
};

/* ---------- prototypes */

extern void render_debug_graph(s_render_debug_graph_config const * config);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_DEBUG_GRAPH_H__

