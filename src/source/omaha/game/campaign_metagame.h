#pragma once
#ifndef __CAMPAIGN_METAGAME_H__
#define __CAMPAIGN_METAGAME_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_campaign_metagame_runtime_globals_secondary
{
    long total_elapsed_tick_count; // 0x0
    unsigned char m_pad_04[0x74 - 0x4];
}; // 0x74
enum e_game_skulls;
struct s_campaign_metagame_bucket;
struct s_damage_reporting_info;

/* ---------- prototypes */

extern void campaign_metagame_save_to_game_state(long game_state_proc_flags);
extern void campaign_metagame_initialize_for_saved_game(long game_state_proc_flags);
extern bool campaign_metagame_enabled(void);
extern long campaign_metagame_get_player_score(long player_index);
extern s_campaign_metagame_runtime_globals_secondary const * campaign_metagame_runtime_globals_secondary_get(void);
extern float campaign_metagame_scenario_skull_multiplier_get(c_flags<e_game_skulls, unsigned long, 17> skulls);
extern s_campaign_metagame_bucket const * campaign_metagame_object_bucket_get(long object_index);
extern void campaign_metagame_handle_incident_begin(void);
extern void campaign_metagame_handle_incident(long incident_name, long cause_object_index, long cause_player_index, long effect_object_index, long effect_player_index, s_damage_reporting_info const & damage_reporting_info);
extern void campaign_metagame_handle_incident_end(void);

/* ---------- globals */

extern char const * global_skull_names[];

/* ---------- public code */

#endif // __CAMPAIGN_METAGAME_H__

