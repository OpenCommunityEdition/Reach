#pragma once
#ifndef __USER_INTERFACE_EXIT_EXPERIENCE_H__
#define __USER_INTERFACE_EXIT_EXPERIENCE_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\math\color_math.h"

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

struct s_exit_experience_commendation_delta
{
    long progress;
    long commendation_index;
};

struct s_exit_experience_commendation
{
    long name;
    long previous_progress;
    long current_progress;
};

struct s_exit_experience_challenge
{
    long category_index;
    long challenge_index;
    long cookie_reward;
};

struct s_exit_experience_result
{
    long game_complete_cookies;
    long time_spent_cookies;
    long winning_cookies;
    long hopper_cookies;
    long invasion_cookies;
    long commendation_cookies;
    long challenge_cookies;
    long achievement_cookies;
    long jackpot_cookies;
    long heat_cookies;
    s_exit_experience_commendation commendations[8];
    long commendation_count;
    s_exit_experience_challenge challenges[10];
    long challenge_count;
    long achievement_count;
    long previous_cookies;
    long current_cookies;
    long spent_cookies;
    bool is_matchmade_game;
    bool show_postgame_stats;
    bool auto_display;
    s_player_configuration configuration;
    union
    {
        rgb_color model_colors[4];
    rgb_color colors[k_maximum_change_colors];
    };
};

struct s_user_interface_exit_experience_globals
{
    bool initialized;
    bool valid;
    unsigned __int64 player_xuid;
    s_persistent_reward_state initial_reward_state;
    s_exit_experience_challenge challenges[10];
    long challenge_count;
    long achievement_count;
    bool map_previously_completed;
    s_exit_experience_result result;
};

/* ---------- prototypes */

extern void user_interface_exit_experience_initialize(void);
extern void user_interface_exit_experience_dispose(void);
extern void user_interface_exit_experience_initialize_for_new_map(void);
extern void user_interface_exit_experience_dispose_from_old_map(void);
extern void user_interface_exit_experience_update(void);
extern void user_interface_exit_experience_notify_auto_display(void);
extern void user_interface_exit_experience_notify_achievement_achieved(e_controller_index controller_index);
extern s_exit_experience_result const * user_interface_exit_experience_state_get(void);

extern void user_interface_exit_experience_notify_challenge_completed(e_controller_index controller_index, long category_index, long challenge_index, long cookie_reward);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_EXIT_EXPERIENCE_H__

