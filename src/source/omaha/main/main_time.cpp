/* ---------- headers */

#include "omaha\main\main_time.h"
#include "baselib\synchronized_value_windows.h"
#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\game_time.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\main\screenshot_movie.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\multithreading\threads.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_globals.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\render\render_debug_auto_graph.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\text\font_cache.h"

#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\main\\main_time.cpp"

enum e_render_thread_mode
{
    _render_thread_mode_single = 0,
    _render_thread_mode_multi = 1
};

extern e_render_thread_mode render_thread_get_mode(void);
extern void publish_waiting_gamestate(void);
extern bool game_in_progress(void);
extern void rasterizer_globals_initialize(void);

/* ---------- definitions */

struct s_main_time_globals
{
    long game_time; // 0x00
    __int64 last_milliseconds; // 0x08
    __int64 last_vblank_index; // 0x10
    __int64 current_vblank_index; // 0x18
    __int64 target_display_vblank_index; // 0x20
    __int64 input_collection_time; // 0x28
    __int64 publishing_start_time; // 0x30
    __int64 publishing_end_time; // 0x38
}; // 0x40

struct s_frame_rate_data
{
    long start_film_tick; // 0x00
    long min_framerate; // 0x04
    long max_framerate; // 0x08
    unsigned long total_framerate; // 0x0C
    unsigned long sample_count; // 0x10
}; // 0x14

struct s_throttle_debug_data
{
    long frame_count; // 0x00
    long pad_04;
    __int64 last_milliseconds; // 0x08
    __int64 frame_delta_ms; // 0x10
    __int64 target_vblank_index; // 0x18
    __int64 start_vblank_index; // 0x20
    __int64 end_vblank_index; // 0x28
    unsigned long start_swap_index; // 0x30
    unsigned long target_swap_index; // 0x34
    unsigned long end_swap_index; // 0x38
};

/* ---------- prototypes */

void main_time_globals_post_copy_update(void * address);
void __tls_set_g_main_time_globals_allocator(void * address);

/* ---------- globals */

bool g_debug_main_time_throttle_when_matching_remote_time = false;
bool g_wait_for_previous_frame_swap = false;
float g_force_main_time_update_seconds_elapsed = -1.0f;

static s_frame_rate_data g_frame_rate_data;
static float last_framerate_time;
static s_throttle_debug_data g_throttle_debug_data;
static unsigned long g_previous_swap_index;
static bool g_game_time_matching_remote_time;
static bool debug_frame_rate;
bool display_framerate;
static bool display_pulse_rates;
static bool display_throttle_rates;
static bool display_frame_deltas;
bool debug_disable_frame_rate_throttle;
static bool debug_frame_rate_based_on_system_time;
static bool debug_frame_rate_stabilization;
static bool enable_time_profiling;
static bool g_serialize_update_and_render;

static t_restricted_allocation_manager<
    k_game_state_shared_region,
    NULL,
    main_time_globals_post_copy_update,
    __tls_set_g_main_time_globals_allocator> g_main_time_globals_allocator;

static c_synchronized_int32 g_last_render_frame_time_ms;
static c_synchronized_int32 g_last_framerate;

__declspec(thread) s_main_time_globals * g_main_time_globals;

/* ---------- public code */

void main_time_globals_post_copy_update(void * address)
{
    s_main_time_globals * globals = static_cast<s_main_time_globals *>(address);
    globals->publishing_end_time = system_milliseconds();
}

void __tls_set_g_main_time_globals_allocator(void * address)
{
    g_main_time_globals = static_cast<s_main_time_globals *>(address);
}

void main_time_initialize(void)
{
    g_main_time_globals = static_cast<s_main_time_globals *>(
        g_main_time_globals_allocator.reserve_memory("main_timing", "globals", sizeof(s_main_time_globals), 0));
    g_main_time_globals->last_milliseconds = system_milliseconds();
    g_main_time_globals->last_vblank_index = 0;
    g_main_time_globals->current_vblank_index = 0;
    g_main_time_globals->target_display_vblank_index = 0;
    g_main_time_globals->input_collection_time = 0;
    rasterizer_globals_initialize();
    main_time_reset_framerate_datamining();
}

void main_time_reset(void)
{
    __int64 vblank_index = rasterizer_get_vblank_index();
    g_main_time_globals->last_vblank_index = vblank_index;
    g_main_time_globals->current_vblank_index = vblank_index;
    g_main_time_globals->target_display_vblank_index = vblank_index;
    g_main_time_globals->input_collection_time = main_time_get_absolute_milliseconds();
}

