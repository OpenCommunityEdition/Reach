/* ---------- headers */

#include "omaha\main\main_game.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\cache\optional_cache_constants.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\camera\director.h"
#include "omaha\cseries\cseries.h"
#include "omaha\data_mining\data_mine_usability.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\game.h"
#include "omaha\game\game_launch.h"
#include "omaha\main\game_preferences.h"
#include "omaha\main\levels.h"
#include "omaha\main\loading.h"
#include "omaha\main\main.h"
#include "omaha\main\main_block_detection.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameters_game.h"
#include "omaha\rasterizer\rasterizer_loading_screen.h"
#include "omaha\scenario\scenario.h"

#include <string.h>

enum e_main_reset_events_reason
{
    _main_reset_events_map_change = 0
};

enum e_game_playback_type
{
    _game_playback_none = 0,
};

enum e_game_create_mode
{
    _game_create_from_main = 0,
};

extern bool game_is_or_was_cooperative(void);
extern bool game_in_editor(void);
extern void game_initialize_for_new_map(s_game_options const * options);
extern void game_create_objects(e_game_create_mode create_mode);
extern void game_create_players(void);
extern void game_create_ai(e_game_create_mode create_mode);
extern void game_start(e_game_create_mode create_mode);
extern void game_dispose_from_old_map(void);
extern void game_dispose_from_old_structure_bsp(unsigned long bsp_mask);
extern void game_engine_detach_from_simulation(void);
extern void game_engine_game_ending(void);
extern bool game_engine_load_variant(char const * variant_name, e_game_mode * out_game_mode, c_game_variant * out_variant);
extern bool game_state_get_game_options_from_core(char const * core_name, s_game_options * out_options);
extern void game_state_try_and_load_from_persistent_storage(e_controller_index controller_index);
extern void simulation_stop(void);
extern void simulation_handle_debug_map_reset(void);
extern void simulation_notify_loading_in_progress(void);
extern bool network_squad_session_controls_coop_game_options(bool * out_is_leader);
extern bool network_squad_session_set_coop_game_options(e_campaign_id campaign_id, e_map_id map_id, char const * scenario_path, short insertion_point, s_campaign_armaments * campaign_armaments, unsigned __int64 game_instance);
extern void players_detach_from_map(void);
extern void players_build_persistent_player_options(s_game_options * options);
extern void players_store_campaign_armaments_on_game_won(s_campaign_armaments * out_armaments);
extern void objects_detach_from_simulation(void);
extern void wchar_string_to_ascii_string(wchar_t const * source, char * destination, long max_chars, long * out_length);
extern void user_interface_enter_game_shell(void);
extern void user_interface_set_last_campaign_level(e_campaign_id campaign_id, e_map_id map_id);
extern e_controller_index user_interface_get_reload_from_persistent_storage(void);
extern void user_interface_set_reload_from_persistent_storage(e_controller_index controller_index);
extern long user_interface_squad_get_machine_count(void);
extern bool user_interface_get_session_precaching_progress(unsigned short * out_progress, e_session_game_start_status * out_status, e_session_game_start_error * out_error);
extern void optional_cache_memory_dispose(void);
extern void optional_cache_memory_initialize(e_map_memory_configuration memory_configuration);
extern void network_memory_shared_dispose(void);
extern void network_memory_shared_initialize(e_map_memory_configuration memory_configuration);
extern void user_interface_memory_dispose(void);
extern void user_interface_memory_initialize(e_map_memory_configuration memory_configuration);
extern void user_interface_networking_memory_dispose(void);
extern void user_interface_networking_memory_initialize(e_map_memory_configuration memory_configuration);
extern void online_files_memory_dispose(void);
extern void online_files_memory_initialize(e_map_memory_configuration memory_configuration);
extern void bink_playback_memory_dispose(void);
extern void bink_playback_memory_initialize(e_map_memory_configuration memory_configuration);
extern void network_friends_memory_dispose(void);
extern void network_friends_memory_initialize(e_map_memory_configuration memory_configuration);
extern void network_presence_memory_dispose(void);
extern void network_presence_memory_initialize(e_map_memory_configuration memory_configuration);
extern void network_party_memory_dispose(void);
extern void network_party_memory_initialize(e_map_memory_configuration memory_configuration);
extern void network_active_roster_memory_dispose(void);
extern void network_active_roster_memory_initialize(e_map_memory_configuration memory_configuration);
extern void ai_debug_dispose(void);
extern void ai_debug_initialize(e_map_memory_configuration memory_configuration);
extern void main_game_launch_initialize(void);
extern void main_game_launch_process(void);
extern void main_suppress_startup_sequence(void);
extern void main_render_purge_pending_messages(void);
extern void main_render_assert_no_pending_messages(void);
extern void main_events_reset(e_main_reset_events_reason reason);
extern void main_force_mirror_publish_this_frame(void);
extern bool main_startup_sequence(void);
extern void main_load_core_name(char const * core_name);
extern bool main_kick_startup_masking_sequence(bool flag);
extern void main_cleanup_loading_screen(void);
extern void main_tag_load_begin(e_game_mode game_mode, long map_id, char const * scenario_path);
extern void main_tag_load_end(void);
extern void main_loop_pregame(void);
extern bool main_load_map(char const * scenario_path, e_map_load_type load_type);
extern e_map_load_status main_load_map_status(char const * scenario_path);
extern void main_override_zone_set(long * zone_set_index);
extern bool main_halted_with_errors(void);
extern void main_halt_and_display_errors(char const * message);
extern void main_predict_reset_for_map_reload(void);
extern void cache_files_copy_do_work(void);
extern void bink_notify_load_masking_complete(void);
extern bool bink_playback_active(void);
extern bool bink_playback_using_io_during_map_load_masking(void);
extern void movie_stop(void);
extern void sound_render_deferred_wait(bool wait_for_completion);
extern void profiler_pause_reporting(void);
extern void havok_can_modify_state_allow(void);
extern void havok_can_modify_state_disallow(void);
extern void random_seed_allow_use(void);
extern void random_seed_disallow_use(void);
extern unsigned long generate_random_seed(void);
extern void events_clear(void);
extern void input_flush(void);
extern void input_update(void);
extern unsigned long system_milliseconds(void);
extern char const * version_get_build_identifier_string(void);
extern void shell_flush_utility_drive_async(void);
extern void shell_flush_utility_drive_async_yield_until_done(void);
extern unsigned long online_guide_delay_toasts(long delay_ms);
extern void data_mine_upload(void);
extern void determinism_debug_manager_game_start(void);
extern void determinism_debug_manager_game_end(void);
extern void transport_secure_random(long byte_count, unsigned char * out_bytes);
extern void debug_physical_memory_monitor(s_physical_memory_monitor * monitor, char const * name);
extern e_language get_map_language(void);
extern long get_map_minor_version(void);
extern void geometry_cache_open(void);
extern void geometry_cache_close(void);
extern void texture_cache_open(void);
extern void texture_cache_close(void);
extern void texture_cache_open_pregame(void);
extern void texture_cache_close_pregame(void);
extern void sound_cache_open(void);
extern void sound_cache_close(void);
extern void tag_resources_prepare_for_new_map(void);
extern bool scenario_load(e_game_mode game_mode, e_campaign_id campaign_id, e_map_id map_id, char const * scenario_path, e_language language);
extern void scenario_unload(void);
extern void scenario_unload_level_only(void);
extern void scenario_switch_to_null_zone_set(void);
extern void scenario_prepare_for_map_reset(char const * zone_set_name);
extern bool scenario_preload_initial_zone_set(char const * zone_set_name);
extern bool scenario_activate_initial_designer_zones(long zone_set_index);
extern bool scenario_activate_initial_zone_set(long zone_set_index);
extern long scenario_zone_set_index_from_string(char const * zone_set_name);
extern bool scenario_language_pack_load(void);
extern void scenario_language_pack_unload(void);
extern void loading_basic_progress_enable(char const * scenario_path, long insertion_point);
extern bool loading_basic_progress_enabled(void);
extern void loading_basic_progress_complete(void);
extern void loading_basic_progress_disable(void);
extern void loading_basic_progress_force_cleanup(void);
extern bool loading_basic_progress_keep_pumping(void);

