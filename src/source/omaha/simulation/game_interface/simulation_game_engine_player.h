#ifndef __SIMULATION_GAME_ENGINE_PLAYER_H__
#define __SIMULATION_GAME_ENGINE_PLAYER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_simulation_game_engine_player_update_flag
{
    _simulation_game_engine_player_update_shield_vitality_traits_bit = 2,
    _simulation_game_engine_player_update_weapons_traits_bit = 3,
    _simulation_game_engine_player_update_movement_traits_bit = 4,
    _simulation_game_engine_player_update_appearance_traits_bit = 5,
    _simulation_game_engine_player_update_sensor_traits_bit = 6,
    _simulation_game_engine_player_update_megalo_low_priority_variables_bit = 24,
    _simulation_game_engine_player_update_megalo_high_priority_variables_bit = 25
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ENGINE_PLAYER_H__

