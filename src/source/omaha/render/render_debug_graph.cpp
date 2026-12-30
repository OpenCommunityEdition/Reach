#include <math.h>
#include <stdlib.h>
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\render\render_debug_graph.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\simple_font.h"
#include "omaha\memory\crc.h"
#include "omaha\cseries\cseries.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_debug_graph.cpp"

static char const * g_column_names[k_graph_column_count] = { "Last Value", "Last Non-Zero", "Average", "Peak" };
static argb_color const k_series_colors[] =
{
    {1, 1, 0, 1}, {1, 0, 1, 1}, {1, 1, 0.5f, 0}, {1, 0, 1, 0.5f},
    {1, 0.5f, 0, 1}, {1, 1, 0, 0.5f}, {1, 0.5f, 1, 0}, {1, 0, 0.5f, 1},
    {1, 0.5f, 0, 0}, {1, 0, 0.5f, 0}, {1, 0, 0, 0.5f}, {1, 1, 1, 0.5f},
    {1, 1, 0.5f, 1}, {1, 0.5f, 1, 1}, {1, 0.5f, 0.5f, 0}, {1, 0, 0.5f, 0.5f},
    {1, 0.5f, 0, 0.5f}, {1, 1, 1, 1}
};
static long const k_series_color_count = sizeof(k_series_colors) / sizeof(k_series_colors[0]);
static unsigned long g_color_age[k_series_color_count];
static long g_color_checksum[k_series_color_count];
static bool g_color_cache_initialized;
static long g_sort_column;

char const * render_debug_graph_get_column_name(e_graph_column column)
{
    return g_column_names[column];
}

void render_debug_graph_draw_dashed_line(c_render_debug_line_drawer * drawer, real_point2d points[2], long dash_count)
{
    vector2d delta;
    real_point2d segment[2];
    vector_from_points2d(&points[0], &points[1], &delta);
    scale_vector2d(&delta, 1.0f / (dash_count * 2), &delta);
    segment[0] = points[0];
    segment[1] = points[0];
    point_from_line2d(&segment[1], &delta, 1.0f, &segment[1]);
    for (long i = 0; i < dash_count; ++i)
    {
        drawer->add_line_2d(&segment[0], &segment[1]);
        point_from_line2d(&segment[0], &delta, 2.0f, &segment[0]);
        point_from_line2d(&segment[1], &delta, 2.0f, &segment[1]);
    }
}

long render_debug_graph_process_legend(s_render_debug_graph_config const * config, s_graph_series_legend * legend, s_graph_series_legend_set * set, long count)
{
    if (legend->count > 0)
    {
        float duration = fabsf(config->m_x_axis_maximum - config->m_x_axis_minimum);
        if (fabs(duration - 0.0f) < 0.0001f)
            duration = 1.0f;
        legend->values[2] = legend->sum / duration;
    }
    else
        legend->values[2] = 0.0f;
    if (count < 16)
    {
        if (count >= 0)
            set->series[count] = *legend;
        ++count;
    }
    else
    {
        long lowest_current_tracked_series = NONE;
        for (long i = 0; i < count; ++i)
        {
            if (lowest_current_tracked_series == NONE ||
                set->series[i].values[config->m_legend_position] < set->series[lowest_current_tracked_series].values[config->m_legend_position])
                lowest_current_tracked_series = i;
        }
        assert_tag_debug_untracked_jul_11_2011(462, lowest_current_tracked_series>=0);
        if (set->series[lowest_current_tracked_series].values[config->m_legend_position] < legend->values[config->m_legend_position])
            set->series[lowest_current_tracked_series] = *legend;
    }
    return count;
}

bool render_debug_graph_is_legend_in_legend_set(s_graph_series_legend * legend, s_graph_series_legend_set * set, long count)
{
    bool found = false;
    for (long i = 0; i < count; ++i)
    {
        if (set->series[i].name.is_equal(legend->name.get_string()))
            found = true;
    }
    return found;
}

void render_debug_graph_clear_legend(s_render_debug_graph_config const * config, s_graph_series_legend * legend)
{
    memset(legend, 0, sizeof(*legend));
    legend->values[3] = config->m_y_axis_minimum;
}

