/* ---------- headers */

#define __MAIN_RENDER_FILE__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\main\\main_render.cpp"

#include <stdio.h>
#include <string.h>
#include <xtl.h>
#include <pix.h>

#include "omaha\main\main_render.h"
#include "omaha\main\main.h"
#include "omaha\main\main_game.h"
#include "omaha\main\loading.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\effects\decals.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\multithreading\threads.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\profiler\profiler.h"
#include "omaha\profiler\profiler_stopwatch.h"
#include "omaha\rasterizer\rasterizer_loading_screen.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\main\levels.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\screen_postprocess_xenon.h"
#include "omaha\render\views\render_view_stack.h"
#include "graphicslib\imposter_snapshot.h"
#include "graphicslib\render_globals.h"
#include "omaha\game\game_engine_events.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\render\views\render_2d_screen_view.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\units\units.h"
#include "omaha\visibility\visibility_collection_items.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif
#ifndef VALID_INDEX
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#endif
#ifndef k_number_of_output_users
#define k_number_of_output_users 4
#endif

/* ---------- definitions */

/* ---------- prototypes */

static void main_render_sapien(void);
static void main_render_frame_begin(void);
static void main_render_game(void);
static void compute_frame_instance_light_overlaps(void);

/* ---------- globals */

union vector4d g_player_window_constants;
long render_thread_frame_force_player_view_count;
bool debug_render_freeze = false;
bool debug_render_horizontal_splitscreen = false;
bool debug_force_all_player_views_to_default_player = false;
bool g_disable_input_adjustment = false;
long debug_force_player_view_count = 0;
bool debug_render_player_freeze = false;
c_stop_watch g_main_render_block_watch(true);

/* ---------- private variables */

static pregame_frame_definition const pregame_frame_colors[k_main_pregame_frame_count] =
{
    { { { 0.0f, 0.0f, 0.0f } }, { { 1.0f, 1.0f, 1.0f } }, { { 0.0f, 0.0f, 0.0f } } },
    { { { 0.0f, 0.0f, 0.0f } }, { { 1.0f, 1.0f, 1.0f } }, { { 0.0f, 0.0f, 0.0f } } },
    { { { 0.0f, 0.3f, 0.0f } }, { { 0.74f, 0.67f, 0.8f } }, { { 0.28f, 0.22f, 0.11f } } },
    { { { 55.0f / 255.0f, 66.0f / 255.0f, 90.0f / 255.0f } }, { { 1.0f, 1.0f, 1.0f } }, { { 32.0f / 255.0f, 39.0f / 255.0f, 50.0f / 255.0f } } },
    { { { 0.1f, 0.1f, 0.55f } }, { { 0.74f, 0.67f, 0.8f } }, { { 0.28f, 0.22f, 0.11f } } },
    { { { 0.55f, 0.1f, 0.1f } }, { { 0.74f, 0.67f, 0.8f } }, { { 0.28f, 0.22f, 0.11f } } },
    { { { 0.39f, 0.32f, 0.62f } }, { { 0.74f, 0.67f, 0.81f } }, { { 0.28f, 0.22f, 0.11f } } },
    { { { 0.54f, 0.24f, 0.6f } }, { { 0.74f, 0.67f, 0.81f } }, { { 0.28f, 0.22f, 0.11f } } },
    { { { 1.0f, 1.0f, 1.0f } }, { { 0.0f, 0.0f, 0.0f } }, { { 1.0f, 1.0f, 1.0f } } },
    { { { 55.0f / 255.0f, 66.0f / 255.0f, 90.0f / 255.0f } }, { { 1.0f, 1.0f, 1.0f } }, { { 32.0f / 255.0f, 39.0f / 255.0f, 50.0f / 255.0f } } },
};

static float const k_crash_text_font_scale = 1.0f;
static float pregame_frame_font_scale[k_main_pregame_frame_count] =
{
    1.0f,
    1.0f,
    1.0f,
    1.0f,
    k_crash_text_font_scale,
    k_crash_text_font_scale,
    k_crash_text_font_scale,
    k_crash_text_font_scale,
    1.0f,
    1.0f,
};

extern rgb_color const * global_real_rgb_black;

/* ---------- public code */

void main_render_purge_pending_messages(void)
{
    reset_object_render_message_queue();
    reset_effect_render_message_queues(false);
    c_decal_system::reset_render_message_queue();
}

