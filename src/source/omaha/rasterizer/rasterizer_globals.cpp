/* ---------- headers */

#include <math.h>
#include <string.h>

#include "omaha\rasterizer\rasterizer_globals.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\text\font_cache.h"
#include "omaha\cseries\cseries.h"
#include "omaha\main\main_time.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"

/* ---------- constants */

long const k_default_render_resolution_x = 1152;
long const k_default_render_resolution_y = 720;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long g_rasterizer_window_stack_top = NONE;
float global_z_near = 0.0078125f;
float global_z_far = 10240.0f;
s_rasterizer_render_globals c_rasterizer::render_globals =
{
    1152,
    720,
    { 0 },
    512,
};

bool display_lag_times;
s_rasterizer_globals rasterizer_globals;
s_rasterizer_timing_globals g_rasterizer_timing_globals;

/* ---------- public code */

void rasterizer_globals_initialize(void)
{
    memset(&rasterizer_globals, 0, sizeof(rasterizer_globals));
    rasterizer_globals.vblank_index.set(0);

    memset(&g_rasterizer_timing_globals, 0, sizeof(g_rasterizer_timing_globals));
    g_rasterizer_timing_globals.published_time_set_queue.initialize();
    g_rasterizer_timing_globals.pending_time_set_queue.initialize();
    g_rasterizer_timing_globals.pending_time_set_count.set(0);

    rasterizer_set_presentation_interval(c_rasterizer::_presentation_interval_immediate);
    rasterizer_globals.initialized = true;
    c_rasterizer::rasterizer_set_vblank_callback(rasterizer_vblank_callback);
}

void rasterizer_globals_vblank_callback(unsigned long swap_index)
{
    long vblanks_since_flip = 0;
    unsigned long last_swap = static_cast<unsigned long>(rasterizer_globals.most_recent_swap_index.set(static_cast<long>(swap_index)));
    rasterizer_globals.vblank_index.increment();
    synchronization_event_set_internal(g_omaha_events[_synchronization_event_main_time_update_vblank]);
    synchronization_event_set_internal(g_omaha_events[_synchronization_event_main_time_throttle_vblank]);

    if (swap_index != last_swap)
    {
        vblanks_since_flip = static_cast<long>(rasterizer_globals.vblank_index - rasterizer_globals.flip_vblank_index);
        rasterizer_globals.flip_vblank_index = rasterizer_globals.vblank_index;
        profiler_notify_pulse(_profiler_pulse_vblank);

        bool keep_reading = true;
        while (keep_reading)
        {
            s_rasterizer_timing_fifo_event * pending_event = g_rasterizer_timing_globals.pending_time_set_queue.get_next_readable_event();
            if (pending_event != NULL)
            {
                if (pending_event->data.swap_index < static_cast<__int64>(swap_index))
                {
                    keep_reading = true;
                }
                else
                {
                    keep_reading = false;
                    pending_event->data.present_end_time = system_milliseconds();
                    pending_event->data.swap_vblank_overrun = static_cast<long>(rasterizer_globals.vblank_index - pending_event->data.target_vblank_index);

                    s_rasterizer_timing_event * published_event = g_rasterizer_timing_globals.published_time_set_queue.try_to_allocate_event();
                    if (published_event != NULL)
                    {
                        published_event->data = pending_event->data;
                        g_rasterizer_timing_globals.published_time_set_queue.queue_event(published_event);
                    }
                }
                g_rasterizer_timing_globals.pending_time_set_queue.queue_writable_event(pending_event);
                g_rasterizer_timing_globals.pending_time_set_count.decrement();
            }
            else
            {
                keep_reading = false;
            }
        }
    }

    if (vblanks_since_flip > 0)
    {
        rasterizer_globals.most_recent_delta.set(vblanks_since_flip);
        rasterizer_globals.flip_deltas[rasterizer_globals.next_flip_delta_index] = vblanks_since_flip;
        rasterizer_globals.next_flip_delta_index = (rasterizer_globals.next_flip_delta_index + 1) % static_cast<long>(NUMBEROF(rasterizer_globals.flip_deltas));
    }
}