void main_time_restore(long game_state_proc_flags)
{
    main_time_reset();
    profiler_notify_game_time_advance();
}

float main_time_update(void)
{
    __int64 current_milliseconds = main_time_get_absolute_milliseconds();
    __int64 target_vblank = rasterizer_get_vblank_index();
    __int64 vblank_index = target_vblank;
    long game_time = game_in_progress() ? game_time_get() : 0;
    float frame_end;
    __int64 target_display_vblank_index = vblank_index;
    bool last_vblank = true;

    if (debug_frame_rate_based_on_system_time)
    {
        last_vblank = false;
    }

    g_game_time_matching_remote_time = game_time_matching_remote_time();

    if (last_vblank)
    {
        static unsigned short profiler_index = profiler_get_index("time", "vsync", static_cast<e_mt_color>(2));
        c_mtp_profiler_context minimum_vblank_index(profiler_index);

        __int64 profiler_context = g_main_time_globals->last_vblank_index + 2 - 1;
        __int64 last_waited_vblank_index = vblank_index;
        while (main_time_is_throttled() && vblank_index < profiler_context)
        {
            publish_waiting_gamestate();
            synchronization_event_wait_internal(g_omaha_events[_synchronization_event_main_time_update_vblank]);
            last_waited_vblank_index = vblank_index;
            vblank_index = rasterizer_get_vblank_index();
        }

        if (last_waited_vblank_index < vblank_index)
        {
            mt_profiler_internal::set_vsync_point();
        }

        target_display_vblank_index = vblank_index;
        if (render_thread_get_mode() != _render_thread_mode_single)
        {
            target_display_vblank_index += 4;
        }
        else
        {
            target_display_vblank_index += 2;
        }

        frame_end = static_cast<float>(vblank_index - g_main_time_globals->last_vblank_index)
            / static_cast<float>(main_time_get_vblank_rate());
    }
    else
    {
        float elapsed_ms = game_tick_length() * 1000.0f * 0.5f;
        long target_frame_ms = static_cast<long>(current_milliseconds - g_main_time_globals->last_milliseconds);

        if (main_time_is_throttled() && elapsed_ms > static_cast<float>(target_frame_ms))
        {
            static long profile_definition_index = profiler_add_new_definition(
                "main_time_update_sleep",
                0,
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                288);
            c_profile_instance profile_instance(profile_definition_index);
            if (g_profiler_collection_enabled)
            {
                profile_instance.begin();
            }

            long sleep_ms = static_cast<long>(
                (elapsed_ms - static_cast<float>(target_frame_ms)) < 33.0f
                    ? (elapsed_ms - static_cast<float>(target_frame_ms))
                    : 33.0f);
            Sleep(sleep_ms);
        }

        current_milliseconds = main_time_get_absolute_milliseconds();
        frame_end = static_cast<float>(current_milliseconds - g_main_time_globals->last_milliseconds) / 1000.0f;
    }

    if (g_serialize_update_and_render || thread_is_being_traced(static_cast<e_registered_threads>(2)))
    {
        while (render_thread_get_mode() != _render_thread_mode_single
            && !thread_has_crashed(static_cast<e_registered_threads>(2))
            && !restricted_region_wait_for_new_write_mirror(k_game_state_shared_region, 33))
        {
            switch_to_thread();
        }
    }

    if (movie_recording())
    {
        frame_end = movie_recording_timestep();
    }

    frame_end = ((frame_end > 0.0f ? frame_end : 0.0f) < 10.0f)
        ? (frame_end > 0.0f ? frame_end : 0.0f)
        : 10.0f;

    if (g_force_main_time_update_seconds_elapsed >= 0.0f)
    {
        frame_end = g_force_main_time_update_seconds_elapsed;
    }

    last_framerate_time = frame_end;
    g_main_time_globals->game_time = game_time;
    g_main_time_globals->last_milliseconds = current_milliseconds;
    g_main_time_globals->last_vblank_index = vblank_index;
    g_main_time_globals->target_display_vblank_index = target_display_vblank_index;
    g_main_time_globals->current_vblank_index = target_vblank;

    render_debug_auto_graph("render_frame_time_ms", static_cast<float>(g_last_render_frame_time_ms.peek()), _auto_graph_domain_1);
    render_debug_auto_graph("framerate", static_cast<float>(g_last_framerate.peek()), _auto_graph_domain_1);

    return frame_end;
}

__int64 main_time_get_absolute(void)
{
    return g_main_time_globals->last_vblank_index;
}

long main_time_get_absolute_rate(void)
{
    return main_time_get_vblank_rate();
}