extern char * csstrnzcpy(char * destination, char const * source, unsigned int count);
extern void physical_memory_stage_push(memory_stage stage);
extern void physical_memory_stage_pop(memory_stage stage);
extern void network_life_cycle_end(void);
extern void network_life_cycle_request_leave(bool leave_squad);
extern void data_mine_usability_add_all_players_positions(c_datamine * datamine, long maximum_player_count);

/* ---------- constants */

#ifndef NUMBEROF
#define NUMBEROF(arr) (sizeof(arr) / sizeof((arr)[0]))
#endif
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))

#define MAIN_GAME_SOURCE_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\main\\main_game.cpp"
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ MAIN_GAME_SOURCE_FILE
#define main_game_assert(line, expr) vassert_tag_debug_untracked_jul_11_2011(line, expr, #expr)

/* ---------- definitions */

/* ---------- prototypes */

static bool main_game_goto_next_level(void);
static void main_game_internal_map_load_begin(bool reload_map);
static bool main_game_internal_map_load_complete(bool reload_map, s_game_options const * options);
static void main_game_internal_map_load_abort(bool reload_map);
static void main_game_internal_map_unload_begin(void);
static void main_game_internal_map_unload_complete(void);
static void main_game_internal_pregame_load(void);
static void main_game_internal_pregame_unload(void);
static void main_game_internal_pregame_blocking_load(void);
static void main_game_internal_pregame_blocking_unload(void);
static bool main_game_internal_open_caches(s_game_options const * options);
static void cache_file_tag_resources_initialize_for_new_map(e_game_mode game_mode);
static void main_game_internal_close_caches(void);
static void cache_file_tag_resources_dispose_from_old_map(void);
static void main_game_configure_map_memory_push(e_map_memory_configuration desired_memory_configuration);
static void main_game_configure_map_memory(s_game_options const * options);
static e_map_memory_configuration compute_desired_map_memory_configuration(s_game_options const * options);
static void main_game_configure_map_memory_pop(void);
static bool main_game_start(s_game_options const * options);
static void main_game_campaign_loaded(s_game_options const * options);
static bool main_game_load_blocking(char const * scenario_path);
static void main_menu_build_game_options(s_game_options * options);
static void data_mine_insert_single_player_game_options(char const * event_name);

/* ---------- globals */

char g_delay_load_variant_name[255];
bool debug_load_panic_to_main_menu = false;

static s_configure_memory const g_configure_memory_procs[] =
{
    { optional_cache_memory_dispose, optional_cache_memory_initialize },
    { network_memory_shared_dispose, network_memory_shared_initialize },
    { user_interface_memory_dispose, user_interface_memory_initialize },
    { user_interface_networking_memory_dispose, user_interface_networking_memory_initialize },
    { online_files_memory_dispose, online_files_memory_initialize },
    { bink_playback_memory_dispose, bink_playback_memory_initialize },
    { saved_film_manager_memory_dispose, saved_film_manager_memory_initialize },
    { cache_file_tag_resources_memory_dispose, cache_file_tag_resources_memory_initialize },
    { network_friends_memory_dispose, network_friends_memory_initialize },
    { network_presence_memory_dispose, network_presence_memory_initialize },
    { network_party_memory_dispose, network_party_memory_initialize },
    { network_active_roster_memory_dispose, network_active_roster_memory_initialize },
    { ai_debug_dispose, ai_debug_initialize },
};

static s_main_game_globals main_game_globals;
static s_physical_memory_monitor g_scenario_load_memory_monitor;
static e_game_mode g_last_game_mode;

/* ---------- public code */

void saved_film_manager_memory_initialize(e_map_memory_configuration memory_configuration)
{
    (void)memory_configuration;
}

void saved_film_manager_memory_dispose(void)
{
}

void cache_file_tag_resources_memory_initialize(e_map_memory_configuration memory_configuration)
{
    (void)memory_configuration;
}

void cache_file_tag_resources_memory_dispose(void)
{
}

void main_game_initialize(void)
{
    main_game_launch_initialize();
    main_game_globals.map_advance_pending = false;
}