void main_render_assert_no_pending_messages(void)
{
    effects_assert_no_pending_messages();
}

void main_render_process_messages(void)
{
    static long profile_index = profiler_add_new_definition("main_render_process_messages", 5, __MAIN_RENDER_FILE__, 241);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (!thread_has_crashed(_thread_render))
    {
        objects_render_thread_update();
        effects_process_render_thread_messages();
        c_decal_system::process_render_thread_messages();
    }
    main_render_purge_pending_messages();
}

void main_render_start_blocking_frame(void)
{
    g_main_render_block_watch.start();
}

void get_split_screen_player_window(long player_window_index, long player_window_count, bool widescreen)
{
    g_player_window_constants.i = 0.0f;
    g_player_window_constants.j = 0.0f;
    g_player_window_constants.k = 1.0f;
    g_player_window_constants.l = 1.0f;
}

void main_render(void)
{
    static long profile_index = profiler_add_new_definition("main_render", 0, __MAIN_RENDER_FILE__, 296);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    bool render_this_frame = true;
    if (debug_no_drawing)
    {
        render_this_frame = false;
    }

    render_thread_frame_force_player_view_count = MIN(MAX(debug_force_player_view_count, 0), MAXIMUM_PLAYER_WINDOWS);

    {
        static long sync_profile_index = profiler_add_new_definition("sync_render_thread_for_scope", 5, __MAIN_RENDER_FILE__, 312);
        c_profile_instance sync_profile(sync_profile_index);
        if (g_profiler_collection_enabled)
        {
            sync_profile.begin();
        }
        main_render_work_stop_watch_pause();
        c_wait_for_render_thread render_lock(__MAIN_RENDER_FILE__, 316);
        main_render_work_stop_watch_resume();
    }

    rasterizer_lag_timing_mark_render_start();
    main_render_process_messages();
    {
        static long frames_of_consecutive_delay = 0;
        if (frames_of_consecutive_delay > 50)
        {
            render_this_frame = false;
            frames_of_consecutive_delay = 0;
        }
        if (rasterizer_lag_timing_get_gamestate_delay() > 10)
        {
            frames_of_consecutive_delay++;
        }
        else
        {
            frames_of_consecutive_delay = 0;
        }
    }

    c_imposter_snapshot::generate_snapshots();

    if (render_this_frame)
    {
        bool render_game = true;
        bool render_sapien = false;
        bool begin_frame_ok = c_rasterizer::begin_frame();
        if (begin_frame_ok)
        {
            static long render_profile_index = profiler_add_new_definition("render", 5, __MAIN_RENDER_FILE__, 359);
            c_profile_instance render_profile(render_profile_index);
            if (g_profiler_collection_enabled)
            {
                render_profile.begin();
            }

            if (!game_in_progress() || game_get_active_structure_bsp_mask() == 0)
            {
                render_game = false;
            }
            else if (simulation_starting_up())
            {
                render_game = false;
            }

            if (render_game)
            {
                render_sapien = game_in_editor();
                render_game = !render_sapien;
            }

            if (render_game)
            {
                main_render_game();
            }
            else if (render_sapien)
            {
                main_render_sapien();
            }
            else
            {
                main_render_pregame(_main_pregame_frame_normal, NULL);
            }

            render_this_frame = !texture_cache_is_blocking();
        }
        else
        {
            render_this_frame = false;
        }
        c_render_globals::increment_frame_index();
    }

    if (render_this_frame)
    {
        __int64 cycles = g_main_render_block_watch.stop();
        if (cycles != 0)
        {
            status_printf("blocking time: %.2f ms", c_stop_watch::cycles_to_seconds(cycles) * 1000.0f);
        }
    }

    rasterizer_lag_timing_mark_render_end();

    if (render_this_frame)
    {
        __int64 target_vblank = main_time_get_target_display_vblank_index();
        if (!restricted_region_mirror_locked_for_current_thread(4))
        {
        }
        main_render_work_stop_watch_pause();
        main_time_throttle(target_vblank);
        main_render_work_stop_watch_resume();
        c_rasterizer::end_frame();
        g_main_render_timing_data->reset();
    }
}

