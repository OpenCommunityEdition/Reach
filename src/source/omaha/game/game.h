#pragma once
#ifndef __GAME_H__
#define __GAME_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_maximum_multiplayer_players = 16
};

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

enum e_game_skulls;

struct s_game_cluster_bit_vectors
{
    s_static_array<c_big_flags_typed_no_init<long, 255>, 16> bit_vectors;
};

/* ---------- prototypes */

extern void game_clusters_set(s_game_cluster_bit_vectors * clusters, struct s_cluster_reference cluster_reference, bool value);
extern bool game_clusters_test(s_game_cluster_bit_vectors const * clusters, struct s_cluster_reference cluster_reference);
extern void game_clusters_fill(s_game_cluster_bit_vectors * clusters, bool value);
extern s_game_cluster_bit_vectors const * game_get_cluster_pvs(void);
extern s_game_cluster_bit_vectors const * game_get_cluster_pvs_local(void);

extern bool game_is_campaign(void);
extern bool game_in_editor(void);

extern void game_finish(void);
extern void game_get_determinism_versions(long * out_determinism_version, long * out_compatible_determinism_version);
extern void game_simulation_set(e_game_simulation_type simulation_type);
extern e_game_simulation_type game_simulation_get(void);
extern bool game_is_campaign_or_survival(void);
extern bool game_is_or_was_cooperative(void);
extern bool game_is_networked(void);
extern bool game_is_authoritative_playback(void);
extern bool game_is_lost(void);
extern bool game_is_multiplayer(void);
extern bool game_is_survival(void);
extern bool game_is_authoritative(void);
extern bool game_is_server(void);
extern bool game_is_synchronous_networking(void);
extern bool game_is_predicted(void);
extern bool game_is_playback(void);
extern void game_options_validate_for_saved_game(long game_state_proc_flags);
extern unsigned long game_get_active_structure_bsp_mask(void);
extern long game_coop_player_count(void);
extern enum e_campaign_difficulty_level game_difficulty_level_get(void);

enum e_multiplayer_team;
extern long game_get_recently_spawned_grace_period_seconds(e_multiplayer_team team);
extern long game_coop_player_count_of_team(class c_game_team const & team);

extern enum e_game_mode game_mode_get(void);
extern void game_options_setup_default_players(long player_count, struct s_game_options * options);
extern bool game_skull_is_active(e_game_skulls skull);
extern void game_set_active_skulls(c_flags<e_game_skulls, unsigned long, 17> const & active_skulls);
extern c_flags<e_game_skulls, unsigned long, 17> game_get_active_skulls(void);

extern bool game_is_available(void);
extern bool game_in_progress(void);
extern bool game_is_ui_shell(void);
extern bool game_survival_allow_respawn(long player_index);
extern bool game_options_valid(void);
extern bool game_is_finished(void);
extern struct s_game_performance_throttle_profile const * game_performance_throttle_profile_get(void);
extern bool game_is_cooperative(void);
extern bool game_coop_allow_respawn(void);

/* ---------- globals */

extern char const * global_campaign_difficulty_level_names[];
extern struct s_string_list_definition global_campaign_difficulty_flags;

/* ---------- public code */

#endif // __GAME_H__
