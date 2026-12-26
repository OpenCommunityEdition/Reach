#ifndef __SIMULATION_GAME_ENGINE_GLOBALS_H__
#define __SIMULATION_GAME_ENGINE_GLOBALS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_simulation_game_engine_globals_update_flag
{
    _simulation_game_engine_globals_update_team_mapping_bit = 0,
    _simulation_game_engine_globals_update_team_shared_lives_bit = 1,
    _simulation_game_engine_globals_update_round_timer_bit = 5,
    _simulation_game_engine_globals_update_sudden_death_timer_bit = 6,
    _simulation_game_engine_globals_update_grace_period_timer_bit = 7,
    _simulation_game_engine_globals_update_megalo_low_priority_variables_bit = 9,
    _simulation_game_engine_globals_update_megalo_high_priority_variables_bit = 10
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ENGINE_GLOBALS_H__