void main_render_first_frame(void)
{
    c_fullscreen_view::get()->setup_camera(NULL);
    c_view_stack::begin(c_fullscreen_view::get_view_stack_element(), &c_fullscreen_view::render_setup);
    c_fullscreen_view::get()->render_blank_frame(global_real_rgb_black);
    c_fullscreen_view::get()->render();
    c_view_stack::end();
}

void main_render_pregame(e_main_pregame_frame pregame_frame_type, char const * pregame_frame_text)
{
    static long profile_index = profiler_add_new_definition("main_render_pregame", 0, __MAIN_RENDER_FILE__, 468);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    c_wait_for_render_thread render_thread_lock(__MAIN_RENDER_FILE__, 472);
    c_view_stack::abort_current_view_stack();
    c_fullscreen_view::get()->setup_camera(NULL);
    c_view_stack::begin(c_fullscreen_view::get_view_stack_element(), &c_fullscreen_view::render_setup);
    assert_decomp(pregame_frame_type>=0 && pregame_frame_type<k_main_pregame_frame_count, __MAIN_RENDER_FILE__, 485);
    c_fullscreen_view::get()->render_blank_frame(&pregame_frame_colors[pregame_frame_type].background);
    {
        s_render_fullscreen_text_context context;
        long const k_max_event_text_length = 2048;
        bool render_text = true;
        context.string = pregame_frame_text;
        context.text_color = &pregame_frame_colors[pregame_frame_type].text;
        context.shadow_color = &pregame_frame_colors[pregame_frame_type].shadow;
        context.font_scale = pregame_frame_font_scale[pregame_frame_type];
        if (pregame_frame_type == _main_pregame_frame_normal)
        {
            if (!main_game_change_in_progress() && main_halted_with_errors())
            {
                s_static_string<k_max_event_text_length> event_text;
                long const recent_event_count = 32;
                events_get_recent(recent_event_count, event_text.max_length(), event_text.get_buffer());
                context.string = event_text.get_string();
                render_text = true;
            }
        }
        if (render_text)
        {
            bool game_has_crashed = pregame_frame_type == _main_pregame_frame_crash_uploading || pregame_frame_type == _main_pregame_frame_crash_done;
            render_fullscreen_text(&context, game_has_crashed);
            overlapped_render();
            controllers_render();
        }
    }
    if (pregame_frame_type == _main_pregame_frame_normal)
    {
        c_fullscreen_view::get()->render();
    }
    if (pregame_frame_type == _main_pregame_frame_normal && bink_playback_active())
    {
        bink_playback_update();
        bink_playback_check_for_terminate();
        bink_playback_render();
    }
    if (pregame_frame_type == _main_pregame_frame_normal || pregame_frame_type == _main_pregame_frame_loading_debug)
    {
        game_engine_render_frame_watermarks(true);
    }
    c_view_stack::end();
}

void main_render_status_message(wchar_t const * message)
{
    c_fullscreen_view::get()->setup_camera(NULL);
    c_view_stack::begin(c_fullscreen_view::get_view_stack_element(), &c_fullscreen_view::render_setup);
    {
        real_rgb_color background_color;
        background_color.red = 12.0f / 255.0f;
        background_color.green = 17.0f / 255.0f;
        background_color.blue = 32.0f / 255.0f;
        c_fullscreen_view::get()->render_blank_frame(&background_color);
    }
    {
        c_rasterizer_draw_string draw_string;
        c_font_cache_mt_safe font_cache;
        argb_color text_color;
        argb_color shadow_color;
        short_rectangle2d bounds;

        text_color = *global_real_argb_white;
        shadow_color = *global_real_argb_black;
        text_color.rgb.red = 1.0f;
        text_color.rgb.green = 1.0f;
        text_color.rgb.blue = 1.0f;
        shadow_color.rgb.red = 4.0f / 255.0f;
        shadow_color.rgb.green = 6.0f / 255.0f;
        shadow_color.rgb.blue = 10.0f / 255.0f;
        draw_string.set_font(_super_large_font);
        draw_string.set_justification(_text_justification_center);
        draw_string.set_color(&text_color);
        draw_string.set_shadow_color(&shadow_color);
        interface_get_current_display_settings(NULL, NULL, NULL, &bounds);
        bounds.y0 += 200;
        draw_string.set_bounds(&bounds);
        draw_string.draw(&font_cache, message);
    }
    c_view_stack::end();
}

