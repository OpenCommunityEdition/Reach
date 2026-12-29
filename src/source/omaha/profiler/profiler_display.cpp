/* ---------- headers */

#include "omaha\profiler\profiler_display.h"
#include "omaha\profiler\profiler.h"
#include "omaha\profiler\profiler_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\math\real_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\color_math.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\simple_font.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\multithreading\threads.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\hs\hs_globals_external.h"
#include "foundation\threadlib\multithreading\profiler\mt_profiler_store.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"

#include <math.h>
#include <string.h>

extern "C" int __stdcall lstrlenA(char const * string);

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * k_profiler_data_sorting_method_names[] =
{
    "total inclusive",
    "total exclusive",
    "peak inclusive",
    "peak exclusive",
    "total sync time",
    "peak sync owners",
    "total gpu time",
    "peak gpu owners",
    "total_calls"
};

char const * k_profiler_display_type_names[] =
{
    "live data",
    "snapshot",
    "collection"
};

char const * k_profiler_layout_type_names[] =
{
    "default",
    "minimal",
    "moderate",
    "timings"
};

/* ---------- public code */

void push_bar(
    real_point2d start,
    real_point2d end,
    unsigned long color0,
    unsigned long color1,
    unsigned long height,
    unsigned long flags,
    c_render_debug_line_drawer line_drawer)
{
    for (unsigned long row = 0; row < height; row++)
    {
        line_drawer.add_line_2d(&start, &end, color0, color1);
        start.y += 1.0f;
        end.y += 1.0f;
    }
}

void push_text(
    real_point2d start,
    real_point2d end,
    char const * text,
    c_simple_font_screen_display & font_display)
{
    if (text != NULL)
    {
        if ((end.x - start.x) > static_cast<float>((strlen(text) + 1) * 6))
        {
            unsigned long text_color = 0xFFFFFFFF;
            int16_point2d screen_pos;
            screen_pos.x = static_cast<short>(start.x + 6.0f);
            screen_pos.y = static_cast<short>(start.y);
            long column;
            long line;
            font_display.get_text_row_column_from_screen_pos(screen_pos, &column, &line);
            font_display.draw(column, line, text_color, "%s", text);
        }
    }
}

unsigned long const get_color_from_index(long index)
{
    static unsigned long const k_colors[14] =
    {
        0xFFCFCFFF,
        0xFF00FF00,
        0xFF00FFFF,
        0xFFFF0000,
        0xFFFF00FF,
        0xFFCFCF00,
        0xFFFFFFFF,
        0xFF00CFCF,
        0xFF007F00,
        0xFF007F7F,
        0xFF7F0000,
        0xFF7F007F,
        0xFF7F7F00,
        0xFF7F7F7F
    };
    long const color_count = 14;
    long color_index = index % color_count;
    return k_colors[color_index];
}

