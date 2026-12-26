/* ---------- headers */

#include "omaha\interface\user_interface.h"

#include "omaha\interface\user_interface_internal.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "networkinglib\network_whitelist.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_ui_globals.h"
#include "omaha\input\input.h"
#include "omaha\input\input_xinput.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\gui_screens\scoreboard\gui_screen_scoreboard.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\gui_pregame_setup_manager.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\main\levels.h"
#include "omaha\main\main.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\render\views\split_screen_config.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_map_variant.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface.cpp"

/* ---------- constants */

static long const k_shutdown_quit_to_dashboard_milliseconds = 2000;
static float const k_default_near_clip_plane_distance = 10.0f;
static float const k_default_projection_plane_distance = 100.0f;
static float const k_default_far_clip_plane_distance = 1000.0f;

/* ---------- definitions */

/* ---------- prototypes */

static void user_interface_process_magic_key_combos(void);
static void user_interface_scoreboard_update(void);
static bool user_interface_should_show_console_scoreboard(e_user_interface_show_busy_state * out_show_busy_state);
static void user_interface_update_console_scoreboard(void);

extern void user_interface_content_initialize(void);
extern void user_interface_content_dispose(void);
extern void user_interface_content_initialize_for_new_map(void);
extern void user_interface_content_dispose_from_old_map(void);
extern void user_interface_content_update(void);

extern void user_interface_text_parser_initialize(void);
extern void user_interface_text_parser_dispose(void);

extern void user_interface_messaging_initialize(void);
extern void user_interface_messaging_dispose(void);
extern void user_interface_messaging_initialize_for_new_map(void);
extern void user_interface_messaging_dispose_from_old_map(void);
extern void user_interface_messaging_update(void);

extern void user_interface_controller_initialize(void);
extern void user_interface_controller_dispose(void);
extern void user_interface_controller_update(void);
extern e_controller_index user_interface_controller_get_next_controller(e_controller_index controller_index);

extern void user_interface_networking_initialize(void);
extern void user_interface_networking_dispose(void);
extern void user_interface_networking_initialize_for_new_map(void);
extern void user_interface_networking_dispose_from_old_map(void);
extern void user_interface_networking_update(void);

extern void user_interface_predicted_resources_initialize_for_new_map(void);
extern void user_interface_predicted_resources_dispose_from_old_map(void);

extern void cui_component_descriptions_initialize(void);
extern void cui_property_editors_initialize(void);
extern void cui_debug_initialize(void);
extern void cui_debug_dispose(void);
extern void cui_debug_initialize_for_new_map(void);
extern void cui_debug_dispose_from_old_map(void);

extern void user_interface_player_model_camera_initialize(void);
extern void user_interface_player_model_camera_dispose(void);
extern void user_interface_player_model_camera_initialize_for_new_map(void);
extern void user_interface_player_model_camera_dispose_from_old_map(void);
extern void user_interface_player_model_camera_update(void);

extern void user_interface_exit_experience_initialize(void);
extern void user_interface_exit_experience_dispose(void);
extern void user_interface_exit_experience_initialize_for_new_map(void);
extern void user_interface_exit_experience_dispose_from_old_map(void);
extern void user_interface_exit_experience_update(void);

extern void user_interface_forge_state_initialize(void);
extern void user_interface_forge_state_dispose(void);
extern void user_interface_forge_state_initialize_for_new_map(void);
extern void user_interface_forge_state_dispose_from_old_map(void);
extern void user_interface_forge_state_update(void);

extern void user_interface_challenge_toast_queue_initialize(void);
extern void user_interface_challenge_toast_queue_initialize_for_new_map(void);
extern void user_interface_challenge_toast_queue_dispose_from_old_map(void);
extern void user_interface_challenge_toast_queue_update(void);

extern void film_farm_initialize(void);
extern void film_farm_dispose(void);
extern void film_farm_update(void);

extern bool user_interface_squad_exists(void);
extern long user_interface_interactive_session_get_machine_count(void);
extern bool user_interface_game_ending_writing_stats(void);
extern bool user_interface_xbox_guide_is_active(void);
extern void user_interface_hs_update(void);
extern void user_interface_memory_update(void);
extern void damaged_media_update(void);
extern void saved_game_files_update(void);
extern bool attract_mode_should_start(void);
extern void attract_mode_start(void);
extern void whitelist_enforcement_update(void);

extern bool global_preferences_get_mapeditor_map_variant(c_map_variant * variant);
extern bool global_preferences_set_mapeditor_map_variant(c_map_variant const * variant, s_owned_content_item const & item);

extern long content_get_open_item_count(void);
extern void content_log_open_items(void);

extern bool game_in_progress(void);
extern bool game_is_ui_shell(void);
extern bool game_is_campaign(void);
extern bool game_is_campaign_or_survival(void);
extern bool game_is_finished(void);
extern long game_time_get(void);
extern long game_seconds_to_ticks_round(float seconds);
extern bool cinematic_in_progress(void);
extern bool debugging_system_has_focus(void);
extern void data_mine_flush(void);
extern unsigned long system_milliseconds(void);
extern bool main_game_loaded_map(void);

extern void draw_quad(short_rectangle2d const * bounds, unsigned long color);
extern void interface_get_current_display_settings(short_rectangle2d * bounds, short_rectangle2d * a, short_rectangle2d * b, short_rectangle2d * c);
extern void debug_frame_text_bounds(bool enable);

extern s_user_interface_tag_globals const * user_interface_globals_definition_get(long tag_index);
extern s_user_interface_shared_globals const * user_interface_shared_globals_definition_get(long tag_index);

extern bool sound_xaudio_xenon_get_custom_music_playing(void);
extern void online_guide_set_toast_position(e_online_guide_toast_position toast_position);

extern void create_and_upload_bug_files_auto_name(bool flag);
extern bool game_is_synchronous_networking(void);
extern void trace_next_frame_to_file(long thread, char const * filename);
extern void debug_menu_open(void);
extern void debug_menu_seek_to_menu(char const * name);
extern void game_engine_debug_spawn_influencers_rotate_target(void);