void main_render_pregame_loading_screen(void)
{
    if (!c_rasterizer_loading_screen::active())
    {
        c_rasterizer_loading_screen::start();
        c_rasterizer_loading_screen::set_black_screen_delay_countdown(3.0f);
        if (main_game_pending_game_mode() == _game_mode_mainmenu || main_game_pending_game_mode() == _game_mode_survival)
        {
            c_rasterizer_loading_screen::set_black_screen_delay_countdown(2.0f);
        }
        else if (main_game_pending_game_mode() == _game_mode_campaign)
        {
            switch (static_cast<unsigned long>(main_game_pending_map_id()))
            {
            case 5050:
                c_rasterizer_loading_screen::set_black_screen_delay_countdown(0.1f);
                break;
            }
        }
    }

    float basic_progress = loading_basic_progress_get();
    float completion_remainder = 100.0f * (1.0f - basic_progress);
    if (user_interface_squad_get_machine_count() > 1)
    {
        unsigned short progress = 0;
        e_session_game_start_status precaching_status;
        e_session_game_start_error precaching_error;
        if (user_interface_get_session_precaching_progress(&progress, &precaching_status, &precaching_error))
        {
            completion_remainder = static_cast<float>(100 - progress);
        }
    }
    c_rasterizer_loading_screen::set_completion_remainder(completion_remainder);
    c_rasterizer_loading_screen::render();
}

long main_render_get_player_window_count(void)
{
    long window_count = 1;
    if (!game_in_progress() || game_is_ui_shell() || cinematic_in_progress())
    {
        window_count = 1;
    }
    else
    {
        long active_count = player_mapping_output_user_active_count();
        if (render_thread_frame_force_player_view_count != 0)
        {
            active_count = render_thread_frame_force_player_view_count;
        }
        window_count = MIN(MAX(active_count, 1), MAXIMUM_PLAYER_WINDOWS);
    }
    return window_count;
}

c_player_render_camera_iterator::c_player_render_camera_iterator(void)
{
    m_next_window_index = 0;
    m_current_output_user_index = static_cast<e_output_user_index>(NONE);
    m_current_observer_result = NULL;
    m_window_count = main_render_get_player_window_count();
    assert_decomp(m_window_count<= MAXIMUM_PLAYER_WINDOWS, __MAIN_RENDER_FILE__, 727);
    if (m_window_count > 1)
    {
        bool horizontal_layout = c_rasterizer::get_is_widescreen();
        if (debug_render_horizontal_splitscreen)
        {
            horizontal_layout = true;
        }
        if (horizontal_layout)
        {
            m_window_arrangement = _render_player_window_arrangement_multiple_horizontal;
        }
        else
        {
            m_window_arrangement = _render_player_window_arrangement_multiple_vertical;
        }
    }
    else
    {
        m_window_arrangement = _render_player_window_arrangement_single;
    }
}

bool c_player_render_camera_iterator::next(void)
{
    bool success = m_next_window_index < m_window_count;
    if (success)
    {
        m_next_window_index++;
        if (debug_force_all_player_views_to_default_player ||
            (render_thread_frame_force_player_view_count != 0 &&
             m_next_window_index <= render_thread_frame_force_player_view_count &&
             m_next_window_index > player_mapping_output_user_active_count()))
        {
            m_current_output_user_index = player_mapping_first_active_output_user();
        }
        else
        {
            for (m_current_output_user_index = next_output_user(m_current_output_user_index);
                 m_current_output_user_index != static_cast<e_output_user_index>(NONE);
                 m_current_output_user_index = next_output_user(m_current_output_user_index))
            {
                if (player_mapping_output_user_is_active(m_current_output_user_index))
                {
                    break;
                }
            }
            if (!VALID_INDEX(m_current_output_user_index, k_number_of_output_users))
            {
                m_current_output_user_index = static_cast<e_output_user_index>(NONE);
                success = false;
            }
        }
        if (m_current_output_user_index != static_cast<e_output_user_index>(NONE))
        {
            m_current_observer_result = observer_get_camera(m_current_output_user_index);
            assert_decomp(m_current_observer_result!=NULL, __MAIN_RENDER_FILE__, 802);
        }
    }
    return success;
}

long c_player_render_camera_iterator::get_window_count(void) const
{
    return m_window_count;
}