void render_profile_section_text(
    c_simple_font_screen_display & font_display,
    long definition_index,
    c_profiler_timing_report const & report,
    long column,
    long row)
{
    s_profile_definition const * desc = profiler_get_definition(definition_index);
    unsigned long display_color = get_color_from_index(definition_index);
    float inv_count = static_cast<float>(report.m_call_count);
    float in_time = fixed_to_real(report.m_inclusive_time);
    float avg_inclusive_time = in_time / inv_count;
    float inc_peak = fixed_to_real(report.m_max_inclusive_time);
    float exc_time = fixed_to_real(report.total_exclusive_time());
    float average_excl = exc_time / inv_count;
    float exc_max = fixed_to_real(report.m_max_exclusive_time);
    float stall_sync = fixed_to_real(report.m_inclusive_count);
    float blocking_avg = stall_sync / inv_count;
    float peak_sync_stall = fixed_to_real(report.m_peak_blocking_time);
    float d3d_ms = fixed_to_real(report.m_child_count);
    float avg_gpu_time = d3d_ms / inv_count;
    float peak_gpu_ms = fixed_to_real(report.m_peak_gpu_stall_time);

    char block_buffer[38] = "";
    char gpu_desc[38] = "";

    if (stall_sync > 0.01f)
    {
        csnzprintf(
            block_buffer,
            38,
            "%6.02f %6.02f %6.02f %s%s",
            stall_sync,
            blocking_avg,
            peak_sync_stall,
            (report.m_peak_blocking_tick == definition_index) ? "*" : "",
            get_sync_primitive_name(report.m_blocking_thread, report.m_blocking_type));
    }

    if (d3d_ms > 0.01f)
    {
        csnzprintf(
            gpu_desc,
            38,
            "%6.02f %6.02f %6.02f %s%s",
            d3d_ms,
            avg_gpu_time,
            peak_gpu_ms,
            (report.m_peak_gpu_stall_tick == definition_index) ? "*" : "",
            rasterizer_profile_get_stall_name(report.m_gpu_stall_type));
    }

    char display_name[40];
    csnzprintf(display_name, 40, "%s", desc->name);
    long name_length = lstrlenA(display_name);
    if (name_length > 38)
    {
        display_name[36] = '.';
        display_name[37] = '.';
        display_name[38] = '.';
        display_name[39] = '\0';
    }

    font_display.draw(column, row, display_color, "%-36s", display_name);
    font_display.draw(
        column + 40,
        row,
        display_color,
        "% 3i %6.02f %6.02f %6.02f %6.02f %6.02f %6.02f %-37s %-37s",
        report.m_call_count,
        in_time,
        avg_inclusive_time,
        inc_peak,
        exc_time,
        average_excl,
        exc_max,
        block_buffer,
        gpu_desc);
}