void main_game_launch_default(void)
{
    main_game_launch_process();

    if (!main_game_loaded_map() && !main_game_loaded_pregame())
    {
        {
            s_game_options options;
            if (game_options_get_launch_settings(&options, main_game_globals.map_change_pending))
            {
                game_options_validate(&options);
                main_game_change(&options);
            }
        }

        if (!main_game_globals.map_change_pending)
        {
            if (game_in_editor())
            {
                dwarn("editor did not specify a level to load!");
            }
            else
            {
                main_menu_launch();
            }
        }
        else
        {
            main_suppress_startup_sequence();
        }
    }
}

void main_game_reset_map(bool use_new_random_seed, bool preserve_simulation)
{
    profiler_pause_reporting();

    c_wait_for_render_thread render_thread_lock(MAIN_GAME_SOURCE_FILE, 259);
    sound_render_deferred_wait(true);

    s_game_options options;

    main_game_globals.map_reset_in_progress = true;
    main_game_globals.map_reset_preserve_simulation = preserve_simulation;

    if (!preserve_simulation)
    {
        simulation_handle_debug_map_reset();
    }

    havok_can_modify_state_allow();
    random_seed_allow_use();
    objects_detach_from_simulation();
    game_engine_detach_from_simulation();
    players_detach_from_map();
    game_engine_game_ending();
    simulation_stop();
    director_notify_map_reset();
    data_mine_insert_single_player_game_options("map reset");

    memcpy(static_cast<void *>(&options), game_options_get(), sizeof(options));

    if (use_new_random_seed)
    {
        options.random_seed = generate_random_seed();
    }

    if (game_in_editor())
    {
        csstrnzcpy(options.campaign_insertion_zone_set_name, scenario_zone_set_string_get(), NUMBEROF(options.campaign_insertion_zone_set_name));
    }

    scenario_prepare_for_map_reset(options.campaign_insertion_zone_set_name);

    {
        c_tag_resources_game_lock tag_resource_scope_lock;
        game_dispose_from_old_structure_bsp(global_structure_bsp_active_mask_get());
    }

    game_dispose_from_old_map();
    events_clear();
    input_flush();
    main_render_purge_pending_messages();

    bool success = main_game_start(&options);

    random_seed_disallow_use();
    havok_can_modify_state_disallow();

    main_game_globals.map_reset_in_progress = false;
    main_game_globals.map_reset_preserve_simulation = false;

    if (!success)
    {
        generate_event(_event_critical, "main_game_reset_map couldn't restart the game!");
        main_game_load_panic();
    }
}

bool main_game_reset_in_progress(void)
{
    return main_game_globals.map_reset_in_progress;
}

bool main_game_reset_preserve_simulation(void)
{
    return main_game_globals.map_reset_preserve_simulation;
}

void main_game_change(s_game_options const * options)
{
    if (options != NULL)
    {
        assert_game_options_verify(options);
        memcpy(&main_game_globals.pending_game_options, options, sizeof(main_game_globals.pending_game_options));
    }

    main_game_globals.map_change_pending_unload = (options == NULL);
    main_game_globals.map_change_pending = true;
    main_game_globals.map_change_initiate_time = system_milliseconds();

    if (options == NULL)
    {
        if (network_life_cycle_get_state() == _life_cycle_state_none)
        {
            network_life_cycle_end();
        }
        else
        {
            network_life_cycle_request_leave(false);
        }
    }
}

bool main_game_change_in_progress(void)
{
    return main_game_globals.map_change_pending;
}

void main_game_change_abort(void)
{
    main_game_globals.map_change_pending = false;
}

void main_game_change_update(void)
{
    main_game_editor_world_controller_update();

    if (main_game_globals.map_advance_pending)
    {
        if (!game_is_playback())
        {
            bool found_next_level = false;
            if (game_in_progress() && game_is_campaign())
            {
                found_next_level = main_game_goto_next_level();
            }

            if (!found_next_level)
            {
                bool session_is_leader = false;
                bool session_controls_game_options = network_squad_session_controls_coop_game_options(&session_is_leader);

                if (session_controls_game_options && !session_is_leader)
                {
                    // The session leader controls the map change.
                }
                else
                {
                    generate_event(_event_message, "networking:main_game: congratulations, you won the game! or, the next map failed to load");

                    if (game_in_progress() && game_is_ui_shell())
                    {
                        generate_event(_event_message, "networking:main_game: already in the ui, not ending the simulation");
                    }
                    else
                    {
                        simulation_end(_simulation_abort_reason_2);
                    }

                    if (network_life_cycle_get_state() != _life_cycle_state_none)
                    {
                        // The active network life cycle handles returning to the menu.
                    }
                    else
                    {
                        main_menu_launch();
                    }
                }
            }
        }

        main_game_globals.map_advance_pending = false;
    }

    bool change_map = main_game_globals.map_change_pending;
    bool unload_map = main_game_globals.map_change_pending_unload;
    bool important_file_io_in_progress = false;

    if (change_map && !unload_map && important_file_io_in_progress)
    {
        change_map = false;
    }

    if (change_map)
    {
        if (unload_map)
        {
            if (main_game_loaded_pregame())
            {
                // Pregame is already loaded.
            }
            else
            {
                main_game_change_immediate(NULL);
            }
        }
        else
        {
            main_game_change_immediate(&main_game_globals.pending_game_options);
        }

        main_game_globals.map_change_pending = false;
        main_game_globals.map_change_pending_unload = false;
        main_game_globals.map_change_timer = 0;
    }
}

