#ifndef __LOADING_H__
#define __LOADING_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum e_scenario_type
{
    k_scenario_type_none = -1,
    _scenario_type_solo = 0,
    _scenario_type_multiplayer = 1,
    _scenario_type_main_menu = 2,
    _scenario_type_multiplayer_shared = 3,
    _scenario_type_single_player_shared = 4,
    k_scenario_type_count
};

enum e_map_load_status
{
    _map_load_status_none = 0,
    _map_load_status_waiting_for_load = 1,
    _map_load_status_load_in_progress = 2,
    _map_load_status_loaded = 3,
    _map_load_status_load_failed = 4,
    k_map_load_status_count
};

enum e_map_load_type
{
    _map_load_type_1 = 1,
    k_map_load_type_count
};

enum e_basic_loading_phase
{
    _basic_loading_phase_none = -1,
    _basic_loading_phase_map_copy = 0,
    _basic_loading_phase_tags = 1,
    _basic_loading_phase_resources = 2,
    k_basic_loading_phase_count = 3,
};

/* ---------- definitions */

enum e_game_mode;
enum e_main_pregame_frame;
template<long k_maximum_count> class c_static_wchar_string;

struct loading_globals_definition
{
    char const * blocking_map_name;
    long blocking_zone_set_index;
    bool tag_load_in_progress;
    bool tag_sync_in_progress;
    unsigned long tag_load_start_milliseconds;
    long zone_set_index;
    char map_or_zone_name[256];
    unsigned long tag_load_progress_start_milliseconds;
    unsigned long tag_load_progress_last_milliseconds;
    unsigned long tag_load_progress_group_tag;
    c_static_string<256> tag_load_progress_name;
    unsigned long spinner_frame;
    bool basic_progress_enabled;
    bool basic_progress_sizes_valid;
    e_basic_loading_phase basic_progress_phase;
    float basic_progress_maximum_bytes[k_basic_loading_phase_count];
    float basic_progress_current_bytes[k_basic_loading_phase_count];
    float basic_progress_fraction;
    bool spinner_enabled;
    bool progress_valid;
    c_static_string<256> progress_string;
    c_static_string<256> status_string;
};

/* ---------- prototypes */

extern void main_tag_sync_begin(void);
extern e_map_load_status main_load_map_status_with_insertion_point(short insertion_point, char const * scenario_path);
extern bool main_load_map_with_insertion_point(short insertion_point, char const * scenario_path, e_map_load_type load_type);
extern float main_load_map_loading_progress(e_scenario_type scenario_type, short insertion_point, char const * scenario_path);
extern void main_tag_sync_end(void);
extern void loading_basic_progress_phase_begin(enum e_basic_loading_phase phase, unsigned long total_size);
extern void loading_basic_progress_phase_end(void);
extern float loading_basic_progress_get(void);
extern bool main_blocking_load_in_progress(float * out_progress);
extern void main_loading_initialize(void);
extern void main_loading_enable_spinner(bool enable);
extern void main_loading_idle(void);
extern bool main_loading_is_idle(void);
extern bool cache_files_copy_in_progress(void);
extern void main_loading_dispose(void);
extern bool main_load_map(char const * map_name, enum e_map_load_type map_load_type);
extern enum e_map_load_status main_load_map_status(char const * map_name);
extern bool main_load_next_map_loading(void);
extern void main_tag_load_begin(enum e_game_mode game_mode, long zone_set_index, char const * map_or_zone_name);
extern void main_tag_load_end(void);
extern void main_tag_load_progress(unsigned long group_tag, char const * name);
extern bool loading_will_use_ship_loading_screen(void);
extern enum e_main_pregame_frame main_loading_get_loading_status(class c_static_wchar_string<12288> * loading_progress_string);
extern bool main_loading_actually_using_shipping_loading_screen(void);
extern void loading_basic_progress_enable(char const * map_name, long zone_set_index);
extern void loading_basic_progress_update_phase_sizes(void);
extern bool cache_files_get_file_progress_sizes(char const * map_name, long zone_set_index, unsigned long * out_tag_size, unsigned long * out_resource_size_hdd, unsigned long * out_resource_size_dvd);
extern void loading_basic_progress_update_size(unsigned long bytes_remaining);
extern void loading_basic_progress_update_fraction(float progress_fraction);
extern void loading_basic_progress_complete(void);
extern void loading_basic_progress_disable(void);
extern bool loading_basic_progress_enabled(void);
extern bool loading_basic_progress_keep_pumping(void);
extern void loading_basic_progress_force_cleanup(void);

/* ---------- globals */

extern bool disable_progress_screen;

/* ---------- public code */

#endif // __LOADING_H__
