/* ---------- headers */

#include <string.h>

#include "blamlib\megalogamengine.h"
#include "blamlib\megalogamengine_debugging.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\render\render_debug_graph.h"
#include "omaha\render\simple_font.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_megalogamengine_profiling_state g_profiling_state;
long megalo_profiling_mode;

/* ---------- public code */

void megalogamengine_debugging_initialize(void)
{
    memset(&g_profiling_state, 0, sizeof(g_profiling_state));
}

void megalogamengine_debugging_update_before_engine(void)
{
    g_profiling_state.m_previous_frame_index = g_profiling_state.m_current_frame_index;
    g_profiling_state.m_current_frame_index = (g_profiling_state.m_current_frame_index + 1) % k_megalogamengine_profiling_frame_count;
    memset(&g_profiling_state.m_frames[g_profiling_state.m_current_frame_index], 0, sizeof(s_frame_info));
}

void megalogamengine_render_debug_profiling_info(void)
{
    if (get_current_game_engine_index() == 2 && megalo_profiling_mode != 0)
    {
        s_render_debug_graph_config config;
        c_simple_font_screen_display display;

        config.initialize_to_defaults();
        if (display.open_session(1.0f))
        {
            if (megalo_profiling_mode == 1)
            {
                config.m_title.print("megalo time elapsed per trigger");
                config.m_y_axis_label.print("ms");
                config.m_y_axis_maximum = g_profiling_state.m_max_time_elapsed_ms;
            }
            else if (megalo_profiling_mode == 2)
            {
                config.m_title.print("megalo execution count per trigger");
                config.m_y_axis_label.print("#");
                config.m_y_axis_maximum = static_cast<float>(g_profiling_state.m_max_execution_count);
            }

            config.m_x_axis_label.print("ticks");
            config.m_bounds.x0 = 0;
            config.m_bounds.x1 = static_cast<short>(display.get_max_column());
            config.m_bounds.y0 = static_cast<short>(display.get_max_row() / 5 - 1);
            config.m_bounds.y1 = static_cast<short>(display.get_max_row() * 4 / 5 + 1);
            config.m_x_axis_minimum = 0.0f;
            config.m_x_axis_maximum = 60.0f;
            config.m_y_axis_minimum = 0.0f;
            config.m_x_axis_grid_spacing = 15.0f;
            config.m_y_axis_grid_spacing = config.m_y_axis_maximum / 4.0f;
            config.m_columns.set_all();
            config.m_legend_position = 3;
            config.m_legend_column_count = 2;

            c_megalogamengine_profiling_info_iterator iterator;
            config.m_iterator = &iterator;
            render_debug_graph(&config);
        }
    }
}

c_megalogamengine_profiling_info_iterator::c_megalogamengine_profiling_info_iterator(void)
{
}

megalogamengine_log_trigger_execution::megalogamengine_log_trigger_execution(long trigger_index)
    : m_trigger_index(trigger_index)
{
}

megalogamengine_log_trigger_execution::~megalogamengine_log_trigger_execution(void)
{
    float elapsed_time_ms = total_elapsed_time_in_seconds() * 1000.0f;
    s_trigger_profiling_info * trigger_info = &g_profiling_state.m_frames[g_profiling_state.m_current_frame_index].m_triggers[m_trigger_index];
    trigger_info->m_execution_count++;
    trigger_info->m_time_elapsed_ms += elapsed_time_ms;
    g_profiling_state.m_max_execution_count = int_max(g_profiling_state.m_max_execution_count, trigger_info->m_execution_count);
    g_profiling_state.m_max_time_elapsed_ms = real_max(g_profiling_state.m_max_time_elapsed_ms, trigger_info->m_time_elapsed_ms);
}

void c_megalogamengine_profiling_info_iterator::begin_all_series(void)
{
    m_current_trigger_index = -1;
    m_current_frame_index = 0;
}

bool c_megalogamengine_profiling_info_iterator::next_series(c_static_string<256> * out_name)
{
    bool result = false;
    m_current_trigger_index++;
    m_current_frame_index = 0;
    if (m_current_trigger_index < get_custom_game_engine_definition()->m_triggers.count())
    {
        result = true;
        out_name->print("%d", m_current_trigger_index);
    }
    return result;
}

bool c_megalogamengine_profiling_info_iterator::next_data_point_in_series(real_point2d * out_point)
{
    bool result = false;
    if (m_current_frame_index < k_megalogamengine_profiling_frame_count)
    {
        long frame_index = (g_profiling_state.m_current_frame_index + m_current_frame_index) % k_megalogamengine_profiling_frame_count;
        s_trigger_profiling_info * info = &g_profiling_state.m_frames[frame_index].m_triggers[m_current_trigger_index];
        out_point->x = static_cast<float>(m_current_frame_index);
        if (megalo_profiling_mode == 2)
        {
            out_point->y = static_cast<float>(info->m_execution_count);
        }
        else
        {
            out_point->y = info->m_time_elapsed_ms;
        }
        result = true;
    }
    m_current_frame_index++;
    return result;
}

/* ---------- private code */