long main_time_get_vblank_rate(void)
{
    long vblank_rate = static_cast<long>(c_rasterizer::get_vblank_rate() + 0.5f);
    if (vblank_rate <= 0)
    {
        vblank_rate = 60;
    }
    return vblank_rate;
}

long main_time_get_native_tick_rate(void)
{
    return main_time_get_vblank_rate() / 2;
}

__int64 main_time_get_absolute_milliseconds(void)
{
    __int64 milliseconds = system_milliseconds();
    milliseconds |= g_main_time_globals->last_milliseconds & 0xFFFFFFFF00000000LL;
    if (milliseconds < g_main_time_globals->last_milliseconds)
    {
        milliseconds += 0x100000000LL;
    }
    vassert_tag_debug_untracked_jul_11_2011(432, milliseconds >= g_main_time_globals->last_milliseconds, "milliseconds>=g_main_time_globals->last_milliseconds");
    return milliseconds;
}

void main_time_throttle(__int64 target_vblank_index)
{
    static long profile_definition_index = profiler_add_new_definition(
        "throttle",
        5,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        481);
    c_profile_instance profile_instance(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    bool should_throttle = true;
    if (debug_frame_rate_based_on_system_time)
    {
        should_throttle = false;
    }

    if (should_throttle)
    {
        __int64 adjusted_target = target_vblank_index != 0 ? (target_vblank_index - 2) : 0;
        g_throttle_debug_data.target_vblank_index = adjusted_target;
        g_throttle_debug_data.start_vblank_index = rasterizer_get_vblank_index();
        g_throttle_debug_data.start_swap_index = rasterizer_get_most_recent_swap_index();
        g_throttle_debug_data.target_swap_index = g_previous_swap_index;

        if (main_time_is_throttled())
        {
            volatile __int64 current_vblank_index = rasterizer_get_vblank_index();
            {
                c_busy_wait_timer busy_wait_timer(g_omaha_busy_waits[static_cast<e_synchronization_busy_waits>(1)]);

                if (g_wait_for_previous_frame_swap)
                {
                    while (g_previous_swap_index > 0 && rasterizer_get_most_recent_swap_index() == g_previous_swap_index)
                    {
                        synchronization_event_wait_internal(g_omaha_events[_synchronization_event_main_time_throttle_vblank]);
                        current_vblank_index = rasterizer_get_vblank_index();
                    }
                }
                else
                {
                    while (g_previous_swap_index > 0 && current_vblank_index == g_previous_swap_index)
                    {
                        synchronization_event_wait_internal(g_omaha_events[_synchronization_event_main_time_throttle_vblank]);
                        current_vblank_index = rasterizer_get_vblank_index();
                    }
                }
            }

            g_previous_swap_index = rasterizer_get_most_recent_swap_index();

            if (adjusted_target > 0)
            {
                __int64 const max_wait_vblanks = 8;
                if (adjusted_target - current_vblank_index <= max_wait_vblanks)
                {
                    while (current_vblank_index < adjusted_target)
                    {
                        synchronization_event_wait_internal(g_omaha_events[_synchronization_event_main_time_throttle_vblank]);
                        current_vblank_index = rasterizer_get_vblank_index();
                    }
                }
            }
        }

        PIXAddNamedCounter(profiler_estimate_pulse_rate(static_cast<e_profiler_pulse_types>(0)), "halo_update_thread");
        PIXAddNamedCounter(profiler_estimate_pulse_rate(static_cast<e_profiler_pulse_types>(1)), "halo_game_tick");
        PIXAddNamedCounter(profiler_estimate_pulse_rate(static_cast<e_profiler_pulse_types>(2)), "halo_render_thread");
        PIXAddNamedCounter(profiler_estimate_pulse_rate(static_cast<e_profiler_pulse_types>(3)), "halo_frame_rate");

        g_throttle_debug_data.end_vblank_index = rasterizer_get_vblank_index();
        g_throttle_debug_data.end_swap_index = rasterizer_get_most_recent_swap_index();
        g_throttle_debug_data.frame_count++;

        __int64 now_ms = system_milliseconds();
        g_throttle_debug_data.frame_delta_ms = now_ms - g_throttle_debug_data.last_milliseconds;
        g_throttle_debug_data.last_milliseconds = now_ms;
    }

    main_time_update_framerate_datamining();
    rasterizer_lag_timing_mark_render_present(target_vblank_index);
}

bool main_time_running_at_infinite_framerate(void)
{
    bool result = false;
    if (!game_in_progress())
    {
        result = true;
    }
    if (debug_disable_frame_rate_throttle)
    {
        result = true;
    }
    return result;
}

bool main_time_is_throttled(void)
{
    bool result = true;
    if (main_time_running_at_infinite_framerate())
    {
        result = false;
    }
    else if (g_game_time_matching_remote_time)
    {
        result = g_debug_main_time_throttle_when_matching_remote_time;
    }
    return result;
}

void main_time_frame_rate_display(void)
{
    c_rasterizer_draw_string standard_draw_string;
    c_rasterizer_draw_string pulse_draw_string;
    c_font_cache_mt_safe font_cache;

    standard_draw_string.set_font(static_cast<e_font_id>(0));
    long text_height = standard_draw_string.get_line_height();

    pulse_draw_string.set_font(static_cast<e_font_id>(6));
    long small_height = pulse_draw_string.get_line_height();

    long cur_fps = main_time_get_current_frame_rate();
    g_last_framerate.set(cur_fps);

    if (display_framerate)
    {
        float average_framerate = main_time_compute_frame_rate_average();
        char buffer[64];
        csnzprintf(
            buffer,
            sizeof(buffer),
            "[%2.1f] %d|n%s|n",
            average_framerate,
            cur_fps,
            render_thread_get_mode() != _render_thread_mode_single
                ? "multi thread"
                : "single thread");
        if (g_serialize_update_and_render)
        {
            csnzappendf(buffer, sizeof(buffer), "serialized");
        }

        pulse_draw_string.set_color(
            static_cast<float>(cur_fps + 1) >= static_cast<float>(main_time_get_native_tick_rate())
                ? global_real_argb_green
                : global_real_argb_red);

        short_rectangle2d bounds;
        interface_get_current_display_settings(NULL, NULL, NULL, &bounds);
        bounds.x0 = static_cast<short>(bounds.x1 - 120.0f * pulse_draw_string.get_final_adjusted_scale());
        bounds.y0 = static_cast<short>(bounds.y1 - 2 * small_height);
        pulse_draw_string.set_bounds(&bounds);
        pulse_draw_string.draw(&font_cache, buffer);
    }

    {
        long render_frame_time_ms = static_cast<long>(main_time_get_absolute_milliseconds() - g_main_time_globals->last_milliseconds);
        g_last_render_frame_time_ms.set(render_frame_time_ms);
    }

    if (display_pulse_rates)
    {
        char buffer[256];
        buffer[0] = '\0';
        short_rectangle2d bounds;
        interface_get_current_display_settings(NULL, NULL, NULL, &bounds);
        rasterizer_profile_set_mode(_rasterizer_profile_mode_overview);
        static float const k_minimum_frame_end = 0.0001f;
        float safe_frame_end = int_max(
            rasterizer_profile_get_element_elapsed_milliseconds(_rasterizer_profile_element_total) * 0.001f,
            k_minimum_frame_end);
        long stall = static_cast<long>(rasterizer_profile_get_block_total_time());
        csnzprintf(
            buffer,
            sizeof(buffer),
            "update[%6.01f] ticks[%6.01f] render[%6.01f] gpu[%6.01f] frames[%6.01f] frame end[% 4d ms] Cpu D3D stall[% 4d ms]",
            profiler_get_pulse_rate(static_cast<e_profiler_pulse_types>(0)),
            profiler_get_pulse_rate(static_cast<e_profiler_pulse_types>(1)),
            profiler_get_pulse_rate(static_cast<e_profiler_pulse_types>(2)),
            1.0f / safe_frame_end,
            profiler_get_pulse_rate(static_cast<e_profiler_pulse_types>(3)),
            g_last_render_frame_time_ms.peek(),
            stall);
        standard_draw_string.set_color(global_real_argb_green);
        bounds.y0 = static_cast<short>(bounds.y1 - 2 * small_height - 2 * text_height);
        standard_draw_string.set_bounds(&bounds);
        standard_draw_string.draw(&font_cache, buffer);
    }

    if (display_throttle_rates)
    {
        char buffer[256];
        buffer[0] = '\0';
        short_rectangle2d bounds;
        interface_get_current_display_settings(NULL, NULL, NULL, &bounds);
        csnzprintf(
            buffer,
            sizeof(buffer),
            "timing: %5d @ %8d(%3d)ms vblanks i%6d/t%6d(%2d)/f%6d(%2d) swaps i%6d/p%6d(%2d)/f%6d(%2d)",
            g_throttle_debug_data.frame_count,
            g_throttle_debug_data.last_milliseconds,
            g_throttle_debug_data.frame_delta_ms,
            g_throttle_debug_data.start_vblank_index,
            g_throttle_debug_data.target_vblank_index,
            g_throttle_debug_data.target_vblank_index - g_throttle_debug_data.start_vblank_index,
            g_throttle_debug_data.end_vblank_index,
            g_throttle_debug_data.end_vblank_index - g_throttle_debug_data.start_vblank_index,
            g_throttle_debug_data.start_swap_index,
            g_throttle_debug_data.target_swap_index,
            g_throttle_debug_data.target_swap_index - g_throttle_debug_data.start_swap_index,
            g_throttle_debug_data.end_swap_index,
            g_throttle_debug_data.end_swap_index - g_throttle_debug_data.start_swap_index);
        standard_draw_string.set_color(global_real_argb_yellow);
        bounds.y0 = static_cast<short>(bounds.y1 - 2 * small_height - text_height);
        standard_draw_string.set_bounds(&bounds);
        standard_draw_string.draw(&font_cache, buffer);
    }

    if (display_frame_deltas)
    {
        rasterizer_render_debug_frame_deltas();
    }

    rasterizer_lag_timing_render_debug();
}

void main_time_frame_rate_debug(void)
{
}

void main_time_mark_input_collection_time(void)
{
    g_main_time_globals->input_collection_time = main_time_get_absolute_milliseconds();
}

void main_time_mark_publishing_start_time(void)
{
    g_main_time_globals->publishing_start_time = main_time_get_absolute_milliseconds();
}

void main_time_mark_publishing_end_time(void)
{
    g_main_time_globals->publishing_end_time = main_time_get_absolute_milliseconds();
}

__int64 main_time_get_input_collection_time(void)
{
    return g_main_time_globals->input_collection_time;
}

__int64 main_time_get_publishing_start_time(void)
{
    return g_main_time_globals->publishing_start_time;
}

__int64 main_time_get_publishing_end_time(void)
{
    return g_main_time_globals->publishing_end_time;
}

long main_time_get_time_since_input_collection(__int64 time)
{
    return static_cast<long>(time - g_main_time_globals->input_collection_time);
}

__int64 main_time_get_target_display_vblank_index(void)
{
    return g_main_time_globals->target_display_vblank_index;
}

long main_time_get_current_frame_rate(void)
{
    long result = 0;
    if (!debug_frame_rate_based_on_system_time)
    {
        float delta = rasterizer_get_most_recent_delta();
        result = static_cast<long>(delta != 0.0f ? (static_cast<float>(main_time_get_vblank_rate()) / delta) : 0.0f);
    }
    return result;
}

float main_time_compute_frame_rate_average(void)
{
    float average_delta = rasterizer_get_average_frame_delta();
    float result = (average_delta > 0.01f)
        ? (static_cast<float>(main_time_get_vblank_rate()) / average_delta)
        : 0.0f;
    return result;
}

void main_time_reset_framerate_datamining(void)
{
    g_frame_rate_data.start_film_tick = saved_film_manager_get_current_tick_estimate();
    g_frame_rate_data.max_framerate = 0;
    g_frame_rate_data.min_framerate = 0;
    g_frame_rate_data.total_framerate = 0;
    g_frame_rate_data.sample_count = 0;
}

void main_time_update_framerate_datamining(void)
{
    long current_frame_rate = main_time_get_current_frame_rate();
    if (g_frame_rate_data.sample_count == 0)
    {
        g_frame_rate_data.max_framerate = current_frame_rate;
        g_frame_rate_data.min_framerate = current_frame_rate;
    }
    else
    {
        g_frame_rate_data.max_framerate = g_frame_rate_data.max_framerate > current_frame_rate ? g_frame_rate_data.max_framerate : current_frame_rate;
        g_frame_rate_data.min_framerate = g_frame_rate_data.min_framerate > current_frame_rate ? g_frame_rate_data.min_framerate : current_frame_rate;
    }

    g_frame_rate_data.total_framerate += current_frame_rate;
    g_frame_rate_data.sample_count++;

    if (g_frame_rate_data.sample_count > 1024)
    {
        float average_frame_rate = static_cast<float>(g_frame_rate_data.total_framerate) / static_cast<float>(g_frame_rate_data.sample_count);
        c_datamine datamine(0, "frame rate", 1, "performance");
        datamine.add_long("starting film tick", g_frame_rate_data.start_film_tick);
        datamine.add_long("ending film tick", saved_film_manager_get_current_tick_estimate());
        datamine.add_long("min", g_frame_rate_data.min_framerate);
        datamine.add_long("max", g_frame_rate_data.max_framerate);
        datamine.add_float("avg", average_frame_rate);
        datamine.commit();
        main_time_reset_framerate_datamining();
    }
}