float rasterizer_get_most_recent_delta(void)
{
    return static_cast<float>(rasterizer_globals.most_recent_delta.peek());
}

unsigned long rasterizer_get_most_recent_swap_index(void)
{
    return static_cast<unsigned long>(rasterizer_globals.most_recent_swap_index.peek());
}

long rasterizer_get_most_recent_input_adjustment_milliseconds(void)
{
    return rasterizer_globals.most_recent_input_adjustment_milliseconds.peek();
}

long rasterizer_get_most_recent_total_input_lag_milliseconds(void)
{
    return rasterizer_globals.most_recent_total_input_lag_milliseconds.peek();
}

long rasterizer_get_most_recent_camera_input_lag_milliseconds(void)
{
    return rasterizer_globals.most_recent_camera_input_lag_milliseconds.peek();
}

float rasterizer_get_average_frame_delta(void)
{
    float total_delta = 0.0f;
    float delta_count = 0.0f;
    long current_index = rasterizer_globals.next_flip_delta_index;
    short delta_index = static_cast<short>((current_index + static_cast<long>(NUMBEROF(rasterizer_globals.flip_deltas)) - 1) % static_cast<long>(NUMBEROF(rasterizer_globals.flip_deltas)));
    while (delta_index != current_index)
    {
        total_delta += static_cast<float>(rasterizer_globals.flip_deltas[delta_index]);
        delta_count += 1.0f;
        delta_index = static_cast<short>((delta_index + static_cast<long>(NUMBEROF(rasterizer_globals.flip_deltas)) - 1) % static_cast<long>(NUMBEROF(rasterizer_globals.flip_deltas)));
    }
    if (delta_count > 0.5f)
    {
        total_delta /= delta_count;
    }
    return total_delta;
}

void rasterizer_render_debug_frame_deltas(void)
{
    c_rasterizer_draw_string draw_string;
    c_font_cache_mt_safe font_cache;
    short_rectangle2d bounds;
    short index;

    c_rasterizer::get_fullscreen_render_pixel_bounds(&bounds);
    bounds.x1 -= 50;
    bounds.y1 -= 50;
    bounds.x0 = bounds.x1 - 50;
    bounds.y0 = bounds.y1 - 75;

    index = static_cast<short>((rasterizer_globals.next_flip_delta_index + static_cast<long>(NUMBEROF(rasterizer_globals.flip_deltas)) - 1) % static_cast<long>(NUMBEROF(rasterizer_globals.flip_deltas)));
    while (index != rasterizer_globals.next_flip_delta_index)
    {
        char str[4];

        bounds.y0 -= 20;
        bounds.y1 -= 20;

        csnzprintf(str, NUMBEROF(str), "%d", rasterizer_globals.flip_deltas[index]);
        draw_string.set_justification(_text_justification_right);
        draw_string.set_color(rasterizer_globals.flip_deltas[index] <= 2 ? global_real_argb_green : global_real_argb_red);
        draw_string.set_bounds(&bounds);
        draw_string.draw(&font_cache, str);

        index = static_cast<short>((index + static_cast<long>(NUMBEROF(rasterizer_globals.flip_deltas)) - 1) % static_cast<long>(NUMBEROF(rasterizer_globals.flip_deltas)));
    }
}

__int64 rasterizer_get_vblank_index(void)
{
    return rasterizer_globals.vblank_index.peek();
}