long c_player_render_camera_iterator::get_window_arrangement(void) const
{
    return m_window_arrangement;
}

e_output_user_index c_player_render_camera_iterator::get_output_user_index(void) const
{
    return m_current_output_user_index;
}

s_observer_result const * c_player_render_camera_iterator::get_observer_result(void) const
{
    return m_current_observer_result;
}

s_cluster_reference c_player_render_camera_iterator::get_cluster_reference(void) const
{
    s_cluster_reference cluster_reference;
    if (m_current_observer_result != NULL)
    {
        cluster_reference = m_current_observer_result->location.cluster_reference;
    }
    else
    {
        cluster_reference_invalidate(&cluster_reference);
    }
    return cluster_reference;
}

void main_render_view(c_view_stack * view_stack, c_player_view * player_view, long player_window_index)
{
    static unsigned short mtp_index = profiler_get_index("render", "render_main", _mt_color_render);
    c_mtp_profiler_context profiler_context(mtp_index);

    static long profile_index = profiler_add_new_definition("main_render_view", 0, __MAIN_RENDER_FILE__, 871);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    char pix_event_name[32];
    sprintf_s(pix_event_name, 32, "player_view %d", player_window_index);
    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], pix_event_name);
    }

    c_player_view::set_current(player_view);
    c_view_stack::begin(view_stack, &c_player_view::render_setup);
    structures_context_cache_validate();
    if (player_window_index == 0)
    {
        effects_frame_advance(screenshot_get_frame_update_time_delta());
        effects_frame_advance_gpu(screenshot_get_frame_update_time_delta());
    }
    render_window_reset(player_view->get_player_view_output_user_index());
    c_particle_system::begin_view(player_view->m_output_user_index);
    player_view->create_frame_textures(player_window_index);
    render_prepare_for_window(player_window_index, player_view->get_player_view_output_user_index());
    c_visible_items::clear_all();
    c_visible_items::push_marker();
    player_view->compute_visibility();
    player_view->render();
    c_visible_items::pop_marker();
    c_view_stack::end();
    c_player_view::set_current(NULL);
    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

void main_render_update_loading_screen(void)
{
    if (user_interface_networking_get_start_game_when_ready() && window_manager_get()->get_fading_amount() == 1.0f)
    {
        e_campaign_id campaign_id;
        e_map_id map_id;
        s_level_datum level_data;
        char const * scenario_path;

        user_interface_squad_get_map(&campaign_id, &map_id);
        scenario_path = NULL;
        if (levels_try_and_get_campaign_map(map_id, &level_data))
        {
            scenario_path = level_data.scenario_file;
        }
        if (scenario_path != NULL)
        {
            if (!c_rasterizer_loading_screen::active())
            {
                c_rasterizer_loading_screen::start();
            }
            float completion_remainder = 100.0f;
            unsigned short progress = 0;
            e_session_game_start_error precaching_error;
            e_session_game_start_status precaching_status;
            if (user_interface_get_session_precaching_progress(&progress, &precaching_status, &precaching_error))
            {
                completion_remainder = static_cast<float>(100 - progress);
            }
            c_rasterizer_loading_screen::set_completion_remainder(completion_remainder);
        }
    }
    else if (c_rasterizer_loading_screen::fading_out())
    {
        c_rasterizer_loading_screen::set_completion_remainder(0.0f);
    }
    else if (c_rasterizer_loading_screen::active())
    {
        c_rasterizer_loading_screen::stop();
    }
}

void c_screen_postprocess::accept_edited_settings(void)
{
    x_settings_internal = x_editable_settings;
}

void c_command_buffer_cache::setup_for_frame(void)
{
}

void c_command_buffer_cache::tick(void)
{
}

void c_command_buffer_cache::wait_for_pending_requests(void)
{
}

/* ---------- private code */

static void main_render_sapien(void)
{
    main_render_game();
}

static void main_render_frame_begin(void)
{
    static long profile_index = profiler_add_new_definition("main_render_frame_begin", 0, __MAIN_RENDER_FILE__, 861);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    render_frame_begin();
}

