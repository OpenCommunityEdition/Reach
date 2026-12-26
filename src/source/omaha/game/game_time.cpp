/* ---------- headers */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\system\system_time.h"
#include "foundation\threadlib\multithreading\datatypes\lockfree_event_queue.h"
#include "omaha\bink\bink_playback.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\main\main.h"
#include "omaha\main\screenshot_movie.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\ring_buffer.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\multithreading\threads.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_statistics.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\render\render.h"
#include "omaha\render\render_debug_auto_graph.h"
#include "omaha\render\simple_font.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_manager.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_time.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void game_time_set_rate_scale_direct(float rate_scale);
static void game_time_statistics_start(void);
static void game_time_statistics_frame(
    float world_dt,
    float game_dt,
    float ticks_desired,
    long ticks_target,
    long ticks_limit,
    long ticks_available,
    long ticks_elapsed,
    float ticks_leftover,
    bool discontinuity);
static void game_time_statistics_stop(void);
static void game_time_update_paused_flags(void);
static void game_time_update_match_network_time(
    float game_ticks_desired,
    long game_ticks_limit,
    long * out_game_ticks_elapsed,
    bool * out_game_time_discontinuity);

/* ---------- globals */

float debug_game_speed = 1.0f;
bool debug_use_omaha_synchronous_game_time_matching = true;
bool debug_game_time_statistics = false;
bool debug_game_time_lock = false;
bool debug_pause_game_active = false;
bool debug_pause_game = false;
bool debug_render_game_time_history = false;
bool debug_gather_game_time_history = false;
bool g_use_halo3_and_atlas_shipping_leftover_ticks_approach = false;
__declspec(thread) game_time_globals_definition * game_time_globals = NULL;
t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_game_time_globals_allocator> g_game_time_globals_allocator;

static s_game_time_statistics game_time_statistics;
static t_static_ring_buffer<s_game_time_record, 60> g_game_time_history;
static t_event_queue<s_game_time_record, 8> g_game_time_recent;
static long g_sync_game_time_frames_since_last_log;
static long g_sync_game_time_discontinuities_since_last_log;
static long g_sync_game_time_vblank_slips_since_last_log;
static bool g_match_world_time_in_cinematics = false;

/* ---------- public code */

void __tls_set_g_game_time_globals_allocator(void * new_address)
{
    game_time_globals = static_cast<game_time_globals_definition *>(new_address);
}

void game_time_initialize(void)
{
    game_time_globals = static_cast<game_time_globals_definition *>(
        g_game_time_globals_allocator.reserve_memory("game time globals", NULL, sizeof(game_time_globals_definition), 0));
    memset(game_time_globals, 0, sizeof(game_time_globals_definition));
    game_time_globals->last_vblank_slip_time = network_time_get();
    game_time_globals->last_bias_reset_time = network_time_get();
    g_game_time_history.clear();
    g_game_time_recent.initialize();
}

unsigned long network_time_get(void)
{
    unsigned long result;
    if (network_time_globals.clock_paused)
    {
        result = network_time_globals.time;
    }
    else
    {
        result = network_time_get_exact();
    }
    return result;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

bool game_time_initialized(void)
{
    return game_time_globals != NULL && game_time_globals->initialized;
}

void game_time_initialize_for_new_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(191, game_time_globals && !game_time_globals->initialized);
    memset(game_time_globals, 0, sizeof(game_time_globals_definition));
    game_time_globals->tick_rate = game_options_get()->game_tick_rate;
    assert_tag_debug_untracked_jul_11_2011(197, game_time_globals->tick_rate>0);
    game_time_globals->tick_length = 1.0f / static_cast<float>(game_time_globals->tick_rate);
    game_time_globals->speed = 1.0f;
    debug_game_speed = game_time_globals->speed;
    game_time_statistics_start();
    game_time_globals->initialized = true;
}

void game_time_dispose_from_old_map(void)
{
    if (game_time_globals != NULL && game_time_globals->initialized)
    {
        game_time_statistics_stop();
        game_time_globals->initialized = false;
    }
}

void game_time_dispose(void)
{
}

float game_time_get_safe_in_seconds(void)
{
    if (game_time_globals != NULL && game_time_globals->initialized)
    {
        return game_ticks_to_seconds(static_cast<float>(game_time_globals->time));
    }
    return 0.0f;
}

