#pragma once
#ifndef __CAMPAIGN_METAGAME_H__
#define __CAMPAIGN_METAGAME_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_metagame_state
{
    unsigned char player_identifier[0x8]; // 0x0
    long points; // 0x8
    unsigned char m_pad_0C[0x28 - 0xC];
    long score; // 0x28
}; // 0x2C

struct s_metagame_state_secondary
{
    unsigned char m_pad_00[0x8];
    long deaths; // 0x8
    long betrayals; // 0xC
    unsigned char m_pad_10[0x1C - 0x10];
}; // 0x1C

typedef s_static_array<s_metagame_state_secondary, 4> t_metagame_secondary_stats;

struct s_campaign_metagame_runtime_globals
{
    enum e_metagame_flags { k_metagame_flag_count = 4 };
    s_static_array<s_metagame_state, 4> stats; // 0x0
};

struct s_campaign_metagame_runtime_globals_secondary
{
    long total_elapsed_tick_count; // 0x0
    unsigned char m_pad_04[0x74 - 0x4];
    s_static_array<s_metagame_state_secondary, 4> const & get_stats(void) const
    {
        return *reinterpret_cast<s_static_array<s_metagame_state_secondary, 4> const *>(m_pad_04);
    }
}; // 0x74
enum e_campaign_difficulty_level;
enum e_game_skulls;
struct s_campaign_metagame_bucket;
struct s_damage_reporting_info;

/* ---------- prototypes */

enum e_multiplayer_team;
extern long campaign_metagame_get_team_score(e_multiplayer_team team);

extern void campaign_metagame_save_to_game_state(long game_state_proc_flags);
extern void campaign_metagame_initialize_for_saved_game(long game_state_proc_flags);
extern bool campaign_metagame_enabled(void);
extern long campaign_metagame_get_player_score(long player_index);
extern s_campaign_metagame_runtime_globals const * campaign_metagame_runtime_globals_get(void);
extern s_campaign_metagame_runtime_globals_secondary const * campaign_metagame_runtime_globals_secondary_get(void);
extern float campaign_metagame_scenario_difficulty_multiplier_get(e_campaign_difficulty_level difficulty);
extern float campaign_metagame_scenario_skull_multiplier_get(e_game_skulls skull);
extern float campaign_metagame_scenario_skull_multiplier_get(c_flags<e_game_skulls, unsigned long, 17> skulls);
extern s_campaign_metagame_bucket const * campaign_metagame_object_bucket_get(long object_index);
extern void campaign_metagame_handle_incident_begin(void);
extern void campaign_metagame_handle_incident(long incident_name, long cause_object_index, long cause_player_index, long effect_object_index, long effect_player_index, s_damage_reporting_info const & damage_reporting_info);
extern void campaign_metagame_handle_incident_end(void);

/* ---------- globals */

extern char const * global_skull_names[];

/* ---------- public code */

#endif // __CAMPAIGN_METAGAME_H__
