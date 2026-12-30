#pragma once
#ifndef __MAIN_GAME_H__
#define __MAIN_GAME_H__

/* ---------- headers */

#include "omaha\game\game_options.h"

/* ---------- constants */

enum e_game_loaded_status
{
    _game_loaded_status_none = 0,
    _game_loaded_status_map_loading = 1,
    _game_loaded_status_map_loaded = 2,
    _game_loaded_status_map_loaded_failure = 3,
    _game_loaded_status_map_unloading = 4,
    _game_loaded_status_map_reloading = 5,
    _game_loaded_status_pregame = 6,
    k_game_loaded_status_count = 7
};

enum e_simulation_abort_reason
{
    _simulation_abort_reason_0 = 0,
    _simulation_abort_reason_exiting_in_match = 1,
    _simulation_abort_reason_2 = 2,
    k_simulation_abort_reason_count
};

enum e_network_join_queue_mode
{
    _network_join_closed_to_all_joins = 0,
    _network_join_queue_mode_1 = 1,
    _network_join_open_to_join_posse = 2,
    _network_join_queue_joins_to_group = 3,
    _network_join_process_queued_group_joins = 4,
    _network_join_queue_closed_while_in_match = 5,
    k_network_join_queue_mode_count
};

/* ---------- definitions */

class c_network_session_parameters;

enum e_map_memory_configuration;

struct s_physical_memory_monitor
{
    unsigned char m_data[8];
};

class c_profiler_deadlock_detection_control
{
public:
    c_profiler_deadlock_detection_control(void);
    ~c_profiler_deadlock_detection_control(void);
};

struct s_main_game_globals
{
    s_main_game_globals(void);

    e_map_memory_configuration map_memory_configuration;
    e_game_loaded_status game_loaded_status;
    char game_loaded_scenario_path[260];
    bool map_reset_in_progress;
    bool map_reset_preserve_simulation;
    bool map_advance_pending;
    bool map_change_pending;
    bool map_change_pending_unload;
    unsigned char m_pad_111[3];
    unsigned long map_change_initiate_time;
    unsigned long map_change_timer;
    unsigned char m_pad_11C[4];
    s_game_options pending_game_options;
    bool load_core_on_game_launch;
    char core_name[255];
};

struct s_configure_memory
{
    void (*dispose_memory_proc)(void);
    void (*configure_memory_proc)(e_map_memory_configuration);
};

/* ---------- globals */

extern char g_delay_load_variant_name[];
extern bool debug_load_panic_to_main_menu;

/* ---------- prototypes */

extern void saved_film_manager_memory_initialize(e_map_memory_configuration memory_configuration);
extern void saved_film_manager_memory_dispose(void);
extern void cache_file_tag_resources_memory_initialize(e_map_memory_configuration memory_configuration);
extern void cache_file_tag_resources_memory_dispose(void);
extern void main_game_initialize(void);
extern void main_game_launch_default(void);
extern void main_game_reset_map(bool use_new_random_seed, bool preserve_simulation);
extern bool main_game_reset_preserve_simulation(void);
extern void main_game_change_abort(void);
extern void main_game_change_update(void);
extern bool main_game_change_immediate(s_game_options const * options);
extern void main_game_reload_map_by_name(char const * map_name, char const * initial_zone_set_name);
extern void main_game_request_level_advance(void);
extern void main_game_notify_language_change(e_language language);
extern bool main_game_load_map(s_game_options const * options);
extern void cache_files_copy_pause(void);
extern void cache_files_copy_resume(void);
extern void main_game_cleanup_loading_screen(void);
extern void main_game_unload_and_prepare_for_next_game(s_game_options const * next_game_options);
extern bool main_game_loaded_pregame(void);
extern char const * main_game_loaded_map_name(void);
extern e_map_id main_game_pending_map_id(void);
extern e_game_mode main_game_pending_game_mode(void);
extern void main_game_load_panic(void);
extern void main_game_load_from_core_name(char const * core_name);
extern void main_game_load_from_core(void);
extern void main_game_editor_world_controller_update(void);
extern void main_menu_launch_force(void);
extern void game_load_variant_on_next_map_load_or_reset(char const * variant_name);
extern void main_game_reload_map(char const * zone_set_name);
extern bool main_game_change_in_progress(void);
extern bool main_game_reset_in_progress(void);
extern bool main_game_loaded_map(void);
extern void main_game_change(s_game_options const * options);
extern void main_save_and_exit_campaign_immediately(void);
extern bool map_memory_configuration_is_main_menu(e_map_memory_configuration configuration);
extern bool map_memory_configuration_is_campaign(e_map_memory_configuration configuration);
extern bool map_memory_configuration_is_saved_film(e_map_memory_configuration configuration);
extern void main_menu_launch(void);
extern void game_load_variant_and_reset_map(char const * variant_name);

extern bool game_in_progress(void);
extern bool game_is_campaign(void);
extern bool game_is_playback(void);
extern bool game_is_ui_shell(void);
extern bool game_is_predicted(void);

extern bool simulation_aborted(void);
extern e_simulation_abort_reason simulation_get_aborted_reason(void);
extern void simulation_end(e_simulation_abort_reason reason);
extern void simulation_must_close_saved_film(void);

extern void network_join_set_join_queue_mode(e_network_join_queue_mode mode);
extern void network_banhammer_upload_network_statistics(void);
extern void player_rewards_notify_game_starting(void);
extern void utf8_string_to_wchar_string(utf8 const * source, wchar_t * destination, long max_chars, long * out_length);

extern t_network_session_parameter_mask user_interface_get_required_session_parameter_mask_for_ui_game_mode(e_gui_game_mode mode);
extern bool user_interface_session_parameters_are_valid_for_ui_game_mode(c_network_session_parameters const * parameters);

#endif // __MAIN_GAME_H__