bool main_game_change_immediate(s_game_options const * options)
{
    bool game_changed = false;
    c_block_detection_suspend_scope suspend_block_detection(_block_detection_type_1);
    c_wait_for_render_thread render_thread_lock(MAIN_GAME_SOURCE_FILE, 526);

    sound_render_deferred_wait(true);
    main_render_purge_pending_messages();
    main_render_assert_no_pending_messages();

    main_game_unload_and_prepare_for_next_game(options);
    main_render_assert_no_pending_messages();

    main_events_reset(_main_reset_events_map_change);
    main_render_assert_no_pending_messages();

    main_force_mirror_publish_this_frame();
    main_status("map", NULL);

    if (options == NULL)
    {
        main_game_internal_pregame_load();
        game_changed = true;
    }
    else
    {
        events_clear();
        input_flush();

        main_status("map", "loading %s", options->scenario_path);
        assert_game_options_verify(options);
        determinism_debug_manager_game_start();
        main_render_assert_no_pending_messages();

        if (main_game_load_map(options) && (main_render_assert_no_pending_messages(), main_game_start(options)))
        {
            main_status("map", "loaded %s", options->scenario_path);
            main_status("minor_version", "%i", get_map_minor_version());

            generate_event(_event_message, "lifecycle: MAP-LOADED %s %d/%d [%s]",
                options->scenario_path,
                get_map_language(),
                get_map_minor_version(),
                version_get_build_identifier_string());

            {
                c_datamine datamine(0, "map loaded", 2, "main", "game");
                data_mine_usability_add_basic_information(&datamine);
                datamine.add_string("map", options->scenario_path);
            }

            global_preferences_flush();

            if (options->game_mode == _game_mode_campaign || options->game_mode == _game_mode_survival)
            {
                data_mine_insert_single_player_game_options("game start");
                main_game_campaign_loaded(options);
            }
            else if (options->game_mode == _game_mode_shared)
            {
                data_mine_upload();

                bool suppress_main_menu = main_startup_sequence();
                if (!suppress_main_menu)
                {
                    user_interface_enter_game_shell();
                }

                online_guide_delay_toasts(0);
            }
            else if (options->game_mode == _game_mode_multiplayer)
            {
                char variant_name[32];
                wchar_string_to_ascii_string(options->game_variant.get_active_variant()->get_name(), variant_name, NUMBEROF(variant_name), NULL);

                generate_event(_event_message, "lifecycle: MULTIPLAYER-GAME %s",
                    game_engine_type_get_string(options->game_variant.get_game_engine_index()));

                generate_event(_event_message, "lifecycle: MULTIPLAYER-VARIANT %s",
                    variant_name);
            }

            if (main_game_globals.load_core_on_game_launch)
            {
                main_load_core_name(main_game_globals.core_name);
                main_game_globals.load_core_on_game_launch = false;
            }

            shell_flush_utility_drive_async();
            shell_flush_utility_drive_async_yield_until_done();

            game_changed = true;
        }
        else
        {
            main_status("map", "load-failed %s", options->scenario_path);
            generate_event(_event_critical, "main_game_change_immediate() failed for '%s', cannot load game",
                options->scenario_path);
            main_game_load_panic();
        }
    }

    if (!game_changed)
    {
        main_game_cleanup_loading_screen();
    }

    main_game_assert(672, main_game_loaded_map() || main_game_loaded_pregame());

    return game_changed;
}

void main_game_reload_map(char const * zone_set_name)
{
    director_notify_map_reset();

    if (main_game_loaded_map())
    {
        main_game_reload_map_by_name(main_game_loaded_map_name(), zone_set_name);
    }
    else
    {
        generate_event(_event_warning, "main_reload_map: no game is loaded!");
    }
}

void main_game_reload_map_by_name(char const * map_name, char const * initial_zone_set_name)
{
    if (game_in_progress())
    {
        s_game_options options;

        memcpy(static_cast<void *>(&options), game_options_get(), sizeof(options));
        csstrnzcpy(options.scenario_path, map_name, NUMBEROF(options.scenario_path));

        main_game_assert(711, initial_zone_set_name!=NULL);
        if (strlen(initial_zone_set_name) != 0)
        {
            strncpy(options.campaign_insertion_zone_set_name, initial_zone_set_name, NUMBEROF(options.campaign_insertion_zone_set_name));
        }

        options.simulation_protocol = _game_simulation_local;
        options.field_F9BC = _game_playback_none;

        csstrnzcpy(main_game_globals.game_loaded_scenario_path, map_name, NUMBEROF(main_game_globals.game_loaded_scenario_path));

        options.load_level_only = true;
        options.random_seed = generate_random_seed();

        game_options_validate(&options);
        main_game_change(&options);
    }
}

void main_game_request_level_advance(void)
{
    main_game_assert(742, game_is_campaign());
    main_game_globals.map_advance_pending = true;
}

void main_game_notify_language_change(e_language language)
{
    (void)language;
    main_game_reload_map("");
}

bool main_game_load_map(s_game_options const * options)
{
    bool success = false;
    bool reload_map = false;
    bool map_loaded = false;
    e_map_load_status new_map_initial_load_status = main_load_map_status(options->scenario_path);

    if (new_map_initial_load_status == _map_load_status_none || new_map_initial_load_status == _map_load_status_waiting_for_load)
    {
        main_game_unload_and_prepare_for_next_game(NULL);
        main_game_internal_pregame_blocking_load();
    }

    if (g_last_game_mode == _game_mode_shared)
    {
        loading_basic_progress_force_cleanup();
    }

    if (!main_kick_startup_masking_sequence(true) || !bink_playback_active())
    {
        if (!game_in_editor())
        {
            loading_basic_progress_enable(options->scenario_path, options->campaign_insertion_point);
            main_cleanup_loading_screen();
        }
    }

    g_last_game_mode = options->game_mode;

    if (levels_path_is_dlc(options->scenario_path))
    {
        levels_open_dlc(options->scenario_path, true);
    }

    if (main_game_globals.game_loaded_status == _game_loaded_status_map_reloading)
    {
        main_game_assert(896, options->load_level_only);
        main_game_assert(897, strncmp(options->scenario_path, main_game_globals.game_loaded_scenario_path, NUMBEROF(main_game_globals.game_loaded_scenario_path))==0);
        main_game_assert(898, main_load_map_status(options->scenario_path)==_map_load_status_loaded);
        reload_map = true;
        map_loaded = true;
    }
    else
    {
        switch (new_map_initial_load_status)
        {
        case _map_load_status_none:
        case _map_load_status_waiting_for_load:
            main_game_assert(911, main_game_globals.game_loaded_status==_game_loaded_status_pregame);
            map_loaded = main_game_load_blocking(options->scenario_path);
            break;

        case _map_load_status_loaded:
            main_game_assert(920, main_game_globals.game_loaded_status==_game_loaded_status_none);
            map_loaded = true;
            break;

        case _map_load_status_load_failed:
            main_game_assert(929, main_game_globals.game_loaded_status==_game_loaded_status_none);
            break;

        default:
            vassert_tag_debug_untracked_jul_11_2011(935, 0, "unreachable");
            break;
        }
    }

    if (new_map_initial_load_status == _map_load_status_none || new_map_initial_load_status == _map_load_status_waiting_for_load)
    {
        main_game_internal_pregame_blocking_unload();
        main_game_unload_and_prepare_for_next_game(options);
    }

    if (map_loaded)
    {
        main_tag_load_begin(options->game_mode, NONE, options->scenario_path);
        main_game_internal_map_load_begin(reload_map);

        if (scenario_load(options->game_mode, options->campaign_id, options->map_id, options->scenario_path, get_current_language()))
        {
            if (main_game_internal_map_load_complete(reload_map, options) && scenario_preload_initial_zone_set(options->campaign_insertion_zone_set_name))
            {
                success = true;
            }
            else
            {
                main_game_globals.game_loaded_status = _game_loaded_status_map_loaded_failure;
            }
        }

        if (!success)
        {
            main_game_internal_map_load_abort(reload_map);
        }

        main_tag_load_end();
    }

    bink_notify_load_masking_complete();

    bool copy_paused = false;
    while (bink_playback_active())
    {
        input_update();
        main_loop_pregame();
        cache_files_copy_do_work();

        if (bink_playback_using_io_during_map_load_masking())
        {
            if (!copy_paused)
            {
                cache_files_copy_pause();
                copy_paused = true;
            }
        }
    }

    if (copy_paused)
    {
        cache_files_copy_resume();
    }

    main_game_assert(1016, main_game_globals.game_loaded_status==(success ? _game_loaded_status_map_loaded : _game_loaded_status_none));

    return success;
}

