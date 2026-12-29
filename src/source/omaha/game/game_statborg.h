#pragma once
#ifndef __GAME_STATBORG_H__
#define __GAME_STATBORG_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\player_configuration.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_game_engine_restoration_type;
enum e_multiplayer_team;

enum e_statborg_entry
{
    _statborg_entry_round_score = 0,
    _statborg_entry_total_score = 1,
    _statborg_entry_custom_stat = 2,
    k_statborg_entry_total_stat_count = 3,
    _statborg_entry_final_flag_bit = 3,
    k_statborg_indices_count = 16 + k_multiplayer_team_game_team_count
};

/* ---------- definitions */

struct s_game_statborg_common_stats
{
    short stats[k_statborg_entry_total_stat_count];
    bool final;
    unsigned char m_pad_07;
};

struct s_game_statborg_player_stats
{
    short stats[k_statborg_entry_total_stat_count];
    bool final;
    unsigned char m_pad_07;
    real_point3d spawn_position;
    float spawn_score;
    long spawn_time;
    long first_damage_taken_time;
    long first_damage_dealt_time;
    long first_kill_time;
};

struct s_game_statborg_team_stats
{
    short stats[k_statborg_entry_total_stat_count];
    bool final;
    unsigned char m_pad_07;
};

struct s_game_statborg_game_results_player_snapshot
{
    s_static_array<short, k_statborg_entry_total_stat_count> stats;
};

struct s_game_statborg_game_results_team_snapshot
{
    s_static_array<short, k_statborg_entry_total_stat_count> stats;
};

class c_game_statborg
{
public:
    c_game_statborg(void);
    void stats_initialize_for_new_map(void);
    bool finalized(void) const;
    void stats_start(void);
    void stats_pause(void);
    void stats_reset_for_round_switch(void);
    void stats_promote_to_authority(struct s_game_statborg_game_results_snapshot const * snapshot, e_game_engine_restoration_type restoration_type);
    void stats_finalize_for_game_end(void);
    static void build_statborg_baseline(long statborg_index, long state_data_size, void * state_data);
    void build_statborg_update(long statborg_index, c_flags<long, unsigned __int64, 64> * update_mask, long state_data_size, void * state_data);
    bool apply_statborg_update(long statborg_index, c_flags<long, unsigned __int64, 64> update_mask, long state_data_size, void const * state_data);
    void reset_player_stat(long player_index, e_statborg_entry statistic);
    void player_stat_max_candidate(long player_index, e_statborg_entry statistic, short candidate, bool propagate_to_teams);
    void adjust_player_stat(long player_index, e_statborg_entry statistic, short adjustment, long game_results_statistic, bool propagate_to_teams);
    short get_player_stat(long player_index, e_statborg_entry statistic);
    void reset_team_stat(e_multiplayer_team team_index, e_statborg_entry statistic);
    void team_stat_max_candidate(e_multiplayer_team team_index, e_statborg_entry statistic, short candidate);
    void adjust_team_stat(e_multiplayer_team team_index, e_statborg_entry statistic, short adjustment, long game_results_statistic);
    short get_team_stat(e_multiplayer_team team_index, e_statborg_entry statistic);
    short get_player_final_score(long player_index);
    short get_team_final_score(e_multiplayer_team team_index);
    void player_added(long player_index);
    static void player_left(long player_index);
    static void player_rejoined(long player_index);
    static void player_deleted(long player_index);
    void player_indices_swapped(long player_absolute_index_a, long player_absolute_index_b);
    static void player_changed_indices(long player_old_index, long player_new_index);
    void player_changed_teams(long player_index, short old_team_index, short new_team_index);
    void clear_player_stats(long player_index);
    void handle_incident(long incident_name, long cause_player_index, long effect_player_index);
    void record_damage(long unit_index, float damage_amount, long attacker_player_index, long defender_player_index, e_multiplayer_team attacker_team);
    void record_player_spawn(long player_index, long unit_index, float spawn_score);
    void build_game_results_snapshot(struct s_game_statborg_game_results_snapshot * snapshot) const;

private:
    void set_player_stat(long player_index, e_statborg_entry statistic, short value);
    void set_team_stat(long team_index, e_statborg_entry statistic, short value);
    s_game_statborg_common_stats * get_common_stats(long statborg_index);
    long get_statborg_index_from_player_index(long player_index);
    long get_statborg_index_from_team_index(long team_index);
    long get_absolute_player_index_from_statborg_index(long statborg_index);
    long get_team_index_from_statborg_index(long statborg_index);
    bool is_player_index(long statborg_index);
    bool is_team_index(long statborg_index);
    void record_player_kill(long player_index);
    void record_player_death(long player_index);
    void record_player_assist(long player_index);
    void reset_spawn_profiler(void);

    s_game_statborg_player_stats m_player_stats[16];
    s_game_statborg_team_stats m_team_stats[k_multiplayer_team_game_team_count];
    bool m_stats_active;
    c_flags<long, unsigned __int64, 64> m_dirty_flags[k_statborg_indices_count];
    bool m_finalized;
};

struct s_game_statborg_game_results_snapshot
{
    s_game_statborg_game_results_snapshot(void);

    union
    {
    unsigned char m_data[198];
        struct
        {
            bool valid;
            c_flags<long, unsigned short, 16> player_exists;
            s_static_array<s_game_statborg_game_results_player_snapshot, 16> players;
            c_flags<long, unsigned short, 16> team_exists;
            s_static_array<s_game_statborg_game_results_team_snapshot, 16> teams;
        };
    };
};

/* ---------- prototypes */

/* ---------- globals */

extern bool game_engine_debug_statborg;

/* ---------- public code */

#endif // __GAME_STATBORG_H__
