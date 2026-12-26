#pragma once
#ifndef __GAME_SAVE_H__
#define __GAME_SAVE_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_save_failure_reason
{
    _game_save_failure_reason_none = 0,
    _not_enough_time_since_last_save,
    _game_allegiance_betrayal_exists,
    _ai_enemies_can_see_player,
    _dangerous_projectiles_near_player,
    _dangerous_items_near_player,
    _dangerous_effects_near_player,
    _any_unit_is_dangerous,
    _players_any_are_in_the_air,
    _players_any_are_near_death,
    _players_any_are_dead,
    _players_any_are_in_the_soft_kill_volume,
    _game_is_lost,
    _vehicle_moving_near_any_player,
    _vehicle_about_to_detonate_near_any_player,
    _player_is_reading_terminal,
    _hs_runtime_nondeterministic_threads_running,
    k_game_save_failure_reason_count
};

enum
{
    _game_save_priority_none = 0,
    _game_save_priority_safe,
    _game_save_priority_no_timeout,
    _game_save_priority_immediate,
    _game_save_priority_cinematic_skip,
    k_game_save_priority_count
};

/* ---------- definitions */

struct s_game_save_globals
{
    long save_priority;
    long ticks_until_next_save_check;
    long save_start_time;
    long safe_interval_count;
    long time_of_last_game_save;
    long unsafe_object_index;
    c_enum<e_game_save_failure_reason, char, _game_save_failure_reason_none, k_game_save_failure_reason_count> last_failure_reason;
};

/* ---------- prototypes */

extern void __tls_set_g_game_save_globals_allocator(void * new_address);
extern void game_save_initialize(void);
extern void game_save_dispose(void);
extern void game_save_initialize_for_new_map(void);
extern void game_save_dispose_from_old_map(void);
extern bool game_safe_to_save(void);
extern bool game_safe_to_speak(void);
extern bool game_all_quiet(void);
extern bool game_saving(void);
extern void game_save_cancel(void);
extern void game_save_cinematic_skip(void);
extern void game_save_immediate(void);
extern void game_save_no_timeout(void);
extern void game_save_safe(void);
extern void game_save_update(void);
extern long game_save_time_since_last_save(void);

/* ---------- globals */

extern bool debug_game_save;

/* ---------- public code */

#endif // __GAME_SAVE_H__