void cache_files_copy_pause(void)
{
}

void cache_files_copy_resume(void)
{
}

void main_game_cleanup_loading_screen(void)
{
    if (loading_basic_progress_enabled())
    {
        loading_basic_progress_complete();

        bool loading_screen_active = c_rasterizer_loading_screen::active();
        bool still_pumping = true;

        while (still_pumping)
        {
            bool ready_to_pump = true;

            if (user_interface_squad_get_machine_count() > 1 && network_life_cycle_get_state() == _life_cycle_state_in_game)
            {
                unsigned short precache_progress = 0;
                e_session_game_start_error start_error;
                e_session_game_start_status session_status;

                if (user_interface_get_session_precaching_progress(&precache_progress, &session_status, &start_error))
                {
                    if (session_status == _session_game_start_status_error && start_error != _session_game_start_error_map_load_precaching)
                    {
                        // An error unrelated to map precaching ends the wait.
                    }
                    else
                    {
                        if (main_game_globals.game_loaded_status == _game_loaded_status_map_loaded && main_game_globals.map_change_pending)
                        {
                            // A new map change is pending.
                        }
                        else if (precache_progress >= 100)
                        {
                            // All machines have finished precaching.
                        }
                        else
                        {
                            simulation_notify_loading_in_progress();
                            ready_to_pump = false;
                        }
                    }
                }
            }

            if (ready_to_pump)
            {
                if (loading_screen_active)
                {
                    still_pumping = loading_basic_progress_keep_pumping();
                }
                else
                {
                    still_pumping = false;
                }
            }

            main_loop_pregame();
        }

        loading_basic_progress_disable();
    }
}

void main_game_unload_and_prepare_for_next_game(s_game_options const * next_game_options)
{
    c_wait_for_render_thread render_thread_lock(MAIN_GAME_SOURCE_FILE, 1100);
    sound_render_deferred_wait(true);

    bool reload_map = false;

    movie_stop();

    if (game_in_progress())
    {
        determinism_debug_manager_game_end();
        data_mine_insert_single_player_game_options("game finish");
        game_engine_game_ending();
        simulation_stop();
        scenario_switch_to_null_zone_set();
        game_dispose_from_old_map();
    }

    if (next_game_options != NULL && next_game_options->load_level_only)
    {
        reload_map = strncmp(next_game_options->scenario_path, main_game_globals.game_loaded_scenario_path, NUMBEROF(main_game_globals.game_loaded_scenario_path)) == 0;
    }

    switch (main_game_globals.game_loaded_status)
    {
    case _game_loaded_status_none:
        break;

    case _game_loaded_status_map_loaded:
    case _game_loaded_status_map_reloading:
        if (reload_map)
        {
            if (main_game_globals.game_loaded_status == _game_loaded_status_map_loaded)
            {
                scenario_unload_level_only();
                main_game_globals.game_loaded_status = _game_loaded_status_map_reloading;
            }
        }
        else
        {
            main_game_internal_map_unload_begin();
            scenario_unload();
            main_game_internal_map_unload_complete();
        }
        break;

    case _game_loaded_status_pregame:
        main_game_internal_pregame_unload();
        break;

    default:
        vassert_tag_debug_untracked_jul_11_2011(1169, 0, "unreachable");
        break;
    }

    if (reload_map && main_game_globals.game_loaded_status == _game_loaded_status_map_reloading)
    {
        // A level-only reload keeps the map open.
    }
    else
    {
        main_game_assert(1182, main_game_globals.game_loaded_status==_game_loaded_status_none);
    }

    main_loop_pregame();
    main_game_configure_map_memory(next_game_options);
}

bool main_game_loaded_pregame(void)
{
    return main_game_globals.game_loaded_status == _game_loaded_status_pregame;
}

bool main_game_loaded_map(void)
{
    return main_game_globals.game_loaded_status == _game_loaded_status_map_loaded;
}

char const * main_game_loaded_map_name(void)
{
    main_game_assert(1210, main_game_loaded_map());
    return main_game_globals.game_loaded_scenario_path;
}

e_map_id main_game_pending_map_id(void)
{
    return main_game_globals.pending_game_options.map_id;
}

e_game_mode main_game_pending_game_mode(void)
{
    return main_game_globals.pending_game_options.game_mode;
}

