#pragma once
#ifndef __GAME_COMPLETION_REWARDS_H__
#define __GAME_COMPLETION_REWARDS_H__

/* ---------- headers */

#include "omaha\game\player_rewards\game_completion_rewards_definitions.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

struct s_game_completion_results
{
    long category; // 0x0, e_game_completion_rewards_category
    union
    {
        long difficulty_level; // 0x4
        long multiplayer_mode; // 0x4, e_game_completion_rewards_multiplayer_mode
    };
    long game_duration_seconds; // 0x8
    bool winner; // 0xC
    bool performance_bonus; // 0xD
}; // 0x10

struct s_game_completion_overrides
{
    bool valid; // 0x0
    float cookie_earn_scaling_factor; // 0x4
    float cookie_winner_bonus_scaling_factor; // 0x8
    float cookie_performance_scaling_factor; // 0xC
}; // 0x10

struct s_game_completion_cookie_result
{
    long time_spent_cookies; // 0x0
    long time_spent_and_performance_cookies; // 0x4
}; // 0x8

/* ---------- prototypes */

extern bool game_completion_rewards_get_cookie_award(e_controller_index controller_index, s_game_completion_results const * results, s_game_completion_overrides const * overrides, s_game_completion_cookie_result * cookie_result_out);
extern s_game_completion_rewards_globals const * game_completion_rewards_globals_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_COMPLETION_REWARDS_H__