void c_profiler_performance_monitor::render_display(void)
{
    static long profile_definition_index = profiler_add_new_definition(
        "render_profile_display",
        0,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\profiler\\profiler_display.cpp",
        362);
    c_profile_instance scope_instance(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        scope_instance.begin();
    }

    c_simple_font_screen_display screen_display;
    if (m_display_enabled && screen_display.open_session(1.0f))
    {
        unsigned long grid_color = 0xFFFFFF00;
        unsigned long header_text_color = 0xFFFFFF00;
        unsigned long label_color = 0xCFFFCF00;

        long selected_session = m_display_session;
        screen_display.draw(0, 0, label_color, "SESSION... (F7/shft-F7)");
        screen_display.draw(0, 1, get_color_from_index(selected_session), "%i (%s)", selected_session, get_profile_session_name(selected_session));

        // Note: profiler_definitions.h has m_sort_method at 0x1DA048 and m_display_attribute at 0x1DA04C (swapped vs binary).
        long filter_mode = m_sort_method;
        screen_display.draw(35, 0, label_color, "FILTER... (F8/shft-F8)");
        screen_display.draw(35, 1, get_color_from_index(filter_mode), "budget:%s substring:%s", profiler_get_budget_name(filter_mode), profiler_substring_filtering_active() ? "yes" : "no");

        long active_sort = m_display_attribute;
        screen_display.draw(70, 0, label_color, "SORTING... (F9/shft-F9)");
        screen_display.draw(70, 1, get_color_from_index(active_sort), "%i (%s)", active_sort, k_profiler_data_sorting_method_names[active_sort]);

        long refresh_mode = m_update_type;
        screen_display.draw(105, 0, label_color, "UPDATE... (ctrl-F9)");
        if (refresh_mode == 0)
        {
            screen_display.draw(105, 1, get_color_from_index(refresh_mode), "%i (%s)", refresh_mode, k_profiler_display_type_names[refresh_mode]);
        }
        else
        {
            screen_display.draw(105, 1, get_color_from_index(refresh_mode), "%i (%isec %s)", refresh_mode, g_profiler_collection_interval, k_profiler_display_type_names[refresh_mode]);
        }

        long layout_kind = m_layout_type;
        screen_display.draw(140, 0, label_color, "LAYOUT... (ctrl-F8)");
        screen_display.draw(140, 1, get_color_from_index(layout_kind), "%i (%s)", layout_kind, k_profiler_layout_type_names[layout_kind]);

        if (selected_session < 10)
        {
            c_critical_section_scope auto_lock(
                false ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_profiler_display]);

            static long const k_layout_flags[4] = { 0xF, 0x3, 0x7, 0x17 };
            long view_flags = k_layout_flags[layout_kind];

            int16_point2d screen_min;
            int16_point2d rect_max;
            screen_display.get_screen_pos_from_text_column_row(0, 29, &screen_min);
            screen_display.get_screen_pos_from_text_column_row(161, screen_display.get_max_row() - 4, &rect_max);
            screen_min.y += 2;
            rect_max.y -= 2;

            c_profiler_performance_display_data * display_data = &m_sortable_display_data[m_public_sorted_sesson_index];

            if (view_flags & 0x1)
            {
                unsigned long summary_color = 0xFF00FFFF;
                screen_display.draw(
                    0,
                    4,
                    summary_color,
                    "SESSION:%s   <duration:%8.02fms>   <profiled:%8.02fms>   <sync-block:%8.02fms>   <D3D-block:%8.02fms>   <overhead:%8.02fms>",
                    get_profile_session_name(selected_session),
                    fixed_to_real(display_data->m_duration),
                    fixed_to_real(display_data->m_child_duration),
                    fixed_to_real(display_data->m_child_overhead),
                    fixed_to_real(display_data->m_self_overhead),
                    fixed_to_real(display_data->m_profiler_overhead));
            }

            if (view_flags & 0x2)
            {
                long const column_count = 4;
                long item_count = s_static_array<s_budget_display_data, k_total_profile_budgets>::get_count();
                long line_count = item_count / 4;
                long text_width = screen_display.get_column_width(column_count);
                unsigned long green_argb = 0xFF00FF00;
                unsigned long yellow_argb = 0xFFFFFF00;
                unsigned long alert_color = 0xFFFF0000;

                screen_display.draw(0, 6, green_argb, "BUDGETS:");
                long entry_index = 1;
                for (long row = 0; row < line_count + 1; row++)
                {
                    for (long col = 0; col < column_count; col++)
                    {
                        if (entry_index < k_total_profile_budgets)
                        {
                        s_budget_display_data & budget_info = display_data->m_budget_display_data.element(entry_index);
                        unsigned long draw_color = green_argb;
                        if (budget_info.percent_of_budget >= 100.0f)
                        {
                            draw_color = alert_color;
                        }
                        else if (budget_info.percent_of_budget >= 90.0f)
                        {
                            draw_color = yellow_argb;
                        }
                        screen_display.draw(
                            col * text_width,
                            row + 7,
                            draw_color,
                            "%12s <%7.02fms %7.02fms %5.01f%%>",
                            profiler_get_budget_name(entry_index),
                            budget_info.inclusive_ms,
                            budget_info.exclusive_ms,
                            budget_info.percent_of_budget);
                            entry_index++;
                        }
                    }
                }
            }

            if (view_flags & 0x4)
            {
                screen_display.draw(0, 13, header_text_color, "SECTION NAME");
                screen_display.draw(40, 12, label_color, "    +----Inclusive-----+ +----Exclusive-----+ +-------Inclusive Sync Stalls-------+ +-------Inclusive D3D Stalls--------+ ");
                screen_display.draw(40, 13, header_text_color, "CNT  TOTAL  AVRGE   PEAK  TOTAL  AVRGE   PEAK  TOTAL  AVRGE   PEAK TYPE              TOTAL  AVRGE   PEAK TYPE");

                long max_sections = (view_flags & 0x10) ? 40 : 10;
                long display_count = (display_data->m_section_count > max_sections) ? max_sections : display_data->m_section_count;
                for (long i = 0; i < display_count; i++)
                {
                    render_profile_section_text(
                        screen_display,
                        display_data->m_section_display_data[i].definition_index,
                        display_data->m_section_display_data[i].report,
                        0,
                        i + 14);
                }
            }

            if (view_flags & 0x8)
            {
                long history_top = m_history_write_index.peek();
                long filled_count = m_history_count.peek();
                long max_def_index = NONE;
                float history_max = 0.0f;
                long peak_game_tick = 0;
                c_profiler_timing_report max_timing_report;

                for (long i = 0; i < filled_count; i++)
                {
                    long slot_index = history_top - i;
                    if (slot_index < 0)
                    {
                        slot_index += k_maximum_profile_history_grid_lines;
                    }
                    if (m_history_grid_line[slot_index].sort_method == active_sort &&
                        m_history_grid_line[slot_index].display_session == selected_session &&
                        m_history_grid_line[slot_index].attribute == filter_mode)
                    {
                        if (max_def_index == NONE || m_history_grid_line[slot_index].max_value > history_max)
                        {
                            max_def_index = m_history_grid_line[slot_index].peak_def_index;
                            history_max = m_history_grid_line[slot_index].max_value;
                            max_timing_report = m_history_grid_line[slot_index].m_timing;
                            peak_game_tick = m_history_grid_line[slot_index].game_tick;
                        }
                    }
                }

                // Note: profiler_definitions.h names offset 0x1DD428 m_spike_threshold.
                m_spike_threshold = (m_spike_threshold > history_max) ? m_spike_threshold : history_max;
                m_spike_threshold = (m_spike_threshold > 0.1f) ? m_spike_threshold : 0.1f;
                if (m_spike_threshold > history_max)
                {
                    m_spike_threshold = ((m_spike_threshold * 0.9f) > history_max) ? (m_spike_threshold * 0.9f) : history_max;
                }

                real_point2d upper_left = { static_cast<float>(screen_min.x), static_cast<float>(screen_min.y) };
                real_point2d corner_tr = { static_cast<float>(rect_max.x), static_cast<float>(screen_min.y) };
                real_point2d bottom_left = { static_cast<float>(screen_min.x), static_cast<float>(rect_max.y) };
                real_point2d lower_right = { static_cast<float>(rect_max.x), static_cast<float>(rect_max.y) };

                float chart_x_scale = (lower_right.x - bottom_left.x) / 90.0f;
                float vertical_scale = (bottom_left.y - upper_left.y) / m_spike_threshold;

                float grid_spacing = 500.0f;
                if (m_spike_threshold < 1000.0f)
                {
                    grid_spacing = 100.0f;
                }
                if (m_spike_threshold < 200.0f)
                {
                    grid_spacing = 50.0f;
                }
                if (m_spike_threshold < 100.0f)
                {
                    grid_spacing = 10.0f;
                }
                if (m_spike_threshold < 50.0f)
                {
                    grid_spacing = 5.0f;
                }
                if (m_spike_threshold < 10.0f)
                {
                    grid_spacing = 2.0f;
                }
                if (m_spike_threshold < 5.0f)
                {
                    grid_spacing = 1.0f;
                }
                if (m_spike_threshold <= 1.0f)
                {
                    grid_spacing = 0.1f;
                }

                screen_display.draw(0, 26, grid_color, "GRID RANGE: %6.02f MARKED@ %6.02f", m_spike_threshold, grid_spacing);
                if (max_def_index != NONE)
                {
                    unsigned long peak_color = get_color_from_index(max_def_index);
                    render_profile_section_text(screen_display, max_def_index, max_timing_report, 0, 27);
                    screen_display.draw(
                        0,
                        28,
                        peak_color,
                        "peak occurred at tick: %i\t\t\t\t\tcurrent tick: %i",
                        peak_game_tick,
                        saved_film_manager_get_current_tick_estimate());
                }

                {
                    c_render_debug_line_drawer line_drawer;
                    line_drawer.set_color(global_real_argb_black);
                    long grid_line_count = static_cast<long>(m_spike_threshold / grid_spacing);
                    for (long grid_index = 0; grid_index <= grid_line_count; grid_index++)
                    {
                        real_point2d line_start = bottom_left;
                        real_point2d dest = lower_right;
                        line_start.y -= static_cast<float>(grid_index) * grid_spacing * vertical_scale;
                        dest.y -= static_cast<float>(grid_index) * grid_spacing * vertical_scale;
                        line_drawer.add_line_2d(&line_start, &dest);
                    }
                }

                for (long i = 1; i < filled_count; i++)
                {
                    c_render_debug_line_drawer line_drawer;
                    long new_slot = history_top - i;
                    long old_slot = history_top - (i - 1);
                    if (new_slot < 0)
                    {
                        new_slot += k_maximum_profile_history_grid_lines;
                    }
                    if (old_slot < 0)
                    {
                        old_slot += k_maximum_profile_history_grid_lines;
                    }

                    if (m_history_grid_line[old_slot].sort_method == active_sort &&
                        m_history_grid_line[old_slot].display_session == selected_session &&
                        m_history_grid_line[old_slot].attribute == filter_mode &&
                        m_history_grid_line[new_slot].sort_method == active_sort &&
                        m_history_grid_line[new_slot].display_session == selected_session &&
                        m_history_grid_line[new_slot].attribute == filter_mode)
                    {
                        long unmatched[8];
                        for (long entry_index = 0; entry_index < 8; entry_index++)
                        {
                            unmatched[entry_index] = 1;
                        }

                        for (long curr_index = 0; curr_index < 8; curr_index++)
                        {
                            s_profile_history_entry * sample = &m_history_grid_line[new_slot].entries[curr_index];
                            argb_color trace_color;
                            unsigned long section_color = get_color_from_index(sample->definition_index);
                            pixel32_to_real_argb_color(section_color, &trace_color);
                            line_drawer.set_color(&trace_color);

                            real_point2d first_point = lower_right;
                            first_point.x = lower_right.x - static_cast<float>(i) * chart_x_scale;
                            first_point.y = lower_right.y - sample->value * vertical_scale;

                            real_point2d second_point = lower_right;
                            second_point.x = lower_right.x - static_cast<float>(i - 1) * chart_x_scale;

                            for (long prev_index = 0; prev_index < 8; prev_index++)
                            {
                                s_profile_history_entry * prev_entry = &m_history_grid_line[old_slot].entries[prev_index];
                                if (prev_entry->definition_index == sample->definition_index)
                                {
                                    second_point.y = lower_right.y - prev_entry->value * vertical_scale;
                                    unmatched[prev_index] = 0;
                                }
                            }

                            line_drawer.add_line_2d(&second_point, &first_point);
                        }

                        for (long prev_index = 0; prev_index < 8; prev_index++)
                        {
                            s_profile_history_entry * prev_entry = &m_history_grid_line[old_slot].entries[prev_index];
                            if (unmatched[prev_index] == 1)
                            {
                                argb_color trace_color;
                                unsigned long section_color = get_color_from_index(prev_entry->definition_index);
                                pixel32_to_real_argb_color(section_color, &trace_color);
                                line_drawer.set_color(&trace_color);

                                real_point2d line_start = lower_right;
                                line_start.x = lower_right.x - static_cast<float>(i - 1) * chart_x_scale;
                                line_start.y = lower_right.y - prev_entry->value * vertical_scale;

                                real_point2d dest = lower_right;
                                dest.x = lower_right.x - static_cast<float>(i) * chart_x_scale;

                                line_drawer.add_line_2d(&line_start, &dest);
                            }
                        }
                    }
                }

                {
                    c_render_debug_line_drawer border_drawer;
                    border_drawer.set_color(global_real_argb_yellow);
                    border_drawer.add_line_2d(&upper_left, &corner_tr);
                    border_drawer.add_line_2d(&corner_tr, &lower_right);
                    border_drawer.add_line_2d(&lower_right, &bottom_left);
                    border_drawer.add_line_2d(&bottom_left, &upper_left);
                }
            }
        }

        if (selected_session >= 10)
        {
            if (selected_session == 11)
            {
                mt_profiler_set_mode(_mt_profiler_mode_core_misses);
            }
            if (selected_session == 12)
            {
                mt_profiler_set_mode(_mt_profiler_mode_total_misses);
            }
            if (selected_session == 10)
            {
                mt_profiler_set_mode(_mt_profiler_mode_time);
            }
            if (selected_session == 13)
            {
                mt_profiler_set_mode(_mt_profiler_mode_instructions);
            }

            static long s_right_column = 180;
            static long s_bottom_row_offset = -4;
            static long s_left_column = -8;
            static long s_top_row = 3;
            static float s_top_margin = -2.0f;
            static unsigned long s_bar_height = 9;

            int16_point2d screen_min;
            int16_point2d br_pos;
            screen_display.get_screen_pos_from_text_column_row(s_left_column, s_top_row, &screen_min);
            screen_display.get_screen_pos_from_text_column_row(s_right_column, screen_display.get_max_row() - s_bottom_row_offset, &br_pos);
            screen_min.y += 2;
            br_pos.y -= 2;

            s_profiler_frame_header * frame_header = mt_profiler_get_frame(0);
            if (frame_header != NULL)
            {
                c_render_debug_line_drawer mt_drawer;

                real_point2d upper_left = { static_cast<float>(screen_min.x), static_cast<float>(screen_min.y) };
                real_point2d bottom_left_corner = { static_cast<float>(br_pos.x), static_cast<float>(screen_min.y) };
                real_point2d rt_pt = { static_cast<float>(screen_min.x), static_cast<float>(br_pos.y) };
                real_point2d clip_br = { static_cast<float>(br_pos.x), static_cast<float>(br_pos.y) };

                mt_drawer.set_color(global_real_argb_orange);
                mt_drawer.add_line_2d(&upper_left, &bottom_left_corner);
                mt_drawer.add_line_2d(&bottom_left_corner, &clip_br);
                mt_drawer.add_line_2d(&clip_br, &rt_pt);
                mt_drawer.add_line_2d(&rt_pt, &upper_left);

                s_storage_context * context_array = frame_header->get_context_ptr();
                real_point2d right_pt;
                s_storage_thread * frame_thread_ptr = frame_header->get_thread_ptr();

                float bar_step = static_cast<float>(s_bar_height + 1);
                real_point2d rect_start;
                float margin_left = 120.0f;
                float bounds_left = upper_left.x + bar_step;
                float data_left = bounds_left + margin_left;
                float right_edge = bottom_left_corner.x - bar_step;
                float start_y = upper_left.y + s_top_margin;

                float dur_ms = frame_header->duration;
                long frame_limit = static_cast<long>(ceil(dur_ms / 34.333328f));
                if (frame_limit < 1)
                {
                    frame_limit = 1;
                }
                if (frame_limit > 4)
                {
                    frame_limit = 4;
                }
                float frame_span = static_cast<float>(frame_limit) * 33.333328f;

                static unsigned char s_frame_history[60];
                static long s_frame_history_index;
                if (s_frame_history_index == 0)
                {
                    for (long i = 0; i < 60; i++)
                    {
                        s_frame_history[i] = 1;
                    }
                }
                s_frame_history[s_frame_history_index] = static_cast<unsigned char>(frame_limit);
                s_frame_history_index = (s_frame_history_index + 1) % 60;

                long accum = 0;
                for (long i = 0; i < 60; i++)
                {
                    accum += s_frame_history[i];
                }
                frame_limit = static_cast<long>(floor(static_cast<float>(accum) / 60.0f));

                frame_span = static_cast<float>(frame_limit) * 33.333332f;
                float ms_to_x = (right_edge - data_left) / frame_span;

                {
                    long major_ticks = frame_limit * 2;
                    long grid_ticks;
                    real_point2d line_start;
                    real_point2d tick_p1;
                    for (grid_ticks = 0; grid_ticks < major_ticks; grid_ticks++)
                    {
                        line_start.x = static_cast<float>(data_left + static_cast<double>(ms_to_x) * 16.6 * static_cast<float>(grid_ticks));
                        line_start.y = start_y;
                    tick_p1.x = line_start.x;
                    tick_p1.y = line_start.y + 10.0f;
                    mt_drawer.add_line_2d(&line_start, &tick_p1, 0xFFFFFFFF, 0xFFFFFFFF);

                    for (unsigned long sub_index = 0; sub_index < 16; sub_index++)
                    {
                        line_start.x += ms_to_x;
                        line_start.y = start_y;
                        tick_p1.x = line_start.x;
                        tick_p1.y = line_start.y + 4.0f;
                        mt_drawer.add_line_2d(&line_start, &tick_p1, 0xFFFFFFFF, 0xFFFFFFFF);
                    }
                }

                }

                start_y += bar_step + 10.0f;

                c_simple_font_screen_display axis_font;
                axis_font.open_session(1.0f);
                {
                    long column;
                    long line;
                    unsigned char max_row = 0;
                    int16_point2d draw_pos;
                    char const * thread_name;
                    unsigned long th_index;
                    for (th_index = 0; th_index < frame_header->thread_count; th_index++)
                    {
                        thread_name = (frame_thread_ptr[th_index].thread_id != 255)
                            ? get_registered_thread_name(frame_thread_ptr[th_index].thread_id)
                            : "unknown";
                        draw_pos.x = static_cast<short>(bounds_left);
                        draw_pos.y = static_cast<short>(start_y + bar_step * (static_cast<float>(frame_thread_ptr[th_index].row) + 0.5f));
                        if (max_row < frame_thread_ptr[th_index].row)
                        {
                            max_row = static_cast<unsigned char>(frame_thread_ptr[th_index].row);
                        }
                        axis_font.get_text_row_column_from_screen_pos(draw_pos, &column, &line);
                        axis_font.draw(column, line, header_text_color, "%12s(%d)", thread_name, frame_thread_ptr[th_index].hw_thread);
                    }

                if (selected_session > 10)
                {
                    draw_pos.x = static_cast<short>(bounds_left);
                    draw_pos.y = static_cast<short>(start_y + bar_step * (static_cast<float>(max_row) + 0.5f));
                    draw_pos.y += bar_step * 2.0f;

                    if (selected_session == 11)
                    {
                        for (unsigned long core_index = 0; core_index < 3; core_index++)
                        {
                            float cost_ms = frame_header->hw_values[core_index];
                            cost_ms *= 1000.0f;
                            axis_font.get_text_row_column_from_screen_pos(draw_pos, &column, &line);
                            axis_font.draw(column, line, header_text_color, "C%d L2 Cost %2.2fms", core_index, cost_ms);
                            draw_pos.y = static_cast<short>(static_cast<float>(draw_pos.y) + bar_step);
                        }
                    }
                    if (selected_session == 12)
                    {
                        float cost_ms = frame_header->hw_values[0];
                        cost_ms *= 1000.0f;
                        axis_font.get_text_row_column_from_screen_pos(draw_pos, &column, &line);
                        axis_font.draw(column, line, header_text_color, "LHS Cost %2.2fms", cost_ms);
                        draw_pos.y = static_cast<short>(static_cast<float>(draw_pos.y) + bar_step);
                    }
                    if (selected_session == 13)
                    {
                        for (unsigned long hw_index = 0; hw_index < 6; hw_index++)
                        {
                            float ipc_value = frame_header->hw_values[hw_index];
                            axis_font.get_text_row_column_from_screen_pos(draw_pos, &column, &line);
                            axis_font.draw(column, line, header_text_color, "thd%d ipc %1.3f", hw_index, ipc_value);
                            draw_pos.y = static_cast<short>(static_cast<float>(draw_pos.y) + bar_step);
                        }
                    }
                }

                }

                for (unsigned long context_index = 0; context_index < frame_header->context_count; context_index++)
                {
                    float origin_y = bar_step * static_cast<float>(frame_thread_ptr[context_array[context_index].thread_index].row);
                    rect_start.x = data_left + context_array[context_index].get_start() * ms_to_x;
                    right_pt.x = data_left + context_array[context_index].get_end() * ms_to_x;
                    rect_start.y = origin_y + start_y + bar_step * static_cast<float>(context_array[context_index].depth);
                    right_pt.y = origin_y + start_y + bar_step * static_cast<float>(context_array[context_index].depth);

                    s_mt_context_detail context_detail = mt_profiler_get_context_detail(context_array[context_index].profiler_index);
                    long color_index = context_detail.color_index;
                    unsigned long start_color = mt_profiler_get_color_from_index(color_index);
                    unsigned long tail_color = mt_profiler_get_color_from_index(color_index + 1);
                    if (selected_session > 10)
                    {
                        start_color = mt_profiler_get_color_from_user(context_array[context_index].user_hw, frame_header->user_hw_scale);
                        tail_color = start_color;
                    }
                    push_bar(
                        rect_start,
                        right_pt,
                        start_color,
                        tail_color,
                        s_bar_height,
                        context_array[context_index].wrapped,
                        mt_drawer);
                }

                axis_font.close_session();

                {
                    real_point2d text_start;
                    real_point2d seg_end;
                    c_simple_font_screen_display label_font;
                    label_font.open_session(1.0f);
                    for (unsigned long context_index = 0; context_index < frame_header->context_count; context_index++)
                    {
                        float bar_y = bar_step * static_cast<float>(frame_thread_ptr[context_array[context_index].thread_index].row);
                        text_start.x = data_left + context_array[context_index].get_start() * ms_to_x;
                        seg_end.x = data_left + context_array[context_index].get_end() * ms_to_x;
                        text_start.y = bar_y + start_y + bar_step * static_cast<float>(context_array[context_index].depth);
                        seg_end.y = bar_y + start_y + bar_step * static_cast<float>(context_array[context_index].depth);

                        s_mt_context_detail meta = mt_profiler_get_context_detail(context_array[context_index].profiler_index);
                        push_text(text_start, seg_end, mt_profiler_get_name_from_index(meta.name_index), label_font);
                    }
                    label_font.close_session();
                }

                {
                float offset_ms = 0.0f;
                __int64 cycle_delta = frame_header->vsync_cycles - frame_header->start_time;
                offset_ms = static_cast<float>(cycle_delta) / 49875.0f;
                long attempts = 100;
                while (offset_ms < 0.0f && attempts != 0)
                {
                    offset_ms += 16.666660f;
                    attempts--;
                }
                attempts = 100;
                while (offset_ms > 16.666660f && attempts != 0)
                {
                    offset_ms -= 16.666660f;
                    attempts--;
                }

                real_point2d vsync_top;
                vsync_top.x = data_left + offset_ms * ms_to_x;
                real_point2d bottom;
                bottom.x = vsync_top.x;
                vsync_top.y = start_y;
                bottom.y = rt_pt.y;
                unsigned long color_top = mt_profiler_get_color_from_index(0);
                unsigned long color1 = mt_profiler_get_color_from_index(1);
                mt_drawer.add_line_2d(&vsync_top, &bottom, color_top, color1);

                vsync_top.x = data_left + (offset_ms + 16.666000f) * ms_to_x;
                bottom.x = vsync_top.x;
                mt_drawer.add_line_2d(&vsync_top, &bottom, color_top, color1);
                }
            }
        }

        screen_display.close_session();
    }
}

void profiler_display_render(void)
{
    g_profiler_performance_monitor.render_display();
}

void profiler_display_enable(bool enable)
{
    g_profiler_performance_monitor.display_enable(enable);
}

void profiler_display_freeze_toggle(void)
{
    mt_profiler_toggle_capture();
    g_profiler_performance_monitor.display_freeze_toggle();
}

void profiler_display_session_cycle(long delta)
{
    g_profiler_performance_monitor.display_session_cycle(delta);
}

void profiler_display_sort_method_cycle(long delta)
{
    g_profiler_performance_monitor.display_sort_method_cycle(delta);
}

void profiler_display_attribute_class_cycle(long delta)
{
    g_profiler_performance_monitor.display_attribute_cycle(delta);
}

void profiler_display_update_type_cycle(long delta)
{
    g_profiler_performance_monitor.display_update_type_cycle(delta);
}

void profiler_display_layout_type_cycle(long delta)
{
    g_profiler_performance_monitor.display_layout_type_cycle(delta);
}

void profiler_display_timings_scroll(long delta)
{
    g_profiler_performance_monitor.display_timings_scroll(delta);
}

/* ---------- private code */