void main_game_load_panic(void)
{
    bool was_recovered = false;
    c_wait_for_render_thread lock(MAIN_GAME_SOURCE_FILE, 1660);

    main_render_purge_pending_messages();
    main_game_unload_and_prepare_for_next_game(NULL);

    main_game_assert(1669, !main_game_loaded_map() && !main_game_loaded_pregame());

    if (debug_load_panic_to_main_menu)
    {
        static bool recursion_lock = false;
        if (recursion_lock)
        {
            generate_event(_event_critical, "main_game_load_panic: recursion lock triggered (we must have failed to load the main menu from a panic state)");
        }
        else
        {
            s_game_options options;

            recursion_lock = true;
            main_menu_build_game_options(&options);
            main_game_change_immediate(&options);

            main_game_assert(1698, main_game_loaded_map() || main_game_loaded_pregame());

            recursion_lock = false;
            was_recovered = true;
        }
    }

    if (!was_recovered)
    {
        main_game_internal_pregame_load();
        main_halt_and_display_errors("main game load failed, unable to recover, aborting to pregame");
    }

    main_game_assert(1713, main_game_loaded_map() || main_game_loaded_pregame());
}

void main_game_load_from_core_name(char const * core_name)
{
    s_game_options core_options;
    if (game_state_get_game_options_from_core(core_name, &core_options))
    {
        main_game_globals.load_core_on_game_launch = true;
        csstrnzcpy(main_game_globals.core_name, core_name, NUMBEROF(main_game_globals.core_name));
        game_options_validate(&core_options);
        main_game_change(&core_options);
    }
    else
    {
        generate_event(_event_warning, "Failed to get game options from core (so I can't load it!)");
    }
}

void main_game_load_from_core(void)
{
    main_game_load_from_core_name("core");
}

void main_game_editor_world_controller_update(void)
{
}

void main_menu_launch(void)
{
    if (main_halted_with_errors())
    {
        // Leave the error display active.
    }
    else
    {
        if (game_in_progress() && game_is_ui_shell())
        {
            user_interface_enter_game_shell();
        }
        else
        {
            s_game_options options;
            main_menu_build_game_options(&options);
            game_options_validate(&options);
            main_game_change(&options);
        }
    }
}

void main_menu_launch_force(void)
{
    s_game_options options;
    main_menu_build_game_options(&options);
    game_options_validate(&options);
    main_game_change(&options);
}

void game_load_variant_on_next_map_load_or_reset(char const * variant_name)
{
    csstrnzcpy(g_delay_load_variant_name, variant_name, NUMBEROF(g_delay_load_variant_name));
}

void game_load_variant_and_reset_map(char const * variant_name)
{
    game_load_variant_on_next_map_load_or_reset(variant_name);
    main_reset_map();
}

s_main_game_globals::s_main_game_globals(void)
{
}

/* ---------- private code */

static bool main_game_goto_next_level(void)
{
    bool success = false;
    s_game_options options;
    e_map_id next_campaign_map_id = k_map_id_none;
    char next_campaign_scenario_path[256];

    next_campaign_scenario_path[0] = '\0';

    data_mine_insert_single_player_game_options("level completed");

    memcpy(static_cast<void *>(&options), game_options_get(), sizeof(options));

    main_game_assert(759, options.game_mode==_game_mode_campaign);

    if (options.campaign_id != NONE)
    {
        next_campaign_map_id = levels_get_campaign_next_map_id(options.campaign_id, options.map_id);

        if (next_campaign_map_id != NONE)
        {
            s_level_datum level_data;
            if (levels_try_and_get_campaign_map(next_campaign_map_id, &level_data))
            {
                csstrnzcpy(next_campaign_scenario_path, level_data.scenario_file, NUMBEROF(next_campaign_scenario_path));
            }
            else
            {
                generate_event(_event_error, "main_game_goto_next_level: unable to retrieve level data for next level (campaign 0x%08X map 0x%08X next-map 0x%08X)",
                    options.campaign_id,
                    options.map_id,
                    next_campaign_map_id);
            }
        }
    }

    if (next_campaign_map_id != NONE && next_campaign_scenario_path[0] != '\0')
    {
        options.map_id = next_campaign_map_id;
        options.campaign_insertion_point = 0;

        csstrnzcpy(options.scenario_path, next_campaign_scenario_path, NUMBEROF(options.scenario_path));

        options.random_seed = generate_random_seed();

        players_build_persistent_player_options(&options);
        players_store_campaign_armaments_on_game_won(reinterpret_cast<s_campaign_armaments *>(options.campaign_progression));
        transport_secure_random(sizeof(options.game_instance), reinterpret_cast<unsigned char *>(&options.game_instance));

        if (network_squad_session_set_coop_game_options(
            options.campaign_id,
            next_campaign_map_id,
            next_campaign_scenario_path,
            options.campaign_insertion_point,
            reinterpret_cast<s_campaign_armaments *>(options.campaign_progression),
            options.game_instance))
        {
            // The squad session will initiate the map change.
        }
        else
        {
            generate_event(_event_warning, "networking:game: main_game_goto_next_level() using non-networked path");
            csstrnzcpy(options.campaign_insertion_zone_set_name, "", NUMBEROF(options.campaign_insertion_zone_set_name));
            game_options_validate(&options);
            main_game_change(&options);
        }

        success = true;
    }

    return success;
}

static void main_game_internal_map_load_begin(bool reload_map)
{
    main_game_assert(1230, main_game_globals.game_loaded_status==(reload_map ? _game_loaded_status_map_reloading : _game_loaded_status_none));

    if (reload_map)
    {
        // Reuse the current level memory stage.
    }
    else
    {
        debug_physical_memory_monitor(&g_scenario_load_memory_monitor, "scenario_load");
        physical_memory_stage_push(_memory_stage_level_initialize);
    }

    main_game_globals.game_loaded_status = _game_loaded_status_map_loading;
}

static bool main_game_internal_map_load_complete(bool reload_map, s_game_options const * options)
{
    bool success = true;

    main_game_assert(1255, main_game_globals.game_loaded_status==_game_loaded_status_map_loading);
    vassert_tag_debug_untracked_jul_11_2011(1256, options != NULL, "options");

    if (reload_map)
    {
        // The current caches stay open during reload.
    }
    else
    {
        success &= main_game_internal_open_caches(options);
    }

    main_game_globals.game_loaded_status = _game_loaded_status_map_loaded;
    csstrnzcpy(main_game_globals.game_loaded_scenario_path, options->scenario_path, NUMBEROF(main_game_globals.game_loaded_scenario_path));

    return success;
}