extern "C" unsigned long XContentCrossTitleLaunchImage(unsigned long user_index, _XCONTENT_DATA const * content_data, char const * path);
extern void shell_flush_utility_drive(void);
extern bool network_session_interface_is_selecting_new_host(void);
extern bool network_session_interface_is_connecting_to_new_host(void);
extern bool simulation_starting_up(void);
extern bool simulation_in_progress(void);
extern bool simulation_should_show_synchronous_halt_screen(void);
extern bool network_life_cycle_should_show_scoreboard_during_start_game(void);

/* ---------- globals */

extern bool render_debug_pix_events;
extern unsigned long g_rasterizer_profile_pix_colors[];
extern bool g_network_status_channel_manager;
extern bool g_network_status_sessions;
extern bool g_network_status_update_queues;

extern bool g_use_command_buffers;
extern bool g_debug_show_missing_hi_res_textures;

e_alpha_configuration_ui_level g_user_interface_alpha_locked_down_state = static_cast<e_alpha_configuration_ui_level>(NONE);
bool g_eula_accepted = true;
long g_user_interface_alpha_custom_games_enabled = 1;
float g_ui_time_scale = 1.0f;
long g_fake_precache_percentage = NONE;
long g_gui_network_force_error_index = NONE;
long g_gui_network_force_warning_index = NONE;
bool g_user_interface_is_alpha = false;
bool g_gui_debug_text_bounds = false;
bool g_gui_debug_bitmap_bounds = false;
bool g_gui_debug_model_bounds = false;
float g_ui_time_step = 0.0f;
bool g_gui_debug_list_item_bounds = false;
bool g_gui_debug_list_bounds = false;
bool g_gui_debug_group_bounds = false;
bool g_gui_debug_screen_bounds = false;

static s_user_interface_globals g_user_interface_globals;

/* ---------- inline helpers */

s_content_cross_title_enumeration_result::s_content_cross_title_enumeration_result(void) :
    platform_handle(),
    title_id(0)
{
}

s_user_interface_globals::s_user_interface_globals(void) :
    m_flags(),
    m_reload_from_persistent_storage_controller_at_next_map_load(),
    m_current_milliseconds(),
    m_last_event_handled_milliseconds(),
    m_last_scenario_load_time_milliseconds(),
    m_selected_campaign_id(),
    m_selected_campaign_map_id(),
    m_selected_campaign_difficulty(),
    m_music_manager(),
    m_last_fancy_render_time(),
    shutdown_content_cross_title_enumeration_result()
{
}

s_user_interface_globals::~s_user_interface_globals(void)
{
}

/* ---------- public code */

void user_interface_initialize(void)
{
    user_interface_content_initialize();
    user_interface_text_parser_initialize();
    user_interface_messaging_initialize();
    window_manager_get()->initialize();
    user_interface_error_manager_get()->initialize();
    g_user_interface_globals.m_flags = 0L;
    g_user_interface_globals.m_reload_from_persistent_storage_controller_at_next_map_load = static_cast<long>(NONE);
    user_interface_controller_initialize();
    g_user_interface_globals.m_selected_campaign_id = static_cast<long>(_campaign_id_none);
    g_user_interface_globals.m_selected_campaign_map_id = static_cast<long>(_map_id_none);
    g_user_interface_globals.m_selected_campaign_difficulty = static_cast<long>(NONE);
    g_user_interface_globals.m_last_fancy_render_time = 0L;
    g_user_interface_globals.m_user_interface_shutdown_start_time = -1;
    g_user_interface_globals.m_cross_title_launch_type = _cross_title_launch_none;
    g_user_interface_globals.shutdown_content_cross_title_enumeration_result = s_content_cross_title_enumeration_result();
    g_user_interface_globals.m_active_user_count = 0;
    g_user_interface_globals.m_campaign_custom_music_warning_shown = false;
    user_interface_networking_initialize();
    user_interface_set_storage_device_selection_deferred(true);
    cui_component_descriptions_initialize();
    cui_property_editors_initialize();
    cui_debug_initialize();
    user_interface_player_model_camera_initialize();
    user_interface_exit_experience_initialize();
    user_interface_forge_state_initialize();
    user_interface_challenge_toast_queue_initialize();
    film_farm_initialize();
}

void user_interface_dispose(void)
{
    cui_debug_dispose();
    user_interface_networking_dispose();
    user_interface_controller_dispose();
    user_interface_error_manager_get()->dispose();
    window_manager_get()->dispose();
    user_interface_messaging_dispose();
    user_interface_text_parser_dispose();
    user_interface_content_dispose();
    user_interface_player_model_camera_dispose();
    user_interface_exit_experience_dispose();
    user_interface_forge_state_dispose();
    film_farm_dispose();
    user_interface_exit_experience_dispose();
}

void user_interface_initialize_for_new_map(void)
{
    user_interface_predicted_resources_initialize_for_new_map();
    user_interface_content_initialize_for_new_map();
    user_interface_messaging_initialize_for_new_map();
    user_interface_error_manager_get()->initialize_for_new_map();
    window_manager_get()->initialize_for_new_map();
    g_user_interface_globals.m_last_scenario_load_time_milliseconds = static_cast<long>(user_interface_milliseconds());
    g_user_interface_globals.m_last_fancy_render_time = 0L;
    user_interface_update_toast_position();
    user_interface_networking_initialize_for_new_map();
    cui_debug_initialize_for_new_map();
    user_interface_player_model_camera_initialize_for_new_map();
    user_interface_exit_experience_initialize_for_new_map();

    if (user_interface_squad_exists() &&
        user_interface_squad_get_ui_game_mode() == _gui_game_mode_map_editor_lobby &&
        !user_interface_squad_local_peer_is_leader())
    {
        c_map_variant variant;
        if (global_preferences_get_mapeditor_map_variant(&variant))
        {
            global_preferences_set_mapeditor_map_variant(&variant, s_owned_content_item());
        }
    }

    user_interface_forge_state_initialize_for_new_map();
    user_interface_challenge_toast_queue_initialize_for_new_map();

    if (content_get_open_item_count() != 0)
    {
        generate_event(_event_warning, "content: %d items open on initialize_for_new_map.", content_get_open_item_count());
        content_log_open_items();
    }
}

