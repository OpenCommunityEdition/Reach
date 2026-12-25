#pragma once
#ifndef __GAME_H__
#define __GAME_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_simulation_type
{
    _game_simulation_none = 0,
    _game_simulation_local = 1,
    _game_simulation_synchronous_client = 2,
    _game_simulation_synchronous_server = 3,
    _game_simulation_distributed_client = 4,
    _game_simulation_distributed_server = 5,
    k_game_simulation_count = 6
};

/* ---------- definitions */

struct s_game_cluster_bit_vectors
{
    s_static_array<c_big_flags_typed_no_init<long, 255>, 16> bit_vectors;
};

/* ---------- prototypes */

extern void game_finish(void);
extern void game_get_determinism_versions(long * out_determinism_version, long * out_compatible_determinism_version);
extern void game_simulation_set(e_game_simulation_type simulation_type);
extern bool game_options_valid(void);
extern bool game_in_progress(void);
extern bool game_is_ui_shell(void);
extern bool game_is_playback(void);
extern bool game_is_finished(void);
extern bool game_is_campaign_or_survival(void);
extern bool game_is_multiplayer(void);
extern bool game_is_survival(void);
extern bool game_is_authoritative(void);
extern bool game_is_server(void);
extern bool game_is_predicted(void);
extern bool game_in_editor(void);
extern void game_options_validate_for_saved_game(long game_state_proc_flags);
extern unsigned long game_get_active_structure_bsp_mask(void);
extern long game_coop_player_count(void);

extern enum e_game_mode game_mode_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_H__