static void main_game_internal_map_load_abort(bool reload_map)
{
    main_game_assert(1297, main_game_globals.game_loaded_status==_game_loaded_status_map_loading || main_game_globals.game_loaded_status==_game_loaded_status_map_loaded_failure || (reload_map && main_game_globals.game_loaded_status==_game_loaded_status_map_reloading));

    if (reload_map || main_game_globals.game_loaded_status == _game_loaded_status_map_loaded_failure)
    {
        main_game_internal_close_caches();
        scenario_unload();
    }

    physical_memory_stage_pop(_memory_stage_level_initialize);
    main_game_globals.game_loaded_status = _game_loaded_status_none;
}

static void main_game_internal_map_unload_begin(void)
{
    main_game_assert(1324, main_game_globals.game_loaded_status==_game_loaded_status_map_loaded);
    main_game_assert(1326, !bink_playback_active());

    main_game_internal_close_caches();

    main_game_globals.game_loaded_status = _game_loaded_status_map_unloading;
    csstrnzcpy(main_game_globals.game_loaded_scenario_path, "", NUMBEROF(main_game_globals.game_loaded_scenario_path));
}

static void main_game_internal_map_unload_complete(void)
{
    main_game_assert(1342, main_game_globals.game_loaded_status==_game_loaded_status_map_unloading);
    physical_memory_stage_pop(_memory_stage_level_initialize);
    main_game_globals.game_loaded_status = _game_loaded_status_none;
}

static void main_game_internal_pregame_load(void)
{
    main_game_assert(1356, main_game_globals.game_loaded_status==_game_loaded_status_none);

    physical_memory_stage_push(_memory_stage_map_type_configuration);
    physical_memory_stage_push(_memory_stage_level_initialize);
    texture_cache_open_pregame();

    main_game_globals.game_loaded_status = _game_loaded_status_pregame;
}

static void main_game_internal_pregame_unload(void)
{
    main_game_assert(1374, main_game_globals.game_loaded_status==_game_loaded_status_pregame);

    texture_cache_close_pregame();
    physical_memory_stage_pop(_memory_stage_level_initialize);
    physical_memory_stage_pop(_memory_stage_map_type_configuration);

    main_game_globals.game_loaded_status = _game_loaded_status_none;
}

static void main_game_internal_pregame_blocking_load(void)
{
    main_game_assert(1392, main_game_globals.game_loaded_status==_game_loaded_status_none);

    main_game_configure_map_memory_push(_map_memory_configuration_main_menu);
    physical_memory_stage_push(_memory_stage_level_initialize);
    texture_cache_open_pregame();

    main_game_globals.game_loaded_status = _game_loaded_status_pregame;
}

static void main_game_internal_pregame_blocking_unload(void)
{
    main_game_assert(1410, main_game_globals.game_loaded_status==_game_loaded_status_pregame);

    texture_cache_close_pregame();
    physical_memory_stage_pop(_memory_stage_level_initialize);

    main_game_globals.game_loaded_status = _game_loaded_status_none;
}

static bool main_game_internal_open_caches(s_game_options const * options)
{
    bool success = true;

    success &= scenario_language_pack_load();
    geometry_cache_open();
    texture_cache_open();
    sound_cache_open();
    cache_file_tag_resources_initialize_for_new_map(options->game_mode);
    main_predict_reset_for_map_reload();

    return success;
}

static void cache_file_tag_resources_initialize_for_new_map(e_game_mode game_mode)
{
    (void)game_mode;
}

static void main_game_internal_close_caches(void)
{
    sound_cache_close();
    texture_cache_close();
    geometry_cache_close();
    tag_resources_prepare_for_new_map();
    cache_file_tag_resources_dispose_from_old_map();
    scenario_language_pack_unload();
}

static void cache_file_tag_resources_dispose_from_old_map(void)
{
}

bool map_memory_configuration_is_main_menu(e_map_memory_configuration configuration)
{
    return configuration == _map_memory_configuration_main_menu;
}

bool map_memory_configuration_is_multiplayer(e_map_memory_configuration configuration)
{
    return configuration == _map_memory_configuration_multiplayer
        || configuration == _map_memory_configuration_multiplayer_saved_film;
}

bool map_memory_configuration_is_campaign(e_map_memory_configuration configuration)
{
    return configuration == _map_memory_configuration_campaign
        || configuration == _map_memory_configuration_campaign_saved_film
        || configuration == _map_memory_configuration_campaign_epilogue;
}

bool map_memory_configuration_is_campaign_epilogue(e_map_memory_configuration configuration)
{
    return configuration == _map_memory_configuration_campaign_epilogue;
}

bool map_memory_configuration_is_saved_film(e_map_memory_configuration configuration)
{
    return configuration == _map_memory_configuration_multiplayer_saved_film
        || configuration == _map_memory_configuration_campaign_saved_film;
}

static void main_game_configure_map_memory_push(e_map_memory_configuration desired_memory_configuration)
{
    if (desired_memory_configuration > _map_memory_configuration_none)
    {
        physical_memory_stage_push(_memory_stage_map_type_configuration);
        main_game_globals.map_memory_configuration = desired_memory_configuration;

        for (long index = 0; index < NUMBEROF(g_configure_memory_procs); index++)
        {
            if (g_configure_memory_procs[index].configure_memory_proc != NULL)
            {
                g_configure_memory_procs[index].configure_memory_proc(desired_memory_configuration);
            }
        }
    }
}

static void main_game_configure_map_memory(s_game_options const * options)
{
    e_map_memory_configuration desired_memory_configuration = compute_desired_map_memory_configuration(options);

    main_game_assert(1599, VALID_INDEX(desired_memory_configuration, k_map_memory_configuration_count));

    if (main_game_globals.game_loaded_status == _game_loaded_status_map_reloading)
    {
        main_game_assert(1605, options->load_level_only);
        main_game_assert(1606, desired_memory_configuration==main_game_globals.map_memory_configuration);
    }
    else if (main_game_globals.map_memory_configuration != desired_memory_configuration)
    {
        main_game_configure_map_memory_pop();
        main_game_configure_map_memory_push(desired_memory_configuration);
    }
}