void rasterizer_get_z_planes(float * z_near, float * z_far)
{
    assert_decomp(z_near && z_far, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_globals.cpp", 358);

    *z_near = global_z_near;
    *z_far = global_z_far;
}

void rasterizer_reset_global_z_planes(void)
{
    global_z_near = 0.0078125f;
    global_z_far = 10240.0f;
}

bool rasterizer_screenshot_in_progress(void)
{
    return false;
}

bool rasterizer_multiple_page_screenshot_in_progress(void)
{
    return false;
}

float rasterizer_screenshot_mipmap_lod_bias(void)
{
    float result;
    if (rasterizer_screenshot_in_progress())
    {
        result = screenshot_mipmap_lod_bias();
    }
    else
    {
        result = 0.0f;
    }
    return result;
}

double rasterizer_time_get(void)
{
    return 0.0;
}

float rasterizer_time_get_cyclic(float phase, float period)
{
    float cycle = static_cast<float>(rasterizer_time_get());
    if (period > 0.0f)
    {
        double periods = (static_cast<double>(cycle) + static_cast<double>(phase)) / static_cast<double>(period);
        cycle = static_cast<float>(fmod(periods, 1.0));
    }
    assert_decomp(cycle>=0.0f && cycle<=1.0f, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_globals.cpp", 425);
    return cycle;
}

long rasterizer_presentation_interval_to_d3d(long interval)
{
    switch (interval)
    {
    default:
        interval = 0;
        break;
    case c_rasterizer::_presentation_interval_one:
        interval = 1;
        break;
    case c_rasterizer::_presentation_interval_two:
        interval = 2;
        break;
    case c_rasterizer::_presentation_interval_three:
        interval = 4;
        break;
    case c_rasterizer::_presentation_interval_four:
        interval = 8;
        break;
    case c_rasterizer::_presentation_interval_immediate:
        interval = 0x80000000;
        break;
    }
    return interval;
}

void rasterizer_set_presentation_interval(long interval)
{
    rasterizer_globals.presentation_interval = interval;
}

long rasterizer_get_presentation_interval(void)
{
    return rasterizer_globals.presentation_interval;
}

long rasterizer_get_d3d_presentation_interval(void)
{
    return rasterizer_presentation_interval_to_d3d(rasterizer_globals.presentation_interval);
}

long rasterizer_get_vblank_interval(void)
{
    long result;
    switch (rasterizer_globals.presentation_interval)
    {
    case c_rasterizer::_presentation_interval_default:
        result = 1;
        break;
    case c_rasterizer::_presentation_interval_one:
    case c_rasterizer::_presentation_interval_two:
    case c_rasterizer::_presentation_interval_three:
    case c_rasterizer::_presentation_interval_four:
        result = rasterizer_globals.presentation_interval;
        break;
    case c_rasterizer::_presentation_interval_immediate:
        result = 0;
        break;
    }
    return result;
}

void rasterizer_lag_timing_mark_render_start(void)
{
    g_rasterizer_timing_globals.next_time_set.input_collection_time = main_time_get_input_collection_time();
    g_rasterizer_timing_globals.next_time_set.input_adjustment_time = main_time_get_input_collection_time();
    g_rasterizer_timing_globals.next_time_set.publishing_start_time = main_time_get_publishing_start_time();
    g_rasterizer_timing_globals.next_time_set.publishing_end_time = main_time_get_publishing_end_time();
    g_rasterizer_timing_globals.next_time_set.render_start_time = system_milliseconds();
}

void rasterizer_lag_timing_mark_input_adjustment(__int64 adjustment_time)
{
    g_rasterizer_timing_globals.next_time_set.input_adjustment_time = adjustment_time;
}

void rasterizer_lag_timing_mark_render_end(void)
{
    g_rasterizer_timing_globals.next_time_set.render_end_time = system_milliseconds();
}

void rasterizer_lag_timing_mark_render_present(__int64 target_display_vblank)
{
    g_rasterizer_timing_globals.next_time_set.target_vblank_index = target_display_vblank;
    g_rasterizer_timing_globals.next_time_set.throttle_vblank_overrun = static_cast<long>(rasterizer_get_vblank_index() - target_display_vblank);
    g_rasterizer_timing_globals.next_time_set.present_start_time = system_milliseconds();
    g_rasterizer_timing_globals.next_time_set.swap_index = c_rasterizer::get_last_enqueued_swap_index() + 1;

    s_rasterizer_timing_fifo_event * pending_event = g_rasterizer_timing_globals.pending_time_set_queue.get_next_writable_event();
    if (pending_event != NULL)
    {
        pending_event->data = g_rasterizer_timing_globals.next_time_set;
        g_rasterizer_timing_globals.pending_time_set_queue.queue_readable_event(pending_event);
        g_rasterizer_timing_globals.pending_time_set_count.increment();
    }

    long total_input_lag = static_cast<long>(g_rasterizer_timing_globals.published_time_set.present_end_time - g_rasterizer_timing_globals.published_time_set.input_collection_time);
    long camera_input_lag = static_cast<long>(g_rasterizer_timing_globals.published_time_set.present_end_time - g_rasterizer_timing_globals.published_time_set.input_adjustment_time);

    PIXAddNamedCounter(static_cast<float>(total_input_lag), "halo_input_lag");
    PIXAddNamedCounter(static_cast<float>(camera_input_lag), "halo_camera_lag");

    rasterizer_globals.most_recent_input_adjustment_milliseconds.set(static_cast<long>(g_rasterizer_timing_globals.published_time_set.input_collection_time - g_rasterizer_timing_globals.published_time_set.input_adjustment_time));
    rasterizer_globals.most_recent_camera_input_lag_milliseconds.set(camera_input_lag);
    rasterizer_globals.most_recent_total_input_lag_milliseconds.set(total_input_lag);
}

long rasterizer_lag_timing_get_gamestate_delay(void)
{
    return static_cast<long>(g_rasterizer_timing_globals.next_time_set.render_start_time - g_rasterizer_timing_globals.next_time_set.publishing_end_time);
}

void rasterizer_lag_timing_render_debug(void)
{
    if (display_lag_times)
    {
        char str[1024];
        c_rasterizer_draw_string draw_string;
        static short const tab_stops[] = { 250, 350, 450, 550 };
        short_rectangle2d bounds;
        c_font_cache_mt_safe font_cache;

        str[0] = 0;
        c_rasterizer::get_fullscreen_render_pixel_bounds(&bounds);

        csnzprintf(str, NUMBEROF(str), " [STAGE]|t[LAG]|t[DURATION]|t[OVERRUN]|n update|t%d|t%d|n publish|t%d|t%d|n delay|t%d|t%d|n render|t%d|t%d|n throttle|t%d|t%d|t%d|n swap|t%d|t%d|t%d|n adjusted|t%d|t%d|n",
            g_rasterizer_timing_globals.published_time_set.publishing_start_time - g_rasterizer_timing_globals.published_time_set.input_collection_time,
            g_rasterizer_timing_globals.published_time_set.publishing_start_time - g_rasterizer_timing_globals.published_time_set.input_collection_time,
            g_rasterizer_timing_globals.published_time_set.publishing_end_time - g_rasterizer_timing_globals.published_time_set.input_collection_time,
            g_rasterizer_timing_globals.published_time_set.publishing_end_time - g_rasterizer_timing_globals.published_time_set.publishing_start_time,
            g_rasterizer_timing_globals.published_time_set.render_start_time - g_rasterizer_timing_globals.published_time_set.input_collection_time,
            g_rasterizer_timing_globals.published_time_set.render_start_time - g_rasterizer_timing_globals.published_time_set.publishing_end_time,
            g_rasterizer_timing_globals.published_time_set.render_end_time - g_rasterizer_timing_globals.published_time_set.input_collection_time,
            g_rasterizer_timing_globals.published_time_set.render_end_time - g_rasterizer_timing_globals.published_time_set.render_start_time,
            g_rasterizer_timing_globals.published_time_set.present_start_time - g_rasterizer_timing_globals.published_time_set.input_collection_time,
            g_rasterizer_timing_globals.published_time_set.present_start_time - g_rasterizer_timing_globals.published_time_set.render_end_time,
            g_rasterizer_timing_globals.published_time_set.throttle_vblank_overrun,
            g_rasterizer_timing_globals.published_time_set.present_end_time - g_rasterizer_timing_globals.published_time_set.input_collection_time,
            g_rasterizer_timing_globals.published_time_set.present_end_time - g_rasterizer_timing_globals.published_time_set.present_start_time,
            g_rasterizer_timing_globals.published_time_set.swap_vblank_overrun,
            g_rasterizer_timing_globals.published_time_set.present_end_time - g_rasterizer_timing_globals.published_time_set.input_adjustment_time,
            g_rasterizer_timing_globals.published_time_set.input_collection_time - g_rasterizer_timing_globals.published_time_set.input_adjustment_time);

        csnzappendf(str, NUMBEROF(str), " D3DPQ: %d|n", c_rasterizer::get_enqueued_swap_count());
        csnzappendf(str, NUMBEROF(str), " TSQ: %d", g_rasterizer_timing_globals.pending_time_set_count.peek());

        bounds.x0 += 150.0f * draw_string.get_final_adjusted_scale();
        bounds.y0 += 150.0f * draw_string.get_final_adjusted_scale();

        draw_string.set_tab_stops(tab_stops, NUMBEROF(tab_stops));
        draw_string.set_color(global_real_argb_green);
        draw_string.set_font(_full_screen_hud_message_font);
        draw_string.set_bounds(&bounds);
        draw_string.draw(&font_cache, str);
        draw_string.set_tab_stops(tab_stops, 0);
    }
}

void rasterizer_export_published_time_stats(void)
{
    s_rasterizer_timing_event * new_timing_data = g_rasterizer_timing_globals.published_time_set_queue.acquire_event_chain(_event_queue_chain_order_fifo);
    if (new_timing_data != NULL)
    {
        __int64 worst_time = 0;
        s_rasterizer_timing_data output_timing_data;
        while (new_timing_data != NULL)
        {
            __int64 new_lag_time = new_timing_data->data.present_end_time - new_timing_data->data.input_collection_time;
            if (new_lag_time > worst_time)
            {
                worst_time = new_lag_time;
                output_timing_data = new_timing_data->data;
            }
            new_timing_data = g_rasterizer_timing_globals.published_time_set_queue.release_chain_top_event(new_timing_data);
        }

        g_rasterizer_timing_globals.published_time_set = output_timing_data;
        long total_lag = static_cast<long>(g_rasterizer_timing_globals.published_time_set.present_end_time - g_rasterizer_timing_globals.published_time_set.input_collection_time);
        long camera_lag = static_cast<long>(g_rasterizer_timing_globals.published_time_set.present_end_time - g_rasterizer_timing_globals.published_time_set.input_adjustment_time);

        profiler_export_io_message(
            "plag, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d",
            saved_film_manager_get_current_tick_estimate(),
            total_lag,
            g_rasterizer_timing_globals.published_time_set.publishing_start_time - g_rasterizer_timing_globals.published_time_set.input_collection_time,
            g_rasterizer_timing_globals.published_time_set.publishing_end_time - g_rasterizer_timing_globals.published_time_set.publishing_start_time,
            g_rasterizer_timing_globals.published_time_set.render_start_time - g_rasterizer_timing_globals.published_time_set.publishing_end_time,
            g_rasterizer_timing_globals.published_time_set.render_end_time - g_rasterizer_timing_globals.published_time_set.render_start_time,
            g_rasterizer_timing_globals.published_time_set.present_start_time - g_rasterizer_timing_globals.published_time_set.render_end_time,
            g_rasterizer_timing_globals.published_time_set.throttle_vblank_overrun,
            g_rasterizer_timing_globals.published_time_set.present_end_time - g_rasterizer_timing_globals.published_time_set.present_start_time,
            g_rasterizer_timing_globals.published_time_set.swap_vblank_overrun,
            g_rasterizer_timing_globals.published_time_set.input_collection_time - g_rasterizer_timing_globals.published_time_set.input_adjustment_time,
            camera_lag);
    }
}

long saved_film_manager_get_current_tick_estimate(void)
{
    return 0;
}

/* ---------- private code */
