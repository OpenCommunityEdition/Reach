#pragma once
#ifndef __GAME_COMPLETION_REWARDS_DEFINITIONS_H__
#define __GAME_COMPLETION_REWARDS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_game_completion_rewards_category
{
    _game_completion_rewards_category_campaign = 0,
    _game_completion_rewards_category_firefight = 1,
    _game_completion_rewards_category_multiplayer = 2,
    _game_completion_rewards_category_never_online = 3,
    k_number_of_toplevel_categories = 4
};

enum e_game_completion_rewards_multiplayer_mode
{
    _game_completion_rewards_multiplayer_mode_arena = 0,
    _game_completion_rewards_multiplayer_mode_invasion = 1,
    _game_completion_rewards_multiplayer_mode_bungie = 2,
    _game_completion_rewards_multiplayer_mode_custom = 3,
    k_number_of_multiplayer_game_modes = 4
};

/* ---------- definitions */

struct s_game_completion_rewards_globals
{
    static long const k_max_falloff_curve_points = 15;
    static long const k_number_of_subcategories = 4;

    struct s_falloff_point
    {
        short start_time; // 0x0, minutes into the game after which this value applies
        short cookies_per_minute; // 0x2
    }; // 0x4

    struct s_reward_definition
    {
        long initial_cookies_per_minute; // 0x0
        float hopper_scaling_factor; // 0x4
        float winner_scaling_factor; // 0x8
        float performance_scaling_factor; // 0xC
        s_tag_block cpm_falloff_curve; // 0x10, s_falloff_point
    }; // 0x1C

    struct s_category
    {
        s_tag_block subcategories[k_number_of_subcategories]; // 0x0, s_reward_definition; indexed by difficulty or multiplayer mode
    }; // 0x30

    s_tag_block categories[k_number_of_toplevel_categories]; // 0x0, s_category
}; // 0x30

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_COMPLETION_REWARDS_DEFINITIONS_H__