static e_map_memory_configuration compute_desired_map_memory_configuration(s_game_options const * options)
{
    e_map_memory_configuration desired_memory_configuration = _map_memory_configuration_none;

    if (options != NULL)
    {
        switch (options->game_mode)
        {
        case _game_mode_shared:
            desired_memory_configuration = _map_memory_configuration_main_menu;
            break;

        case _game_mode_multiplayer:
            desired_memory_configuration = _map_memory_configuration_multiplayer;

            if (options->field_F9BC != _game_playback_none)
            {
                desired_memory_configuration = _map_memory_configuration_multiplayer_saved_film;
            }
            break;

        case _game_mode_campaign:
        case _game_mode_survival:
            desired_memory_configuration = _map_memory_configuration_campaign;

            if (options->field_F9BC != _game_playback_none)
            {
                desired_memory_configuration = _map_memory_configuration_campaign_saved_film;
            }
            else if (options->map_id == _map_id_campaign_epilogue)
            {
                desired_memory_configuration = _map_memory_configuration_campaign_epilogue;
            }
            break;

        default:
            break;
        }
    }

    return desired_memory_configuration;
}

static void main_game_configure_map_memory_pop(void)
{
    if (main_game_globals.map_memory_configuration > _map_memory_configuration_none)
    {
        for (long index = NUMBEROF(g_configure_memory_procs) - 1; index >= 0; index--)
        {
            if (g_configure_memory_procs[index].dispose_memory_proc != NULL)
            {
                g_configure_memory_procs[index].dispose_memory_proc();
            }
        }

        physical_memory_stage_pop(_memory_stage_map_type_configuration);
        main_game_globals.map_memory_configuration = _map_memory_configuration_none;
    }
}

static bool main_game_start(s_game_options const * options)
{
    long zone_set_index = scenario_zone_set_index_from_string(options->campaign_insertion_zone_set_name);
    main_override_zone_set(&zone_set_index);

    if (g_delay_load_variant_name[0] != '\0')
    {
        c_game_variant variant;
        e_game_mode variant_game_mode;

        if (game_engine_load_variant(g_delay_load_variant_name, &variant_game_mode, &variant))
        {
            s_game_options * mutable_options = const_cast<s_game_options *>(options);
            if (variant_game_mode == mutable_options->game_mode)
            {
                mutable_options->game_mode = variant_game_mode;
                mutable_options->game_variant = variant;
            }
            else
            {
                generate_event(_event_error, "main_game_start:variant was not of the correct gametype.");
            }
        }
        else
        {
            generate_event(_event_error, "main_game_start:could not find variant.");
        }

        csstrnzcpy(g_delay_load_variant_name, "", NUMBEROF(g_delay_load_variant_name));
    }

    c_profiler_deadlock_detection_control profiler_deadlock_control;
    c_wait_for_render_thread __render_thread_lock_1797(MAIN_GAME_SOURCE_FILE, 1797);

    bool success = false;

    game_initialize_for_new_map(options);
    scenario_activate_initial_designer_zones(zone_set_index);
    game_create_objects(_game_create_from_main);
    game_create_players();

    if (scenario_activate_initial_zone_set(zone_set_index))
    {
        game_start(_game_create_from_main);
        game_create_ai(_game_create_from_main);
        success = true;
    }

    if (success)
    {
        if (!game_is_ui_shell())
        {
            c_datamine datamine(0, "game start", 1, "main");
            data_mine_usability_add_basic_information(&datamine);
        }
    }
    else
    {
        game_dispose_from_old_map();
    }

    return success;
}

static void main_game_campaign_loaded(s_game_options const * options)
{
    vassert_tag_debug_untracked_jul_11_2011(1842, options != NULL, "options");
    main_game_assert(1843, game_in_progress() && game_is_campaign_or_survival());

    if (options->game_mode == _game_mode_campaign || options->game_mode == _game_mode_survival)
    {
        if (options->map_id != k_map_id_none)
        {
            user_interface_set_last_campaign_level(options->campaign_id, options->map_id);
        }
    }

    if (options->field_F9BC == _game_playback_none && !game_is_or_was_cooperative() && !game_is_survival())
    {
        e_controller_index controller_index = user_interface_get_reload_from_persistent_storage();
        if (controller_index != k_no_controller)
        {
            game_state_try_and_load_from_persistent_storage(controller_index);
            user_interface_set_reload_from_persistent_storage(k_no_controller);
        }

        s_global_preferences_campaign_state campaign_state;
        if (global_preferences_get_campaign_state(&campaign_state))
        {
            campaign_state.campaign_id = options->campaign_id;
            campaign_state.map_id = options->map_id;
            global_preferences_set_campaign_state(campaign_state);
        }
    }
}

static bool main_game_load_blocking(char const * scenario_path)
{
    bool success = main_load_map(scenario_path, static_cast<e_map_load_type>(2));
    return success;
}

static void main_menu_build_game_options(s_game_options * options)
{
    vassert_tag_debug_untracked_jul_11_2011(1909, options != NULL, "options");

    game_options_new(options);
    options->game_mode = _game_mode_shared;

    s_level_datum main_menu;
    if (levels_try_and_get_main_menu_map(&main_menu))
    {
        csstrnzcpy(options->scenario_path, main_menu.scenario_file, NUMBEROF(options->scenario_path));
    }
    else
    {
        csstrnzcpy(options->scenario_path, k_main_menu_scenario_tag, NUMBEROF(options->scenario_path));
    }

    game_options_setup_default_players(1, options);
}

static void data_mine_insert_single_player_game_options(char const * event_name)
{
    if (game_in_progress() && game_is_campaign_or_survival())
    {
        s_game_options const * current_game_options = NULL;
        current_game_options = game_options_get();

        if (current_game_options->machines.local_machine_exists)
        {
            c_datamine datamine(0, event_name, 2, "main", "game");

            data_mine_usability_add_basic_information(&datamine);
            datamine.add_long("campaign difficulty", current_game_options->campaign_difficulty);
            datamine.add_long("initial skulls", current_game_options->active_skulls.get_unsafe());
            data_mine_usability_add_all_players_positions(&datamine, 4);
        }
    }
}