long game_time_get(void)
{
    assert_tag_debug_untracked_jul_11_2011(243, game_time_globals && game_time_globals->initialized);
    return game_time_globals->time;
}

void game_time_set(long game_time)
{
    assert_tag_debug_untracked_jul_11_2011(253, game_time_globals && game_time_globals->initialized);
    assert_tag_debug_untracked_jul_11_2011(254, game_is_networked() && !simulation_in_progress());
    assert_tag_debug_untracked_jul_11_2011(256, game_time>=0);
    game_time_globals->time = game_time;
}

bool game_time_update(float world_dt, float * elapsed_game_dt, long * elapsed_game_ticks)
{
    bool result = false;
    float game_dt = 0.0f;
    float game_ticks_desired = 0.0f;
    long game_ticks_target = 0;
    long game_ticks_limit = 0;
    long game_ticks_available = 0;
    long game_ticks_elapsed = 0;
    float game_ticks_leftover = 0.0f;
    bool game_time_discontinuity = false;

    if (debug_pause_game != debug_pause_game_active)
    {
        game_time_set_paused(debug_pause_game, _game_time_pause_debug);
        debug_pause_game_active = debug_pause_game;
    }

    if (debug_game_speed != game_time_get_speed())
    {
        game_time_set_speed(debug_game_speed);
    }

    game_time_update_paused_flags();

    if (game_is_playback())
    {
        float playback_game_speed = saved_film_manager_get_playback_game_speed();
        game_time_set_speed(playback_game_speed);
    }

    if (game_in_progress() && game_time_globals->rate_scale_duration > 0.0f)
    {
        game_time_globals->rate_scale_timer += world_dt;

        if (game_time_globals->rate_scale_timer < game_time_globals->rate_scale_duration)
        {
            float fraction = game_time_globals->rate_scale_timer / game_time_globals->rate_scale_duration;
            float rate_scale = (1.0f - fraction) * game_time_globals->rate_scale_initial + fraction * game_time_globals->rate_scale_final;
            game_time_set_rate_scale_direct(rate_scale);
        }
        else
        {
            game_time_set_rate_scale_direct(game_time_globals->rate_scale_final);
            game_time_globals->rate_scale_duration = 0.0f;
        }
    }

    if (game_in_progress() && !game_time_get_paused() && game_time_get_speed() > 0.0f)
    {
        bool match_network_time = false;
        bool match_world_time = false;

        if (cinematic_in_progress())
        {
            match_world_time = g_match_world_time_in_cinematics;
        }

        if (game_is_networked() || game_is_playback())
        {
            game_ticks_limit = simulation_time_get_maximum_available(&match_network_time);
            long seek_time_available = 0;
            if (saved_film_manager_seeking(&seek_time_available))
            {
                game_ticks_limit = (game_ticks_limit > seek_time_available) ? seek_time_available : game_ticks_limit;
            }
        }
        else if (match_world_time)
        {
            game_ticks_limit = 3;
        }
        else
        {
            game_ticks_limit = 5 * game_time_globals->tick_rate;
        }

        if (match_network_time || match_world_time)
        {
        }
        else
        {
            float speed_limit = PIN(game_time_get_speed(), 1.0f, 5.0f);
            long speed_limit_ticks = static_cast<long>(2.0f * speed_limit + real_sgn(2.0f * speed_limit) * 0.5f);
            game_ticks_limit = (game_ticks_limit > speed_limit_ticks) ? speed_limit_ticks : game_ticks_limit;
        }

        if (thread_is_being_traced(_thread_main))
        {
            game_ticks_limit = MIN(game_ticks_limit, 1);
        }

        if (debug_game_time_lock || movie_recording())
        {
            game_dt = game_time_globals->tick_length;
            game_ticks_desired = 1.0f;
            game_ticks_target = 1;
        }
        else
        {
            game_dt = world_dt * game_time_get_speed();
            game_ticks_desired = game_dt * static_cast<float>(game_time_globals->tick_rate) + game_time_globals->leftover_ticks;
            game_ticks_target = static_cast<long>(game_ticks_desired);
        }

        if (match_network_time)
        {
            if (simulation_wants_all_updates_consumed())
            {
                game_ticks_elapsed = game_ticks_limit;
                game_time_discontinuity = true;
            }
            else
            {
                game_time_update_match_network_time(game_ticks_desired, game_ticks_limit, &game_ticks_elapsed, &game_time_discontinuity);
            }
        }
        else if (game_ticks_target > game_ticks_limit)
        {
            game_ticks_elapsed = game_ticks_limit;
            game_time_discontinuity = true;
        }
        else
        {
            game_ticks_elapsed = game_ticks_target;
        }

        render_debug_auto_graph("game_time_discontinuity", game_time_discontinuity ? 1.0f : 0.0f, _auto_graph_domain_1);

        if (game_time_discontinuity)
        {
            game_dt = static_cast<float>(game_ticks_elapsed) * game_time_globals->tick_length;
            game_ticks_leftover = game_time_globals->leftover_ticks;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(518, game_ticks_elapsed>=0 && game_ticks_elapsed<=game_ticks_limit);
            game_ticks_leftover = game_ticks_desired - static_cast<float>(game_ticks_elapsed);
            assert_tag_debug_untracked_jul_11_2011(529, abs(game_ticks_elapsed - game_ticks_target)<=1);
            assert_tag_debug_untracked_jul_11_2011(530, game_ticks_leftover>=-1.0f && game_ticks_leftover<=2.0f);
        }

        result = true;
    }

    game_time_statistics_frame(
        world_dt,
        game_dt,
        game_ticks_desired,
        game_ticks_target,
        game_ticks_limit,
        game_ticks_available,
        game_ticks_elapsed,
        game_ticks_leftover,
        game_time_discontinuity);

    game_time_globals->leftover_ticks = game_ticks_leftover;

    if (elapsed_game_dt != NULL)
    {
        *elapsed_game_dt = game_dt;
    }

    if (elapsed_game_ticks != NULL)
    {
        *elapsed_game_ticks = game_ticks_elapsed;
    }

    if (debug_gather_game_time_history)
    {
        s_game_time_record * new_record = g_game_time_recent.try_to_allocate_event();
        if (new_record != NULL)
        {
            new_record->world_dt = world_dt * 1000.0f;
            new_record->game_dt = game_dt * 1000.0f;
            new_record->ticks_desired = game_ticks_desired;
            new_record->ticks_elapsed = game_ticks_elapsed;
            new_record->ticks_leftover = game_ticks_leftover;
            g_game_time_recent.queue_event(new_record);
        }
    }

    return result;
}