void user_interface_dispose_from_old_map(void)
{
    cui_debug_dispose_from_old_map();
    user_interface_messaging_dispose_from_old_map();
    user_interface_error_manager_get()->dispose_from_old_map();
    window_manager_get()->dispose_from_old_map();
    g_user_interface_globals.m_music_manager.reset();
    user_interface_networking_dispose_from_old_map();
    user_interface_content_dispose_from_old_map();
    user_interface_predicted_resources_dispose_from_old_map();
    user_interface_challenge_toast_queue_dispose_from_old_map();
    user_interface_player_model_camera_dispose_from_old_map();
    user_interface_exit_experience_dispose_from_old_map();
    user_interface_forge_state_dispose_from_old_map();
}

void input_disable_claw_button_combos(bool disable)
{
    g_user_interface_globals.m_disable_claw_button_combo_actions = disable;
}

void user_interface_time_step(float time_step)
{
    g_ui_time_step = time_step;
}

void user_interface_update_toast_position(void)
{
    e_online_guide_toast_position toast_position =
        game_is_ui_shell() ? _toast_position_bottom_center :
        cinematic_in_progress() ? _toast_position_top_right :
        (user_interface_get_local_user_window_count() > 1 ? _toast_position_top_right : _toast_position_bottom_center);
    online_guide_set_toast_position(toast_position);
}