void c_simple_font_screen_display::get_text_row_column_from_screen_pos(int16_point2d position, long * column, long * row) const
{
    *column = (position.x - m_base_x) / m_char_width;
    *row = (position.y - m_base_y) / m_char_height;
}

void c_simple_font_screen_display::get_text_row_column_from_screen_pos(real_point2d const * position, long * column, long * row) const
{
    int16_point2d data_point;
    data_point.x = (short)position->x;
    data_point.y = (short)position->y;
    get_text_row_column_from_screen_pos(data_point, column, row);
}

void c_simple_font_screen_display::get_screen_pos_from_text_column_row(long column, long row, int16_point2d * position) const
{
    position->x = (short)(m_base_x + column * m_char_width);
    position->y = (short)(m_base_y + row * m_char_height);
}

void render_debug_graph_clear_color_cache()
{
    for (long i = 0; i < k_series_color_count; ++i)
        g_color_checksum[i] = NONE;
}

void render_debug_graph_color_cache_update()
{
    for (long i = 0; i < k_series_color_count; ++i)
        if (g_color_checksum[i] != NONE)
            ++g_color_age[i];
}

unsigned long fast_checksum_new()
{
    return 0xFFFFFFFF;
}

long checksum_legend(s_graph_series_legend * legend)
{
    long checksum = fast_checksum_buffer(fast_checksum_new(), legend->name.get_string(), legend->name.length());
    if (checksum == NONE)
    {
        checksum = 0;
        generate_event(_event_warning, "checksum_legend() resulted in NONE.  daldridge wants to know wtf.");
    }
    return checksum;
}