bool saved_film_manager_seeking(long * out_seek_time_available)
{
    return false;
}

void game_time_discard(long desired_ticks, long actual_ticks, float * elapsed_game_dt)
{
    assert_tag_debug_untracked_jul_11_2011(582, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(583, game_time_globals->initialized);
    assert_tag_debug_untracked_jul_11_2011(585, desired_ticks>0);
    assert_tag_debug_untracked_jul_11_2011(586, actual_ticks<desired_ticks);
    assert_tag_debug_untracked_jul_11_2011(587, elapsed_game_dt);

    if (actual_ticks == 0)
    {
        *elapsed_game_dt = 0.0f;
    }
    else
    {
        float lost_dt = game_ticks_to_seconds(static_cast<float>(desired_ticks - actual_ticks));
        assert_tag_debug_untracked_jul_11_2011(610, *elapsed_game_dt-lost_dt>-k_real_epsilon);
        *elapsed_game_dt = MAX(*elapsed_game_dt - lost_dt, 0.0f);
    }
}

void game_time_advance(void)
{
    assert_tag_debug_untracked_jul_11_2011(621, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(622, game_time_globals->initialized);
    game_time_globals->time++;
}

bool game_time_get_paused(void)
{
    assert_tag_debug_untracked_jul_11_2011(631, game_time_globals);
    bool game_time_is_paused = false;
    if (game_time_globals->initialized)
    {
        bool local_machine = user_interface_interactive_session_get_machine_count() <= 1;
        bool playback_client = game_is_playback() && !game_is_authoritative_playback();
        bool pausable_game = local_machine && !playback_client && !game_options_get()->matchmaking_enabled && !game_is_ui_shell();
        bool fade_out_and_quit_campaign = window_manager_get()->get_fade_out_and_quit_campaign() && game_is_campaign();

        game_time_is_paused |= game_time_globals->paused_flags.test(_game_time_pause_debug);

        if (game_time_globals->paused_flags.test(_game_time_pause_ui)
            || game_time_globals->paused_flags.test(_game_time_pause_postgame)
            || fade_out_and_quit_campaign)
        {
            game_time_is_paused |= pausable_game;
        }

        if (game_time_globals->paused_flags.test(_game_time_pause_controller0_removal)
            || game_time_globals->paused_flags.test(_game_time_pause_controller1_removal)
            || game_time_globals->paused_flags.test(_game_time_pause_controller2_removal)
            || game_time_globals->paused_flags.test(_game_time_pause_controller3_removal))
        {
            if (network_globals.m_detached_controller_check_disabled)
            {
                pausable_game = false;
            }
            game_time_is_paused |= pausable_game;
        }

        if (game_time_globals->paused_flags.test(_game_time_pause_xbox_guide_ui))
        {
            game_time_is_paused |= pausable_game;
        }
    }
    return game_time_is_paused;
}

bool game_time_get_paused_for_reason(e_game_time_pause_reason reason)
{
    assert_tag_debug_untracked_jul_11_2011(688, game_time_globals);
    bool result = game_time_globals->initialized ? game_time_globals->paused_flags.test(reason) : false;
    return result;
}

void game_time_set_paused(bool paused, e_game_time_pause_reason reason)
{
    assert_tag_debug_untracked_jul_11_2011(699, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(700, game_time_globals->initialized);
    game_time_globals->paused_flags.set(reason, paused);
    game_time_update_paused_flags();
    cinematic_game_pause_handler(game_time_get_paused());
    sound_game_pause_handler(game_time_get_paused());
}

float game_time_get_speed(void)
{
    assert_tag_debug_untracked_jul_11_2011(715, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(716, game_time_globals->initialized);
    return game_time_globals->speed;
}

void game_time_set_speed(float speed)
{
    assert_tag_debug_untracked_jul_11_2011(723, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(724, game_time_globals->initialized);
    game_time_globals->speed = speed;
    debug_game_speed = speed;
}

void game_time_set_rate_scale(float rate_scale_initial, float rate_scale_final, float interpolation_seconds)
{
    assert_tag_debug_untracked_jul_11_2011(739, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(740, game_time_globals->initialized);

    rate_scale_initial = PIN(rate_scale_initial, 0.2f, 5.0f);
    rate_scale_final = PIN(rate_scale_final, 0.2f, 5.0f);

    if (interpolation_seconds > 0.0f)
    {
        game_time_globals->rate_scale_timer = 0.0f;
        game_time_globals->rate_scale_duration = interpolation_seconds;
        game_time_globals->rate_scale_initial = rate_scale_initial;
        game_time_globals->rate_scale_final = rate_scale_final;
        game_time_set_rate_scale_direct(rate_scale_initial);
    }
    else
    {
        game_time_set_rate_scale_direct(rate_scale_final);
    }
}

static void game_time_set_rate_scale_direct(float rate_scale)
{
    s_game_options const * options = game_options_get();
    long target_rate = static_cast<long>(
        static_cast<float>(options->game_tick_rate) / MAX(rate_scale, 0.01f)
        + real_sgn(static_cast<float>(options->game_tick_rate) / MAX(rate_scale, 0.01f)) * 0.5f);
    game_time_globals->tick_rate = static_cast<short>(target_rate);
    game_time_globals->tick_length = 1.0f / static_cast<float>(target_rate);
    game_time_globals->speed = static_cast<float>(options->game_tick_rate) / static_cast<float>(target_rate);
    debug_game_speed = game_time_globals->speed;
}

long game_tick_rate(void)
{
    assert_tag_debug_untracked_jul_11_2011(786, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(787, game_time_globals->initialized);
    return game_time_globals->tick_rate;
}

float game_tick_length(void)
{
    assert_tag_debug_untracked_jul_11_2011(794, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(795, game_time_globals->initialized);
    return game_time_globals->tick_length;
}

float game_ticks_to_seconds(float ticks)
{
    assert_tag_debug_untracked_jul_11_2011(802, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(803, game_time_globals->initialized);
    return ticks * game_time_globals->tick_length;
}

long game_ticks_to_seconds_ceil(long ticks)
{
    assert_tag_debug_untracked_jul_11_2011(810, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(811, game_time_globals->initialized);
    return (ticks + game_time_globals->tick_rate - 1) / game_time_globals->tick_rate;
}

long game_seconds_integer_to_ticks(long seconds)
{
    assert_tag_debug_untracked_jul_11_2011(818, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(819, game_time_globals->initialized);
    return seconds * game_time_globals->tick_rate;
}

float game_seconds_to_ticks_real(float seconds)
{
    assert_tag_debug_untracked_jul_11_2011(826, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(827, game_time_globals->initialized);
    return seconds * static_cast<float>(game_time_globals->tick_rate);
}

long game_seconds_to_ticks_round(float seconds)
{
    assert_tag_debug_untracked_jul_11_2011(834, game_time_globals);
    assert_tag_debug_untracked_jul_11_2011(835, game_time_globals->initialized);
    return static_cast<long>(
        seconds * static_cast<float>(game_time_globals->tick_rate)
        + real_sgn(seconds * static_cast<float>(game_time_globals->tick_rate)) * 0.5f);
}

void game_time_events_format_function(long buffer_size, char * buffer)
{
    if (game_in_progress())
    {
        csnzprintf(buffer, buffer_size, "g%06d f%07d", game_time_get(), c_render_globals::get_frame_index());
    }
    else
    {
        csnzprintf(buffer, buffer_size, "        f%07d", c_render_globals::get_frame_index());
    }
}

static void game_time_statistics_start(void)
{
    if (debug_game_time_statistics)
    {
        if (game_time_statistics.file == NULL)
        {
            c_debug_output_path debug_output_path;
            game_time_statistics.file = fopen(debug_output_path.get_path("game_time_statistics.txt"), "w");
        }
        game_time_statistics.active = true;
        game_time_statistics.reset = true;
        game_time_statistics.first_line = true;
    }
}

static void game_time_statistics_frame(
    float world_dt,
    float game_dt,
    float ticks_desired,
    long ticks_target,
    long ticks_limit,
    long ticks_available,
    long ticks_elapsed,
    float ticks_leftover,
    bool discontinuity)
{
    if (game_time_statistics.active)
    {
        if (game_time_statistics.reset)
        {
            game_time_statistics.last_milliseconds = system_milliseconds();
            game_time_statistics.reset = false;
        }

        short milliseconds_elapsed;
        {
            unsigned long milliseconds = system_milliseconds();
            milliseconds_elapsed = static_cast<short>(milliseconds - game_time_statistics.last_milliseconds);
            game_time_statistics.last_milliseconds = milliseconds;
        }

        if (game_time_statistics.file != NULL)
        {
            if (game_time_statistics.first_line)
            {
                char date_string[256];
                system_print_date_and_time(_date_and_time_print_format_default, date_string, NUMBEROF(date_string));
                fprintf(game_time_statistics.file, "\nSTATISTICS FOR %s %s\n", tag_name_strip_path(game_options_get()->scenario_path), date_string);
                fprintf(game_time_statistics.file, "  time= game time, msec= milliseconds elapsed, w-dt= elapsed world dt, g-dt= elapsed game dt\n");
                fprintf(game_time_statistics.file, "  ticks= real desired ticks, tgt= target updates, lim= limit of updates, avl= currently available updates\n");
                fprintf(game_time_statistics.file, "  ela= actual elapsed ticks, left= leftover fractional tick, d= discontinuity\n");
                fprintf(game_time_statistics.file, "\n");
                fprintf(game_time_statistics.file, "  time msec  w-dt  g-dt    ticks tgt lim avl     ela   left (d)\n");
                game_time_statistics.first_line = false;
            }

            fprintf(
                game_time_statistics.file,
                "%6d %4d %5.3f %5.3f    %5.2f %3d %3d %3d     %3d %6.3f  %s\n",
                game_time_globals->time,
                milliseconds_elapsed,
                world_dt,
                game_dt,
                ticks_desired,
                ticks_target,
                ticks_limit,
                ticks_available,
                ticks_elapsed,
                ticks_leftover,
                discontinuity ? "*" : " ");
        }
    }
}

static void game_time_statistics_stop(void)
{
    game_time_statistics.active = false;
}

void game_time_render_debug(void)
{
    if (debug_render_game_time_history)
    {
        s_game_time_record * new_record = g_game_time_recent.acquire_event_chain(_event_queue_chain_order_lifo);
        while (new_record != NULL)
        {
            if (g_game_time_history.full())
            {
                g_game_time_history.remove_element();
            }
            long new_index = g_game_time_history.add_element();
            s_game_time_record & record = g_game_time_history.get_element(new_index);
            record.world_dt = new_record->world_dt;
            record.game_dt = new_record->game_dt;
            record.ticks_desired = new_record->ticks_desired;
            record.ticks_elapsed = new_record->ticks_elapsed;
            record.ticks_leftover = new_record->ticks_leftover;
            new_record = g_game_time_recent.release_chain_top_event(new_record);
        }

        long total_history = g_game_time_history.count();
        if (total_history != 0)
        {
            unsigned long green = 0xFF00FF00UL;
            unsigned long yellow = 0xFFFFFF00UL;
            unsigned long red = 0xFFFF0000UL;
            c_simple_font_screen_display screen_text;

            if (screen_text.open_session(1.0f))
            {
                long row = screen_text.get_max_row() - 1;
                long history_index = g_game_time_history.last_element();
                while (history_index >= 0 && row > 0)
                {
                    s_game_time_record & gt_record = g_game_time_history.get_element(history_index);
                    unsigned long color = green;
                    if (gt_record.ticks_elapsed == 0)
                    {
                        color = yellow;
                    }
                    else if (gt_record.ticks_elapsed > 1)
                    {
                        color = red;
                    }
                    screen_text.draw(
                        0,
                        row,
                        color,
                        "Dt[%i] Wms[%6.01f] Gms[%6.01f] Dt[%4.02f] Dr[%4.02f]",
                        gt_record.ticks_elapsed,
                        gt_record.world_dt,
                        gt_record.game_dt,
                        gt_record.ticks_desired,
                        gt_record.ticks_leftover);
                    row--;
                    history_index = g_game_time_history.previous_element(history_index);
                }
            }
        }
    }
}

void game_time_toggle_history_gather(void)
{
    debug_gather_game_time_history = !debug_gather_game_time_history;
}

void game_time_toggle_history_render(void)
{
    debug_render_game_time_history = !debug_render_game_time_history;
}

static void game_time_update_paused_flags(void)
{
    if (game_time_globals->initialized && !game_time_globals->paused_flags.test(_game_time_pause_recursion_lock_internal))
    {
        game_time_globals->paused_flags.set(_game_time_pause_recursion_lock_internal, true);

        bool campaign_pause_game_allowed =
            (game_is_campaign_or_survival() && game_is_or_was_cooperative())
            ? (game_is_server() && user_interface_interactive_session_get_machine_count() <= 1)
            : true;
        if (bink_playback_active())
        {
            campaign_pause_game_allowed = false;
        }

        static e_game_time_pause_reason const k_game_time_pause_reason_for_controller[k_number_of_controllers] =
        {
            _game_time_pause_controller0_removal,
            _game_time_pause_controller1_removal,
            _game_time_pause_controller2_removal,
            _game_time_pause_controller3_removal,
        };

        if (game_time_globals->paused_flags.test(_game_time_pause_ui) && !campaign_pause_game_allowed)
        {
            game_time_set_paused(false, _game_time_pause_ui);
        }

        for (e_controller_index controller_index = first_controller();
             controller_index != k_no_controller;
             controller_index = next_controller(controller_index))
        {
            c_controller_interface const * controller = controller_get(controller_index);
            if (controller->in_use() && !controller->is_attached() && campaign_pause_game_allowed && controller->get_output_user_index() != k_input_user_none)
            {
                game_time_set_paused(true, k_game_time_pause_reason_for_controller[controller_index]);
            }
            else if (game_time_get_paused_for_reason(k_game_time_pause_reason_for_controller[controller_index]))
            {
                game_time_set_paused(false, k_game_time_pause_reason_for_controller[controller_index]);
            }
        }

        if (user_interface_xbox_guide_is_active())
        {
            if (campaign_pause_game_allowed && !game_time_get_paused_for_reason(_game_time_pause_xbox_guide_ui))
            {
                game_time_set_paused(true, _game_time_pause_xbox_guide_ui);
            }
        }
        else if (game_time_get_paused_for_reason(_game_time_pause_xbox_guide_ui))
        {
            game_time_set_paused(false, _game_time_pause_xbox_guide_ui);
        }

        game_time_globals->paused_flags.set(_game_time_pause_recursion_lock_internal, false);
    }
}

bool c_controller_interface::is_attached(void) const
{
    return reinterpret_cast<c_flags_no_init<e_controller_state_flags, unsigned long, k_controller_state_flag_count> const *>(m_data)->test(static_cast<e_controller_state_flags>(0));
}

static void game_time_update_match_network_time(
    float game_ticks_desired,
    long game_ticks_limit,
    long * out_game_ticks_elapsed,
    bool * out_game_time_discontinuity)
{
    long game_ticks_elapsed = NONE;
    bool game_time_discontinuity = false;

    if (!debug_use_omaha_synchronous_game_time_matching)
    {
        long game_ticks_target = static_cast<long>(game_ticks_desired);
        long const backoff_time = 1;
        long const easein_time = 6;
        if (game_ticks_target > game_ticks_limit)
        {
            game_ticks_elapsed = MAX(0, game_ticks_limit - backoff_time);
            game_time_discontinuity = true;
        }
        else if (game_ticks_target + easein_time + 1 < game_ticks_limit)
        {
            game_ticks_elapsed = MAX(0, game_ticks_limit - backoff_time);
            game_time_discontinuity = true;
        }
        else if (game_ticks_target + backoff_time < game_ticks_limit)
        {
            game_ticks_elapsed = game_ticks_target + backoff_time;
            game_time_discontinuity = true;
        }
        else
        {
            game_ticks_elapsed = game_ticks_target;
        }
    }
    else
    {
        c_simulation_world * world = simulation_get_world_if_exists();
        float expected_time_variance_ms = simulation_time_get_network_induced_update_rate_variance_ms();
        float target_safety_margin_ms = expected_time_variance_ms * get_network_configuration().simulation.sub_0718.m_f32_0738;
        float current_safety_margin_ms = world->get_update_queue_delays_statistics()->average_value();
        float queue_delay_approx_variance_ms = world->get_update_queue_delays_statistics()->approximate_variance();
        assert_tag_debug_untracked_jul_11_2011(1199, world);

        bool slipped_a_vblank = false;
        game_ticks_elapsed = static_cast<long>(game_ticks_desired);

        float game_ticks_limit_error = static_cast<float>(game_ticks_limit) - game_time_globals->average_game_ticks_limit;
        game_time_globals->average_game_ticks_limit += game_ticks_limit_error * get_network_configuration().simulation.sub_0718.m_f32_0734;

        float expected_safety_delta_ms = target_safety_margin_ms - current_safety_margin_ms;
        float safety_margin_delta_ticks = expected_safety_delta_ms / (game_tick_length() * 1000.0f);
        if (fabsf(safety_margin_delta_ticks) >= 1.0f)
        {
            float adjustment_magnitude = real_max(fabsf(safety_margin_delta_ticks), 1.0f);
            if (expected_safety_delta_ms > 0.0f)
            {
                if (game_time_globals->game_time_bias > 0.0f)
                {
                    game_time_globals->game_time_bias = 0.0f;
                }
                else
                {
                    game_time_globals->game_time_bias -= get_network_configuration().simulation.sub_0718.m_f32_073C * adjustment_magnitude;
                }
            }
            else if (game_time_globals->game_time_bias >= 0.0f && game_ticks_elapsed < game_ticks_limit)
            {
                game_time_globals->game_time_bias += get_network_configuration().simulation.sub_0718.m_f32_0740 * adjustment_magnitude;
            }
            else
            {
                game_time_globals->game_time_bias = 0.0f;
            }
        }
        else if (expected_safety_delta_ms < -20.0f
                 && queue_delay_approx_variance_ms < 2.0f
                 && static_cast<float>(network_time_since(game_time_globals->last_vblank_slip_time)) >= 10000.0f)
        {
            slipped_a_vblank = true;
        }

        if (game_ticks_limit >= 2
            && game_ticks_elapsed < game_ticks_limit
            && static_cast<float>(network_time_since(game_time_globals->last_bias_reset_time)) >= 5000.0f
            && queue_delay_approx_variance_ms < 5.0f
            && target_safety_margin_ms < 15.0f)
        {
            game_time_globals->game_time_bias = 1.0f;
            game_time_globals->last_bias_reset_time = network_time_get();
        }

        if (game_ticks_elapsed > game_ticks_limit)
        {
            game_ticks_elapsed = game_ticks_limit;
            game_time_discontinuity = true;
        }
        else if (game_ticks_limit > get_network_configuration().simulation.sub_0718.m_u32_0744)
        {
            long const max_backoff = 2;
            game_ticks_elapsed = (game_ticks_limit - get_network_configuration().simulation.sub_0718.m_u32_0744) + max_backoff;
            game_time_discontinuity = true;
        }
        else if (game_time_globals->game_time_bias >= 1.0f && game_ticks_elapsed < game_ticks_limit)
        {
            game_ticks_elapsed++;
            game_time_discontinuity = true;
            game_time_globals->game_time_bias = 0.0f;
        }
        else if (game_time_globals->game_time_bias <= -1.0f && game_ticks_elapsed > 0)
        {
            game_ticks_elapsed--;
            game_time_discontinuity = true;
            game_time_globals->game_time_bias = 0.0f;
        }

        if (game_ticks_elapsed == static_cast<long>(game_ticks_desired))
        {
            game_time_discontinuity = false;
        }

        if (slipped_a_vblank)
        {
            main_synchronous_networking_request_vblank_slip();
            game_time_globals->last_vblank_slip_time = network_time_get();
        }

        render_debug_auto_graph("game_ticks_limit", static_cast<float>(game_ticks_limit), _auto_graph_domain_1);
        render_debug_auto_graph("average_game_ticks_limit", game_time_globals->average_game_ticks_limit, _auto_graph_domain_1);
        render_debug_auto_graph("game_ticks_desired", game_ticks_desired, _auto_graph_domain_1);
        render_debug_auto_graph("target_safety_margin_ms", target_safety_margin_ms, _auto_graph_domain_1);
        render_debug_auto_graph("current_safety_margin_ms", current_safety_margin_ms, _auto_graph_domain_1);
        render_debug_auto_graph("current_safety_margin_approx_variance_ms", queue_delay_approx_variance_ms, _auto_graph_domain_1);
        render_debug_auto_graph("expected_time_variance_ms", expected_time_variance_ms, _auto_graph_domain_1);
        render_debug_auto_graph("sync_client_game_time_bias", game_time_globals->game_time_bias, _auto_graph_domain_1);
        render_debug_auto_graph("sync_client_slipped_a_vblank", slipped_a_vblank ? 1.0f : 0.0f, _auto_graph_domain_1);

        g_sync_game_time_frames_since_last_log++;
        if (game_time_discontinuity)
        {
            g_sync_game_time_discontinuities_since_last_log++;
        }
        if (slipped_a_vblank)
        {
            g_sync_game_time_vblank_slips_since_last_log++;
        }
        if (g_sync_game_time_frames_since_last_log > 300)
        {
            generate_event(
                _event_message,
                "networking:synchronous:game_time: ticks_limit %d, average %.2f, desired %.2f, target safety %.2fms, current safety %.2fms, current safety variance %.2fms, expected time variance %.2fms, game time discontinuities since last log %d, vblank slips since last log %d",
                game_ticks_limit,
                game_time_globals->average_game_ticks_limit,
                game_ticks_desired,
                target_safety_margin_ms,
                current_safety_margin_ms,
                queue_delay_approx_variance_ms,
                expected_time_variance_ms,
                g_sync_game_time_discontinuities_since_last_log,
                g_sync_game_time_vblank_slips_since_last_log);
            g_sync_game_time_frames_since_last_log = 0;
            g_sync_game_time_discontinuities_since_last_log = 0;
            g_sync_game_time_vblank_slips_since_last_log = 0;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(1395, game_ticks_elapsed!=NONE);
    assert_tag_debug_untracked_jul_11_2011(1397, game_ticks_elapsed <= game_ticks_limit);

    *out_game_ticks_elapsed = game_ticks_elapsed;
    *out_game_time_discontinuity = game_time_discontinuity;
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