static void compute_frame_instance_light_overlaps(void)
{
    static long profile_index = profiler_add_new_definition("compute_instance_light_overlaps", 0, __MAIN_RENDER_FILE__, 985);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (c_performance_throttles::get_current_performance_throttles()->max_dynamic_lights > 0)
    {
        static long calc_profile_index = profiler_add_new_definition("visibilitty_calculate_instance_light_overlaps", 0, __MAIN_RENDER_FILE__, 989);
        c_profile_instance calc_profile(calc_profile_index);
        if (g_profiler_collection_enabled)
        {
            calc_profile.begin();
        }
        if (c_player_view::last_static_instance_bsp_mask != global_structure_bsp_active_mask_get())
        {
            collision_hierarchy_light_overlaped_instance_bit_vector_compute(NULL, _collision_hierarchy_lights_static);
            c_player_view::last_static_instance_bsp_mask = global_structure_bsp_active_mask_get();
        }
        collision_hierarchy_light_overlaped_instance_bit_vector_compute(&c_player_view::scenario_instance_bit_vector, _collision_hierarchy_lights_dynamic);
    }
    else
    {
        memset(&c_player_view::scenario_instance_bit_vector, 0, sizeof(c_player_view::scenario_instance_bit_vector));
    }
}

static void main_render_game(void)
{
    static long profile_index = profiler_add_new_definition("main_render_game", 5, __MAIN_RENDER_FILE__, 1008);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    c_wait_for_render_thread wait_for_render(__MAIN_RENDER_FILE__, 1012);
    c_player_render_camera_iterator iterator;
    long window_arrangement = iterator.get_window_arrangement();
    long window_num = iterator.get_window_count();
    bool freeze_render_camera = false;
    freeze_render_camera = debug_render_freeze;

    if (!cinematic_in_progress() && !g_disable_input_adjustment)
    {
        observer_adopt_global_update_list();
    }
    main_render_update_loading_screen();
    main_render_process_messages();
    main_render_frame_begin();
    c_cpu_gpu_synchronizer::insert_fence_at_beginning_of_frame();
    texture_cache_update_for_render();

    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "main_render");
    }

    rasterizer_profile_start_element_timer(_rasterizer_profile_element_total);
    c_visible_items::clear_all();
    c_player_view::frame_advance();
    g_command_buffer_cache.setup_for_frame();

    if (!c_rasterizer_loading_screen::suppress_render_scene())
    {
        g_command_buffer_cache.tick();
        c_performance_throttles::update_current_performance_throttles();
        c_screen_postprocess::accept_edited_settings();
        bool widescreen = c_rasterizer::get_is_widescreen();
        compute_frame_instance_light_overlaps();

        for (long player_window_index = 0; player_window_index < window_num; player_window_index++)
        {
            static long view_profile_index = profiler_add_new_definition("render_player_current_view", 0, __MAIN_RENDER_FILE__, 1073);
            c_profile_instance view_profile(view_profile_index);
            if (g_profiler_collection_enabled)
            {
                view_profile.begin();
            }

            {
                c_player_view * setup_view = &c_player_view::x_global_player_views[player_window_index];
                bool valid = iterator.next();
                e_output_user_index output_user_index;
                s_observer_result const * observer_result;
                if (valid)
                {
                    output_user_index = iterator.get_output_user_index();
                    observer_result = iterator.get_observer_result();
                }
                else
                {
                    output_user_index = static_cast<e_output_user_index>(0);
                    observer_result = observer_get_camera(output_user_index);
                }
                assert_decomp(VALID_INDEX(output_user_index, k_number_of_output_users), __MAIN_RENDER_FILE__, 1093);
                setup_view->setup_camera(player_window_index, window_num, window_arrangement, output_user_index, observer_result, freeze_render_camera);
            }

            c_player_view * current_view = &c_player_view::x_global_player_views[player_window_index];
            get_split_screen_player_window(player_window_index, window_num, widescreen);
            if (player_window_index == window_num - 1)
            {
                current_view->m_stall_cpu_to_wait_for_gpu = true;
            }
            else
            {
                current_view->m_stall_cpu_to_wait_for_gpu = false;
            }
            main_render_view(c_player_view::get_view_stack_element(), current_view, player_window_index);
        }

        c_fullscreen_view::render_post_player_views(window_num);
    }

    if (c_rasterizer_loading_screen::active())
    {
        c_rasterizer_loading_screen::render();
    }

    g_command_buffer_cache.wait_for_pending_requests();
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_total);

    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}