long render_debug_graph_lookup_in_color_cache(s_graph_series_legend * legend)
{
    long checksum = checksum_legend(legend);
    long return_color_index = NONE;
    for (long i = 0; i < k_series_color_count; ++i)
    {
        if (g_color_checksum[i] == NONE && return_color_index == NONE)
            return_color_index = i;
        if (g_color_checksum[i] == checksum)
        {
            return_color_index = i;
            break;
        }
    }
    if (return_color_index == NONE)
    {
        unsigned long maximum_age = 0;
        long maximum_age_color_index = 0;
        for (long i = 0; i < k_series_color_count; ++i)
        {
            if (g_color_age[i] > maximum_age)
            {
                maximum_age = g_color_age[i];
                maximum_age_color_index = i;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(186, maximum_age_color_index!=NONE);
        return_color_index = maximum_age_color_index;
    }
    assert_tag_debug_untracked_jul_11_2011(191, return_color_index!=NONE);
    g_color_checksum[return_color_index] = checksum;
    g_color_age[return_color_index] = 0;
    return return_color_index;
}

int debug_graph_legend_qsort_proc(void const * left, void const * right)
{
    s_graph_series_legend const * left_legend = static_cast<s_graph_series_legend const *>(left);
    s_graph_series_legend const * right_legend = static_cast<s_graph_series_legend const *>(right);
    int result = 0;
    if (left_legend->values[g_sort_column] > right_legend->values[g_sort_column])
        result = -1;
    else if (left_legend->values[g_sort_column] < right_legend->values[g_sort_column])
        result = 1;
    else
    {
        for (long i = 0; i < k_graph_column_count; ++i)
        {
            if (i != g_sort_column)
            {
                if (left_legend->values[i] > right_legend->values[i])
                {
                    result = -1;
                    break;
                }
                else if (left_legend->values[i] < right_legend->values[i])
                {
                    result = 1;
                    break;
                }
            }
        }
    }
    return result;
}

void render_debug_graph_legend_post_process(s_render_debug_graph_config const * config, s_graph_series_legend_set * set, long count)
{
    g_sort_column = config->m_legend_position;
    qsort(&set->series[0], count, sizeof(s_graph_series_legend), debug_graph_legend_qsort_proc);
}

void render_debug_graph_legend_draw(s_render_debug_graph_config const * config, c_simple_font_screen_display * display,
    s_graph_series_legend_set * set, long count, long start_row, long start_column)
{
    c_static_string<20> formatted_value;
    long row = start_row;
    unsigned long const legend_color = 0xFF00FF00;
    display->open_session(1.0f);
    long column = start_column;
    display->draw(column, row, legend_color, "Data Series Name");
    column += 90;
    for (long i = 0; i < k_graph_column_count; ++i)
    {
        display->draw(column, row, legend_color, g_column_names[i]);
        column += 20;
    }
    ++row;
    column = start_column;
    display->draw(column, row, legend_color, "---------------------------------------------------------------------------------------------------------------------------------------------------------------------------");
    ++row;
    for (long i = 0; i < count; ++i)
    {
        s_graph_series_legend * current_legend = &set->series[i];
        long color_index = render_debug_graph_lookup_in_color_cache(current_legend);
        unsigned long color = real_argb_color_to_pixel32(&k_series_colors[color_index]);
        column = start_column;
        display->draw(column, row, color, current_legend->name.get_string());
        column += 90;
        for (long j = 0; j < k_graph_column_count; ++j)
        {
            c_static_string<256> format;
            format.print("%%0.%df", config->m_legend_column_count);
            formatted_value.print(format.get_string(), current_legend->values[j], config->m_y_axis_label.get_string());
            display->draw(column, row, color, formatted_value.get_string());
            column += 20;
        }
        ++row;
    }
    display->close_session();
}

void render_debug_graph_data_with_legend(s_render_debug_graph_config const * config, c_render_debug_line_drawer * drawer,
    c_simple_font_screen_display * display, real_point2d const * top_left, real_point2d const * bottom_right)
{
    s_graph_series_legend_set series_set;
    s_graph_series_legend entry;
    long start_row;
    real_point2d graph_origin;
    bool show_series;
    long series_count;
    render_debug_graph_clear_legend(config, &entry);
    series_set.series.set_memory(0);
    if (!g_color_cache_initialized)
    {
        render_debug_graph_clear_color_cache();
        g_color_cache_initialized = true;
    }
    render_debug_graph_color_cache_update();
    if (display->open_session(1.0f))
    {
        long column;
        display->get_text_row_column_from_screen_pos(top_left, &column, &start_row);
        display->close_session();
        ++column;
        ++start_row;
        graph_origin.x = top_left->x;
        graph_origin.y = top_left->y + (bottom_right->y - top_left->y) * config->m_line_thickness;
        series_count = 0;
        real_point2d data_point;
        config->m_iterator->begin_all_series();
        while (config->m_iterator->next_series(&entry.name))
        {
            entry.name.set_length(90);
            while (config->m_iterator->next_data_point_in_series(&data_point))
            {
                entry.sum += data_point.y;
                if (data_point.y > entry.values[3])
                    entry.values[3] = data_point.y;
                entry.values[0] = data_point.y;
                if (data_point.y != 0.0f)
                    entry.values[1] = data_point.y;
                ++entry.count;
            }
            series_count = render_debug_graph_process_legend(config, &entry, &series_set, series_count);
            render_debug_graph_clear_legend(config, &entry);
        }
        show_series = false;
        config->m_iterator->begin_all_series();
        while (config->m_iterator->next_series(&entry.name))
        {
            entry.name.set_length(90);
            if (render_debug_graph_is_legend_in_legend_set(&entry, &series_set, series_count))
                show_series = true;
            else
                show_series = false;
            if (show_series)
            {
                real_point2d previous, point_on_screen;
                long point_count = 0;
                long series_color_index = render_debug_graph_lookup_in_color_cache(&entry);
                drawer->set_color(real_argb_color_to_pixel32(&k_series_colors[series_color_index]));
                while (config->m_iterator->next_data_point_in_series(&data_point))
                {
                    point_on_screen.x = real_map_linear_intervals(config->m_x_axis_minimum, config->m_x_axis_maximum, graph_origin.x, bottom_right->x, data_point.x);
                    point_on_screen.y = real_map_linear_intervals(config->m_y_axis_minimum, config->m_y_axis_maximum, bottom_right->y, graph_origin.y, data_point.y);
                    ++point_count;
                    if (point_count >= 2)
                        drawer->add_line_2d(&previous, &point_on_screen);
                    previous = point_on_screen;
                }
            }
        }
        render_debug_graph_legend_post_process(config, &series_set, series_count);
        render_debug_graph_legend_draw(config, display, &series_set, series_count, start_row, column);
        {
            float last_event_x = -9999.0f;
            float event_x = 0.0f;
            c_static_string<256> event_text;
            int16_point2d origin_position;
            long event_start_column, row;
            origin_position.x = (short)graph_origin.x;
            origin_position.y = (short)graph_origin.y;
            display->get_text_row_column_from_screen_pos(origin_position, &event_start_column, &row);
            --row;
            long event_row = row;
            drawer->set_color(real_argb_color_to_pixel32(global_real_argb_white));
            config->m_iterator->begin_events();
            while (config->m_iterator->next_event(&event_x, &event_text))
            {
                real_point2d line_start, line_end;
                line_start.x = real_map_linear_intervals(config->m_x_axis_minimum, config->m_x_axis_maximum, graph_origin.x, bottom_right->x, event_x);
                line_start.y = graph_origin.y;
                line_end.x = line_start.x;
                line_end.y = bottom_right->y;
                drawer->add_line_2d(&line_start, &line_end);
                int16_point2d label_position;
                label_position.x = (short)(long)line_start.x;
                label_position.y = 0;
                display->open_session(1.0f);
                long label_column, label_row;
                display->get_text_row_column_from_screen_pos(label_position, &label_column, &label_row);
                if (fabsf(event_x - last_event_x) < fabsf(config->m_x_axis_maximum - config->m_x_axis_minimum) * 0.15f)
                    --event_row;
                else
                    event_row = row;
                display->draw(label_column, event_row, real_argb_color_to_pixel32(global_real_argb_white), event_text.get_string());
                display->close_session();
                last_event_x = event_x;
            }
        }
    }
}

void s_render_debug_graph_config::initialize_to_defaults()
{
    m_title.set("default");
    m_y_axis_label.set("default_range");
    m_x_axis_label.set("default_domain");
    {
        c_simple_font_screen_display display;
        display.open_session(1.0f);
        m_bounds.x0 = 0;
        m_bounds.x1 = (short)display.get_max_column();
        m_bounds.y0 = (short)(display.get_max_row() / 5 - 1);
        m_bounds.y1 = (short)(display.get_max_row() * 4 / 5 + 1);
    }
    m_x_axis_minimum = 0.0f;
    m_x_axis_maximum = 10.0f;
    m_y_axis_minimum = 0.0f;
    m_y_axis_maximum = 10.0f;
    m_x_axis_grid_spacing = 1.0f;
    m_y_axis_grid_spacing = 1.0f;
    m_columns.set_all();
    m_legend_position = 0;
    m_legend_column_count = 2;
    m_line_thickness = 0.5f;
    m_iterator = NULL;
}

void render_debug_graph_draw_grid_lines(s_render_debug_graph_config const * config, c_render_debug_line_drawer * drawer,
    c_simple_font_screen_display * display, real_point2d const * top_left, real_point2d const * bottom_right)
{
    unsigned long const line_color = 0xFF404000;
    unsigned long const label_color = 0xFFFFFF00;
    drawer->set_color(line_color);
    long grid_line_count = (long)((config->m_y_axis_maximum - config->m_y_axis_minimum) / config->m_y_axis_grid_spacing) + 1;
    for (long index = 0; index < grid_line_count; ++index)
    {
        real_point2d line[2];
        long column, row;
        line[0].x = top_left->x;
        line[0].y = real_map_linear_intervals(config->m_y_axis_minimum, config->m_y_axis_maximum, bottom_right->y, top_left->y,
            config->m_y_axis_minimum + config->m_y_axis_grid_spacing * index);
        line[1].y = line[0].y;
        line[1].x = bottom_right->x;
        if (index > 0 && index < grid_line_count - 1)
            render_debug_graph_draw_dashed_line(drawer, line, 40);
        line[0].x = top_left->x;
        display->open_session(1.0f);
        display->get_text_row_column_from_screen_pos(&line[0], &column, &row);
        display->draw(column + 1, row - 1, label_color, "%0.3f %s", config->m_y_axis_minimum + config->m_y_axis_grid_spacing * index, config->m_y_axis_label.get_string());
        display->close_session();
    }
    grid_line_count = (long)((config->m_x_axis_maximum - config->m_x_axis_minimum) / config->m_x_axis_grid_spacing) + 1;
    for (long index = 0; index < grid_line_count; ++index)
    {
        real_point2d line[2];
        long column, row;
        line[0].x = real_map_linear_intervals(config->m_x_axis_minimum, config->m_x_axis_maximum, top_left->x, bottom_right->x,
            config->m_x_axis_minimum + config->m_x_axis_grid_spacing * index);
        line[0].y = bottom_right->y;
        line[1].x = line[0].x;
        line[1].y = top_left->y;
        if (index > 0 && index < grid_line_count)
            render_debug_graph_draw_dashed_line(drawer, line, 20);
        line[0].y = bottom_right->y;
        display->open_session(1.0f);
        display->get_text_row_column_from_screen_pos(&line[0], &column, &row);
        display->draw(column, row, label_color, "%0.1f", config->m_x_axis_minimum + config->m_x_axis_grid_spacing * index);
        display->draw(column, row + 1, label_color, "%s", config->m_x_axis_label.get_string());
        display->close_session();
    }
}

void render_debug_graph(s_render_debug_graph_config const * config)
{
    unsigned long const title_color = 0xFF00FF00;
    unsigned long const border_color = 0xFFFFFF00;
    c_render_debug_line_drawer drawer;
    c_simple_font_screen_display font;
    real_point2d border[4], graph_corners[2];
    vassert_tag_debug_untracked_jul_11_2011(732, config->m_iterator, "config->iterator");
    if (font.open_session(1.0f))
    {
        font.draw(config->m_bounds.x0, config->m_bounds.y0, title_color, config->m_title.get_string());
        int16_point2d points[4];
        font.get_screen_pos_from_text_column_row(config->m_bounds.x0, config->m_bounds.y0 + 1, &points[0]);
        font.get_screen_pos_from_text_column_row(config->m_bounds.x0, config->m_bounds.y1, &points[1]);
        font.get_screen_pos_from_text_column_row(config->m_bounds.x1, config->m_bounds.y0 + 1, &points[2]);
        font.get_screen_pos_from_text_column_row(config->m_bounds.x1, config->m_bounds.y1, &points[3]);
        for (long i = 0; i < 4; ++i)
        {
            border[i].x = (float)points[i].x;
            border[i].y = (float)points[i].y;
        }
        graph_corners[0].x = border[0].x;
        graph_corners[0].y = border[0].y;
        graph_corners[0].y += (border[1].y - border[0].y) * config->m_line_thickness;
        graph_corners[1].x = border[2].x;
        graph_corners[1].y = graph_corners[0].y;
        drawer.set_color(border_color);
        drawer.add_line_2d(&border[0], &border[2]);
        drawer.add_line_2d(&border[2], &border[3]);
        drawer.add_line_2d(&border[3], &border[1]);
        drawer.add_line_2d(&border[1], &border[0]);
        drawer.add_line_2d(&graph_corners[0], &graph_corners[1]);
        font.close_session();
        render_debug_graph_draw_grid_lines(config, &drawer, &font, &graph_corners[0], &border[3]);
        render_debug_graph_data_with_legend(config, &drawer, &font, &border[0], &border[3]);
    }
}

float real_map_linear_intervals(float source_begin, float source_end, float target_begin, float target_end, float input)
{
    bool in_range = source_end > source_begin ?
        input >= source_begin - 0.0001f && input <= source_end + 0.0001f :
        input <= source_begin + 0.0001f && input >= source_end - 0.0001f;
    bool tiny = fabsf(source_end - source_begin) <= 0.001f;
    float output = target_begin;
    if (tiny)
    {
        generate_event(_event_warning, "real_map_linear_intervals: infinitely tiny source interval.  Returning target_begin.");
    }
    if (!in_range)
    {
        generate_event(_event_verbose, "real_map_linear_intervals: input value out of source range.  Clamping.");
    }
    if (!tiny)
    {
        float scale = (input - source_begin) / (source_end - source_begin);
        float target_delta = target_end - target_begin;
        output = target_begin + scale * target_delta;
        output = target_end > target_begin ? real_max(real_min(output, target_end), target_begin) :
            real_max(real_min(output, target_begin), target_end);
    }
    return output;
}