void user_interface_update(float shell_seconds_elapsed)
{
    static long s_profile_definition_index = profiler_add_new_definition(
        "user_interface_update",
        4,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        454);
    c_profile_instance profile_instance(s_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    shell_seconds_elapsed *= g_ui_time_scale;
    shell_seconds_elapsed += g_ui_time_step;
    g_ui_time_step = 0.0f;
    g_user_interface_globals.m_current_milliseconds += static_cast<long>(shell_seconds_elapsed * 1000.0f);

    unsigned long current_milliseconds = user_interface_milliseconds();
    long window_count = user_interface_get_local_user_window_count();
    bool active_user_count_changed = g_user_interface_globals.m_active_user_count != window_count;
    g_user_interface_globals.m_active_user_count = window_count;

    damaged_media_update();
    user_interface_memory_update();

    if (game_in_progress())
    {
        if (!debugging_system_has_focus())
        {
            user_interface_controller_update();
        }
        saved_game_files_update();
        user_interface_messaging_update();
        user_interface_scoreboard_update();
        user_interface_content_update();
        window_manager_get()->update(current_milliseconds);
        user_interface_error_manager_get()->update(current_milliseconds);
        c_gui_pregame_setup_manager::get()->update();
        user_interface_challenge_toast_queue_update();
        film_farm_update();
        user_interface_networking_update();
        user_interface_process_magic_key_combos();
        user_interface_exit_experience_update();
        user_interface_forge_state_update();
        whitelist_enforcement_update();

        if (user_interface_xbox_guide_is_active())
        {
            user_interface_non_idle_event_occured();
        }
        if (attract_mode_should_start())
        {
            attract_mode_start();
        }
        g_user_interface_globals.m_music_manager.update();

        if (game_is_ui_shell() && user_interface_should_render_fancy())
        {
            g_user_interface_globals.m_last_fancy_render_time = static_cast<long>(current_milliseconds);
        }

        if (game_is_ui_shell())
        {
            if (active_user_count_changed)
            {
                user_interface_update_toast_position();
            }
            if (user_interface_squad_exists() && user_interface_squad_get_ui_game_mode() == _gui_game_mode_campaign_lobby)
            {
                user_interface_show_campaign_custom_music_warning_if_needed(NULL);
            }
            user_interface_player_model_camera_update();
            user_interface_hs_update();
        }
        else if (game_is_campaign())
        {
            user_interface_show_campaign_custom_music_warning_if_needed(NULL);
        }
    }

    if (g_user_interface_globals.m_user_interface_shutdown_start_time != NONE)
    {
        if (system_milliseconds() > static_cast<unsigned long>(g_user_interface_globals.m_user_interface_shutdown_start_time + k_shutdown_quit_to_dashboard_milliseconds))
        {
            data_mine_flush();
            shell_flush_utility_drive();
            c_wait_for_render_thread wait_for_render(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 562);
            c_rasterizer::get_device()->Suspend();

            switch (g_user_interface_globals.m_cross_title_launch_type)
            {
            case _cross_title_launch_dashboard:
                XLaunchNewImage(NULL, 0);
                break;

            case _cross_title_launch_image:
                assert_tag_debug_untracked_jul_11_2011(572, g_user_interface_globals.shutdown_content_cross_title_enumeration_result.platform_handle.is_valid());
                XContentCrossTitleLaunchImage(255, g_user_interface_globals.shutdown_content_cross_title_enumeration_result.platform_handle.content_data.get_const(), "default.xex");
                break;
            }

            c_rasterizer::get_device()->Resume();
            g_user_interface_globals.m_user_interface_shutdown_start_time = -1;
            g_user_interface_globals.m_cross_title_launch_type = _cross_title_launch_none;
            g_user_interface_globals.shutdown_content_cross_title_enumeration_result = s_content_cross_title_enumeration_result();
        }
    }
}

void user_interface_render_begin(e_surface render_surface)
{
    c_rasterizer_states::begin_high_quality_blend();
    c_surface::set(0, render_surface);
    c_surface::set(1, static_cast<e_surface>(0));
}

void user_interface_render_end(void)
{
}

void user_interface_render(
    e_controller_index controller,
    e_output_user_index user_index,
    e_window_index window,
    short_rectangle2d const * viewport_bounds,
    long rasterizer_render_surface,
    bool is_screenshot)
{
    static_cast<void>(controller);

    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[0], "user_interface_render");
    }

    static long s_profile_definition_index = profiler_add_new_definition(
        "user_interface_render",
        4,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        620);
    c_profile_instance profile_instance(s_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    user_interface_render_begin(static_cast<e_surface>(rasterizer_render_surface));

    if (window >= 0 && window < k_number_of_render_windows)
    {
        window_manager_get()->render(
            static_cast<e_surface>(rasterizer_render_surface),
            window,
            user_index,
            viewport_bounds,
            is_screenshot);
    }

    if (window == _console_window)
    {
        g_user_interface_globals.m_music_manager.render();

        if (g_user_interface_globals.m_flags.test_bit(s_user_interface_globals::_render_title_safe_bounds_bit))
        {
            s_safe_bounds const k_safe_bounds[4] =
            {
                { 0.0f, 0xFFFF0000 },
                { 0.05f, 0xFFFF7F00 },
                { 0.075f, 0xFFFFFF00 },
                { 0.1f, 0xFF00FF00 }
            };

            short_rectangle2d render_bounds;
            interface_get_current_display_settings(&render_bounds, NULL, NULL, NULL);
            float render_bounds_height = static_cast<float>(render_bounds.y1 - render_bounds.y0);
            float render_bounds_width = static_cast<float>(render_bounds.x1 - render_bounds.x0);

            for (long index = 0; index < sizeof(k_safe_bounds) / sizeof(k_safe_bounds[0]); index++)
            {
                s_safe_bounds const * safe_bounds = &k_safe_bounds[index];
                int16_point2d points[5];
                points[0].x = static_cast<short>(safe_bounds->fraction * render_bounds_width);
                points[0].y = static_cast<short>(safe_bounds->fraction * render_bounds_height);
                points[1].x = static_cast<short>(safe_bounds->fraction * render_bounds_width);
                points[1].y = static_cast<short>((1.0f - safe_bounds->fraction) * render_bounds_height - 1.0f);
                points[2].x = static_cast<short>((1.0f - safe_bounds->fraction) * render_bounds_width - 1.0f);
                points[2].y = static_cast<short>((1.0f - safe_bounds->fraction) * render_bounds_height - 1.0f);
                points[3].x = static_cast<short>((1.0f - safe_bounds->fraction) * render_bounds_width - 1.0f);
                points[3].y = static_cast<short>(safe_bounds->fraction * render_bounds_height);
                points[4].x = static_cast<short>(safe_bounds->fraction * render_bounds_width);
                points[4].y = static_cast<short>(safe_bounds->fraction * render_bounds_height);
                c_rasterizer_dynamic_geometry::draw_debug_linestrip2d(points, 5, safe_bounds->color);
            }
        }
    }

    user_interface_render_end();

    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

void user_interface_render_quad_in_window(short_rectangle2d const * bounds, unsigned long color)
{
    short_rectangle2d rect = *bounds;
    draw_quad(&rect, color);
}

void user_interface_render_quad_in_viewport(short_rectangle2d const * viewport_bounds, unsigned long color)
{
    short_rectangle2d rect = *viewport_bounds;
    offset_rectangle2d(&rect, -rect.x0, -rect.y0);
    draw_quad(&rect, color);
}

bool user_interface_non_dead_cam_active_for_game_player_controller(e_controller_index controller_index)
{
    static_cast<void>(controller_index);
    return false;
}

bool user_interface_requests_unlocked_framerate(void)
{
    bool result = false;
    return result;
}

void user_interface_get_projection_plane_distances(float * near_clip_plane_distance, float * projection_plane_distance, float * far_clip_plane_distance)
{
    assert_tag_debug_untracked_jul_11_2011(757, near_clip_plane_distance!=NULL);
    assert_tag_debug_untracked_jul_11_2011(758, projection_plane_distance!=NULL);
    assert_tag_debug_untracked_jul_11_2011(759, far_clip_plane_distance!=NULL);

    s_user_interface_shared_globals const * ui_globals = user_interface_shared_tag_globals_try_and_get();
    *near_clip_plane_distance = ui_globals != NULL ? ui_globals->near_clip_plane_distance : k_default_near_clip_plane_distance;
    *projection_plane_distance = ui_globals != NULL ? ui_globals->projection_plane_distance : k_default_projection_plane_distance;
    *far_clip_plane_distance = ui_globals != NULL ? ui_globals->far_clip_plane_distance : k_default_far_clip_plane_distance;
}

s_user_interface_tag_globals const * user_interface_tag_globals_try_and_get(void)
{
    c_game_tag_defense_push_scope game_tag_defense(false);
    s_user_interface_tag_globals const * tag_globals = NULL;

    scenario const * current_scenario = global_scenario_try_and_get();
    if (current_scenario != NULL)
    {
        s_game_globals const * game_globals = scenario_get_game_globals();
        if (game_globals != NULL)
        {
            s_game_globals_interface_tag_references const * interface_tags =
                game_globals->interface_tag_references.count != 0
                ? static_cast<s_game_globals_interface_tag_references const *>(tag_block_get_element_with_size(&game_globals->interface_tag_references, 0, sizeof(s_game_globals_interface_tag_references)))
                : NULL;
            if (interface_tags != NULL)
            {
                long tag_index;
                switch (static_cast<e_scenario_type>(current_scenario->type))
                {
                case _scenario_type_main_menu:
                    tag_index = interface_tags->mainmenu_ui_globals.index;
                    break;
                case _scenario_type_solo:
                    tag_index = interface_tags->singleplayer_ui_globals.index;
                    break;
                case _scenario_type_multiplayer:
                    tag_index = interface_tags->multiplayer_ui_globals.index;
                    break;
                default:
                    tag_index = NONE;
                    break;
                }

                if (tag_index != NONE)
                {
                    tag_globals = user_interface_globals_definition_get(tag_index);
                }
            }
        }
    }

    return tag_globals;
}

s_user_interface_shared_globals const * user_interface_shared_tag_globals_try_and_get(void)
{
    s_user_interface_shared_globals const * result = NULL;
    if (main_game_loaded_map())
    {
        c_game_tag_defense_push_scope game_tag_defense(false);
        s_user_interface_tag_globals const * tag_globals = user_interface_tag_globals_try_and_get();
        if (tag_globals != NULL && tag_globals->shared_globals.index != NONE)
        {
            result = user_interface_shared_globals_definition_get(tag_globals->shared_globals.index);
        }
    }
    return result;
}

void user_interface_enter_game_shell(void)
{
    user_interface_non_idle_event_occured();
}

void user_interface_set_selected_campaign_id(e_campaign_id campaign_id)
{
    g_user_interface_globals.m_selected_campaign_id = static_cast<long>(campaign_id);
}

void user_interface_set_selected_campaign_map_id(e_map_id map_id)
{
    g_user_interface_globals.m_selected_campaign_map_id = static_cast<long>(map_id);
}

#define USER_INTERFACE_MAX(a, b) ((a) > (b) ? (a) : (b))
#define USER_INTERFACE_MIN(a, b) ((a) < (b) ? (a) : (b))

void user_interface_set_selected_campaign_difficulty(long difficulty)
{
    g_user_interface_globals.m_selected_campaign_difficulty =
        USER_INTERFACE_MIN(USER_INTERFACE_MAX(difficulty, 0), k_campaign_difficulty_levels_count - 1);
}

void user_interface_set_reload_from_persistent_storage(e_controller_index controller_index)
{
    g_user_interface_globals.m_reload_from_persistent_storage_controller_at_next_map_load = static_cast<long>(controller_index);
}

e_campaign_id user_interface_get_selected_campaign_id(void)
{
    return static_cast<e_campaign_id>(g_user_interface_globals.m_selected_campaign_id.peek());
}

e_map_id user_interface_get_selected_campaign_map_id(void)
{
    return static_cast<e_map_id>(g_user_interface_globals.m_selected_campaign_map_id.peek());
}

long user_interface_get_selected_campaign_difficulty(void)
{
    return g_user_interface_globals.m_selected_campaign_difficulty;
}

e_controller_index user_interface_get_reload_from_persistent_storage(void)
{
    return static_cast<e_controller_index>(g_user_interface_globals.m_reload_from_persistent_storage_controller_at_next_map_load.peek());
}

char * user_interface_get_selected_campaign_path(char * path, long maximum_characters)
{
    s_level_datum level_data;
    e_map_id map_id = user_interface_get_selected_campaign_map_id();
    if (levels_try_and_get_campaign_map(map_id, &level_data))
    {
        csstrnzcpy(path, level_data.scenario_file, static_cast<size_t>(maximum_characters));
    }
    else
    {
        generate_event(_event_error, "couldn't retrieve single-player level");
    }
    return path;
}

void debug_enable_text_bounds(bool enable)
{
    debug_frame_text_bounds(enable);
}

void debug_render_title_safe_bounds(bool enable)
{
    g_user_interface_globals.m_flags.set_bit(s_user_interface_globals::_render_title_safe_bounds_bit, enable);
}

void set_debug_frame_element_bounds(bool enable)
{
    g_user_interface_globals.m_flags.set_bit(s_user_interface_globals::_display_element_bounds_bit, enable);
}

bool get_debug_frame_element_bounds(void)
{
    return g_user_interface_globals.m_flags.test_bit(s_user_interface_globals::_display_element_bounds_bit);
}

bool get_is_alpha_version(void)
{
    return g_user_interface_is_alpha;
}

bool get_alpha_is_locked_down(void)
{
    e_alpha_configuration_ui_level ui_level = static_cast<e_alpha_configuration_ui_level>(get_network_configuration().sub_186C.m_u32_1870);
    if (g_user_interface_alpha_locked_down_state != NONE)
    {
        ui_level = g_user_interface_alpha_locked_down_state;
    }
    return get_is_alpha_version() && (ui_level == _alpha_ui_level_locked || !g_eula_accepted);
}

bool get_alpha_is_external_beta(void)
{
    e_alpha_configuration_ui_level ui_level = static_cast<e_alpha_configuration_ui_level>(get_network_configuration().sub_186C.m_u32_1870);
    if (g_user_interface_alpha_locked_down_state != NONE)
    {
        ui_level = g_user_interface_alpha_locked_down_state;
    }
    return get_is_alpha_version() && (ui_level == _alpha_ui_level_locked || ui_level == _alpha_ui_level_external_beta || !g_eula_accepted);
}

bool get_alpha_is_internal_beta(void)
{
    e_alpha_configuration_ui_level ui_level = static_cast<e_alpha_configuration_ui_level>(get_network_configuration().sub_186C.m_u32_1870);
    if (g_user_interface_alpha_locked_down_state != NONE)
    {
        ui_level = g_user_interface_alpha_locked_down_state;
    }
    return get_is_alpha_version() && (ui_level == _alpha_ui_level_locked || ui_level == _alpha_ui_level_external_beta || ui_level == _alpha_ui_level_internal_beta || !g_eula_accepted);
}

bool get_alpha_eula_accepted(void)
{
    bool eula_accepted = false;
    if (!get_is_alpha_version() || g_eula_accepted)
    {
        eula_accepted = true;
    }
    return eula_accepted;
}

bool get_alpha_custom_games_disabled(void)
{
    bool disabled = false;
    if (get_is_alpha_version() && get_alpha_is_internal_beta() && !network_configuration_custom_games_enabled())
    {
        disabled = true;
    }
    else if (!get_alpha_eula_accepted())
    {
        disabled = true;
    }
    return disabled;
}

bool can_use_claws(void)
{
    bool claws_restricted = false;
    bool result = !claws_restricted || network_whitelist_get_permitted_activities().test(_restricted_activity_2);
    return result;
}

e_alpha_configuration_ui_level get_alpha_locked_down_state(void)
{
    e_alpha_configuration_ui_level ui_level = _alpha_ui_level_main;
    if (get_is_alpha_version())
    {
        ui_level = static_cast<e_alpha_configuration_ui_level>(get_network_configuration().sub_186C.m_u32_1870);
        if (g_user_interface_alpha_locked_down_state != NONE)
        {
            ui_level = g_user_interface_alpha_locked_down_state;
        }
        if (!get_alpha_eula_accepted())
        {
            ui_level = _alpha_ui_level_locked;
        }
    }
    return ui_level;
}

void user_interface_prepare_for_tag_reload(void)
{
    window_manager_get()->prepare_for_tag_reload();
}

void user_interface_recover_from_tag_load(void)
{
}

unsigned long user_interface_milliseconds(void)
{
    return static_cast<unsigned long>(g_user_interface_globals.m_current_milliseconds.peek());
}

unsigned long user_interface_milliseconds_at_last_event(void)
{
    return static_cast<unsigned long>(g_user_interface_globals.m_last_event_handled_milliseconds.peek());
}

void user_interface_non_idle_event_occured(void)
{
    g_user_interface_globals.m_last_event_handled_milliseconds = static_cast<long>(user_interface_milliseconds());
}

long controller_mask_from_controller(e_controller_index controller_index)
{
    long controller_mask = NONE;
    if (controller_index >= 0 && controller_index <= (k_number_of_controllers - 1))
    {
        controller_mask = 1 << controller_index;
    }
    return controller_mask;
}

long user_interface_get_main_menu_music_fade_time_milliseconds(void)
{
    return c_user_interface_main_menu_music::get_fade_time();
}

void user_interface_music_manager_toggle_debug_render_music_state(bool rendering_active)
{
    g_user_interface_globals.m_music_manager.set_render_debug_enabled(rendering_active);
}

void c_user_interface_main_menu_music::set_render_debug_enabled(bool enabled)
{
    m_render_debug_enabled = enabled;
}

void user_interface_main_menu_music_initialize_for_saved_game(long game_state_proc_flags)
{
    static_cast<void>(game_state_proc_flags);
    g_user_interface_globals.m_music_manager.reset();
}

bool user_interface_should_render_fancy(void)
{
    bool render_fancy = true;
    return render_fancy;
}

void user_interface_set_bad_download_flag(bool flag)
{
    g_user_interface_globals.m_flags.set_bit(s_user_interface_globals::_bad_download_bit, flag);
}

bool user_interface_get_bad_download_flag(void)
{
    return g_user_interface_globals.m_flags.test_bit(s_user_interface_globals::_bad_download_bit);
}

bool user_interface_should_render_at_origin(void)
{
    return !user_interface_should_render_fancy() &&
        (user_interface_milliseconds() - static_cast<unsigned long>(g_user_interface_globals.m_last_fancy_render_time.peek())) >= 200;
}

unsigned __int64 user_interface_get_player_hash_bits(e_controller_index controller_index, long bit_count)
{
    unsigned __int64 result = 0xCAFEBEEFCAFEBEEFULL;
    c_controller_interface * controller = controller_get(controller_index);
    if (controller != NULL)
    {
        result = controller->get_hash_bits(bit_count);
    }
    return result;
}

void user_interface_get_number_of_render_windows(e_output_user_index user_index, long * horizontal_window_count, long * vertical_window_count)
{
    long window_count = user_interface_get_local_user_window_count();
    if (window_count > 1)
    {
        e_window_index window_index = user_interface_get_window_for_local_output_user(user_index);
        if (window_index < 0 || window_index >= window_count)
        {
            window_index = _player_window_first;
        }
        s_splitscreen_view_config const * config = c_splitscreen_config::get_view_bounds(window_index, window_count, c_rasterizer::get_is_widescreen());
        *horizontal_window_count = (config->right - config->left) > 0.5f ? 1 : 2;
        *vertical_window_count = (config->bottom - config->top) > 0.5f ? 1 : 2;
    }
    else
    {
        *horizontal_window_count = 1;
        *vertical_window_count = 1;
    }
}

void user_interface_set_storage_device_selection_deferred(bool defer)
{
    g_user_interface_globals.m_flags.set_bit(s_user_interface_globals::_defer_storage_device_selector_ui_bit, defer);
}

bool user_interface_get_storage_device_selection_deferred(void)
{
    return g_user_interface_globals.m_flags.test_bit(s_user_interface_globals::_defer_storage_device_selector_ui_bit);
}

void user_interface_shut_down(void)
{
    if (g_user_interface_globals.m_user_interface_shutdown_start_time == NONE)
    {
        g_user_interface_globals.m_user_interface_shutdown_start_time = static_cast<long>(system_milliseconds());
        g_user_interface_globals.m_cross_title_launch_type = _cross_title_launch_dashboard;
    }
}

void user_interface_launch_cross_title_image(s_content_cross_title_enumeration_result const & result)
{
    if (g_user_interface_globals.m_user_interface_shutdown_start_time == NONE)
    {
        g_user_interface_globals.m_user_interface_shutdown_start_time = static_cast<long>(system_milliseconds());
        g_user_interface_globals.m_cross_title_launch_type = _cross_title_launch_image;
        g_user_interface_globals.shutdown_content_cross_title_enumeration_result = result;
    }
}

bool user_interface_is_shutting_down(void)
{
    return g_user_interface_globals.m_user_interface_shutdown_start_time != NONE;
}

void user_interface_show_campaign_custom_music_warning_if_needed(bool * out_warning_was_shown)
{
    if (out_warning_was_shown != NULL)
    {
        *out_warning_was_shown = false;
    }
    if (!g_user_interface_globals.m_campaign_custom_music_warning_shown)
    {
        bool custom_music_playing = false;
        custom_music_playing = sound_xaudio_xenon_get_custom_music_playing();
        if (custom_music_playing)
        {
            user_interface_error_manager_get()->post_error(0x000400A9, static_cast<e_controller_index>(255), false);
            g_user_interface_globals.m_campaign_custom_music_warning_shown = true;
            if (out_warning_was_shown != NULL)
            {
                *out_warning_was_shown = true;
            }
        }
    }
}

long user_interface_find_pgcr_incident(long incident_id)
{
    long result = NONE;
    s_user_interface_shared_globals const * shared_globals = user_interface_shared_tag_globals_try_and_get();
    if (shared_globals != NULL)
    {
        for (long index = 0; index < shared_globals->pgcr_incidents.count; index++)
        {
            s_cui_pgcr_incident const * incident = static_cast<s_cui_pgcr_incident const *>(
                tag_block_get_element_with_size(&shared_globals->pgcr_incidents, index, sizeof(s_cui_pgcr_incident)));
            if (incident->incident_name == incident_id)
            {
                result = index;
            }
        }
    }
    return result;
}

s_cui_pgcr_incident const * user_interface_get_pgcr_incident(long index)
{
    s_cui_pgcr_incident const * result = NULL;
    s_user_interface_shared_globals const * shared_globals = user_interface_shared_tag_globals_try_and_get();
    if (shared_globals != NULL && index >= 0 && index < shared_globals->pgcr_incidents.count)
    {
        result = static_cast<s_cui_pgcr_incident const *>(
            tag_block_get_element_with_size(&shared_globals->pgcr_incidents, index, sizeof(s_cui_pgcr_incident)));
    }
    return result;
}

/* ---------- private code */

static void user_interface_scoreboard_update(void)
{
    user_interface_update_console_scoreboard();
    for (e_controller_index controller_index = first_controller();
        controller_index < k_number_of_controllers;
        controller_index++)
    {
        if (!controller_get(controller_index)->in_use() && !user_interface_should_show_console_scoreboard(NULL))
        {
            c_gui_screen_scoreboard::hide_scoreboard(controller_index);
        }
    }
}

static bool user_interface_should_show_console_scoreboard(e_user_interface_show_busy_state * out_show_busy_state)
{
    bool result = false;
    bool show_console_scoreboard = game_in_progress() && !game_is_ui_shell();
    if (game_is_campaign_or_survival())
    {
        show_console_scoreboard = show_console_scoreboard && user_interface_interactive_session_get_machine_count() > 1;
    }

    if (show_console_scoreboard)
    {
        e_user_interface_show_busy_state busy_state = _user_interface_show_busy_state_none;
        if (network_session_interface_is_selecting_new_host())
        {
            busy_state = _user_interface_show_busy_state_selecting_new_host;
        }
        else if (network_session_interface_is_connecting_to_new_host())
        {
            busy_state = _user_interface_show_busy_state_connecting_to_new_host;
        }
        else if (simulation_starting_up() && user_interface_interactive_session_get_machine_count() > 1)
        {
            busy_state = _user_interface_show_busy_state_start_game;
        }
        else if (user_interface_game_ending_writing_stats())
        {
            busy_state = _user_interface_show_busy_state_end_game_writing_stats;
        }
        else if (!simulation_in_progress() && user_interface_interactive_session_get_machine_count() > 1)
        {
            busy_state = _user_interface_show_busy_state_other;
        }
        else if (simulation_should_show_synchronous_halt_screen())
        {
            busy_state = _user_interface_show_busy_state_loading;
        }
        else if (network_life_cycle_should_show_scoreboard_during_start_game())
        {
            busy_state = _user_interface_show_busy_state_simulation_paused;
        }

        if (out_show_busy_state != NULL)
        {
            *out_show_busy_state = busy_state;
        }

        if (game_is_finished() && !game_is_campaign())
        {
            if (g_user_interface_globals.m_show_game_end_scoreboard_at_game_time == 0x7FFFFFFF)
            {
                g_user_interface_globals.m_show_game_end_scoreboard_at_game_time = game_time_get() + game_seconds_to_ticks_round(1.0f);
            }
        }
        else
        {
            g_user_interface_globals.m_show_game_end_scoreboard_at_game_time = 0x7FFFFFFF;
        }

        result = game_time_get() >= g_user_interface_globals.m_show_game_end_scoreboard_at_game_time ||
            busy_state != _user_interface_show_busy_state_none;
    }

    return result;
}

static void user_interface_update_console_scoreboard(void)
{
    c_gui_screen_scoreboard::update_scoreboard_alpha(static_cast<e_controller_index>(255));
    if (user_interface_should_show_console_scoreboard(NULL))
    {
        c_cui_screen_widget * scoreboard_screen = cui_screen_manager_get()->get_active_in_category(_console_window, _cui_screen_category_scoreboard);
        bool has_next_sibling = false;
        if (scoreboard_screen != NULL && scoreboard_screen->get_next_sibling() != NULL)
        {
            has_next_sibling = true;
        }
        if (!has_next_sibling)
        {
            c_gui_screen_scoreboard::show_scoreboard(static_cast<e_controller_index>(255), false);
        }
    }
    else
    {
        c_gui_screen_scoreboard::hide_scoreboard(static_cast<e_controller_index>(255));
    }
}

static void user_interface_process_magic_key_combos(void)
{
    if (!g_user_interface_globals.m_disable_claw_button_combo_actions)
    {
        static bool s_left_shoulder_last_pressed[k_number_of_controllers] = {};
        static bool s_right_shoulder_last_pressed[k_number_of_controllers] = {};
        static long s_claw_detonator_count[k_number_of_controllers] = {};
        static long s_left_trace_detonator_count[k_number_of_controllers] = {};
        static long s_right_trace_detonator_count[k_number_of_controllers] = {};
        static long s_migration_count[k_number_of_controllers] = {};
        static long s_skip_migration_count[k_number_of_controllers] = {};

        for (e_controller_index controller_index = user_interface_controller_get_next_controller(k_no_controller);
            controller_index != k_no_controller;
            controller_index = user_interface_controller_get_next_controller(controller_index))
        {
            gamepad_state const * gamepad_status = input_get_gamepad_state(static_cast<short>(controller_index));
            if (gamepad_status == NULL)
            {
                continue;
            }
            if (gamepad_status->button_frames[_gamepad_binary_button_left_thumb] == 0 ||
                gamepad_status->button_frames[_gamepad_binary_button_right_thumb] == 0)
            {
                continue;
            }

            bool left_shoulder_released = false;
            bool right_shoulder_released = false;

            if (gamepad_status->button_frames[_gamepad_binary_button_left_bumper] != 0)
            {
                s_left_shoulder_last_pressed[controller_index] = true;
            }
            else if (s_left_shoulder_last_pressed[controller_index] == true)
            {
                s_left_shoulder_last_pressed[controller_index] = false;
                left_shoulder_released = true;
            }

            if (gamepad_status->button_frames[_gamepad_binary_button_right_bumper] != 0)
            {
                s_right_shoulder_last_pressed[controller_index] = true;
            }
            else if (s_right_shoulder_last_pressed[controller_index] == true)
            {
                s_right_shoulder_last_pressed[controller_index] = false;
                right_shoulder_released = true;
            }

            bool bug_button_combo = false;
            bool debug_network_status_combo = false;
            bool thread_trace_combo = false;
            bool force_host_migration_combo = false;
            bool insert_marker_combo = false;
            bool rotate_spawn_target_combo = false;
            bool missing_hi_res_textures_combo = false;

            if (can_use_claws())
            {
                bug_button_combo =
                    gamepad_status->button_frames[_gamepad_analog_button_left_trigger] != 0 &&
                    gamepad_status->button_frames[_gamepad_analog_button_right_trigger] != 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_up] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_down] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_left] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_right] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_start] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_back] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_a] == 0 &&
                    (gamepad_status->button_frames[_gamepad_binary_button_b] != 0 ||
                    gamepad_status->button_frames[_gamepad_binary_button_x] != 0 ||
                    gamepad_status->button_frames[_gamepad_binary_button_y] != 0);
            }

            if (can_use_claws())
            {
                debug_network_status_combo =
                    gamepad_status->button_frames[_gamepad_analog_button_left_trigger] == 0 &&
                    gamepad_status->button_frames[_gamepad_analog_button_right_trigger] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_up] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_down] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_left] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_right] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_start] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_back] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_a] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_b] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_x] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_y] != 0;
                thread_trace_combo =
                    gamepad_status->button_frames[_gamepad_analog_button_left_trigger] != 0 &&
                    gamepad_status->button_frames[_gamepad_analog_button_right_trigger] != 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_up] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_down] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_left] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_right] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_start] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_back] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_a] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_b] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_x] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_y] == 0;
                force_host_migration_combo =
                    gamepad_status->button_frames[_gamepad_analog_button_left_trigger] != 0 &&
                    gamepad_status->button_frames[_gamepad_analog_button_right_trigger] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_up] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_down] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_left] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_right] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_start] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_back] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_a] != 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_b] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_x] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_y] == 0;
                insert_marker_combo =
                    gamepad_status->button_frames[_gamepad_analog_button_left_trigger] == 0 &&
                    gamepad_status->button_frames[_gamepad_analog_button_right_trigger] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_up] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_down] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_left] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_right] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_start] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_back] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_a] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_b] != 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_x] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_y] == 0;
                rotate_spawn_target_combo =
                    gamepad_status->button_frames[_gamepad_analog_button_left_trigger] == 0 &&
                    gamepad_status->button_frames[_gamepad_analog_button_right_trigger] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_up] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_down] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_left] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_right] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_start] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_back] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_a] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_b] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_x] != 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_y] == 0;
                missing_hi_res_textures_combo =
                    gamepad_status->button_frames[_gamepad_analog_button_left_trigger] == 0 &&
                    gamepad_status->button_frames[_gamepad_analog_button_right_trigger] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_up] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_down] != 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_left] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_dpad_right] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_start] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_back] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_a] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_b] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_x] == 0 &&
                    gamepad_status->button_frames[_gamepad_binary_button_y] == 0;
            }

            if (bug_button_combo)
            {
                if (left_shoulder_released)
                {
                    s_claw_detonator_count[controller_index]++;
                    if (s_claw_detonator_count[controller_index] == 3)
                    {
                        s_claw_detonator_count[controller_index] = 0;
                        if (gamepad_status->button_frames[_gamepad_binary_button_y] != 0)
                        {
                            *static_cast<char const **>(NULL) = "chucky was here!  NULL belongs to me!!!!!";
                        }
                        else if (gamepad_status->button_frames[_gamepad_binary_button_b] != 0)
                        {
                            create_and_upload_bug_files_auto_name(true);
                        }
                        else
                        {
                            create_and_upload_bug_files_auto_name(false);
                        }
                    }
                }
            }
            else
            {
                s_claw_detonator_count[controller_index] = 0;
            }

            if (debug_network_status_combo && left_shoulder_released)
            {
                if (g_network_status_channel_manager)
                {
                    g_network_status_channel_manager = false;
                    g_network_status_sessions = true;
                    g_network_status_update_queues = false;
                }
                else if (g_network_status_sessions)
                {
                    if (game_is_synchronous_networking())
                    {
                        g_network_status_channel_manager = false;
                        g_network_status_sessions = false;
                        g_network_status_update_queues = true;
                    }
                    else
                    {
                        g_network_status_channel_manager = false;
                        g_network_status_sessions = false;
                        g_network_status_update_queues = false;
                    }
                }
                else if (g_network_status_update_queues)
                {
                    g_network_status_channel_manager = false;
                    g_network_status_sessions = false;
                    g_network_status_update_queues = false;
                }
                else
                {
                    g_network_status_channel_manager = true;
                    g_network_status_sessions = false;
                    g_network_status_update_queues = false;
                }
            }

            if (thread_trace_combo)
            {
                if (left_shoulder_released)
                {
                    s_left_trace_detonator_count[controller_index]++;
                    if (s_left_trace_detonator_count[controller_index] == 3)
                    {
                        s_left_trace_detonator_count[controller_index] = 0;
                        trace_next_frame_to_file(1, "update_thread.bin");
                    }
                }
                else if (right_shoulder_released)
                {
                    s_right_trace_detonator_count[controller_index]++;
                    if (s_right_trace_detonator_count[controller_index] == 3)
                    {
                        s_right_trace_detonator_count[controller_index] = 0;
                        trace_next_frame_to_file(2, "render_thread.bin");
                    }
                }
            }
            else
            {
                s_left_trace_detonator_count[controller_index] = 0;
                s_right_trace_detonator_count[controller_index] = 0;
            }

            if (force_host_migration_combo)
            {
                if (left_shoulder_released)
                {
                    s_migration_count[controller_index]++;
                    if (s_migration_count[controller_index] == 3)
                    {
                        s_migration_count[controller_index] = 0;
                        network_globals.m_force_host_migration = true;
                    }
                }
                else if (right_shoulder_released)
                {
                    s_skip_migration_count[controller_index]++;
                    if (s_skip_migration_count[controller_index] == 3)
                    {
                        network_globals.m_skip_host_delegation = true;
                        network_globals.m_unknown_063 = true;
                        network_globals.m_matchmaking_skip_host_migration = true;
                    }
                }
            }
            else
            {
                s_migration_count[controller_index] = 0;
            }

            if (insert_marker_combo && left_shoulder_released)
            {
                debug_menu_open();
                debug_menu_seek_to_menu("Debug.Insert Saved Film Marker");
            }

            if (rotate_spawn_target_combo && left_shoulder_released)
            {
                game_engine_debug_spawn_influencers_rotate_target();
            }

            if (missing_hi_res_textures_combo && left_shoulder_released)
            {
                if (g_debug_show_missing_hi_res_textures)
                {
                    g_use_command_buffers = true;
                    g_debug_show_missing_hi_res_textures = false;
                }
                else
                {
                    g_use_command_buffers = false;
                    g_debug_show_missing_hi_res_textures = true;
                }
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
