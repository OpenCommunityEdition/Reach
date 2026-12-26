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

/* ---------- prototypes */

extern void campaign_metagame_save_to_game_state(long game_state_proc_flags);
extern void campaign_metagame_initialize_for_saved_game(long game_state_proc_flags);
extern bool campaign_metagame_enabled(void);
extern long campaign_metagame_get_player_score(long player_index);
extern s_campaign_metagame_runtime_globals_secondary const * campaign_metagame_runtime_globals_secondary_get(void);
extern float campaign_metagame_scenario_skull_multiplier_get(c_flags<e_game_skulls, unsigned long, 17> skulls);

/* ---------- globals */

extern char const * global_skull_names[];

/* ---------- public code */

#endif // __CAMPAIGN_METAGAME_H__

