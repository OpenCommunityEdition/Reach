#ifndef __LOADING_H__
#define __LOADING_H__
#pragma once

/* ---------- headers */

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
    _basic_loading_phase_resources = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void main_tag_sync_begin(void);
extern e_map_load_status main_load_map_status_with_insertion_point(short insertion_point, char const * scenario_path);
extern bool main_load_map_with_insertion_point(short insertion_point, char const * scenario_path, e_map_load_type load_type);
extern float main_load_map_loading_progress(e_scenario_type scenario_type, short insertion_point, char const * scenario_path);
extern void main_tag_sync_end(void);
extern void loading_basic_progress_phase_begin(enum e_basic_loading_phase phase, unsigned long total_size);
extern void loading_basic_progress_phase_end(void);
extern bool main_blocking_load_in_progress(float * out_progress);

/* ---------- globals */

/* ---------- public code */

#endif // __LOADING_H__
