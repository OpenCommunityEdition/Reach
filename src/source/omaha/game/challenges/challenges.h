#pragma once
#ifndef __CHALLENGES_H__
#define __CHALLENGES_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_challenge_progress_flag
{
    _challenge_progress_flag_matchmaking_multiplayer_game_won = 0,
    _challenge_progress_flag_campaign_mission_beaten = 1,
    _challenge_progress_flag_matchmaking_multiplayer_game_completed = 2,
    _challenge_progress_flag_enter_matchmaking_with_open_nat = 3,
    _challenge_progress_flag_complete_single_daily_challenge = 4,
    _challenge_progress_flag_complete_single_weekly_challenge = 5,
    _challenge_progress_flag_complete_all_daily_challenges_in_a_day = 6,
    _challenge_progress_flag_upload_film_clip_that_you_authored = 7,
    _challenge_progress_flag_enter_matchmaking_with_linked_bungie_net_account = 8,
    _challenge_progress_flag_wear_a_piece_of_armor_in_armory = 9,
    _challenge_progress_flag_auto_progress = 10,
    k_challenge_progress_flag_count = 11
};

/* ---------- definitions */

/* ---------- prototypes */

extern void challenge_handle_progress_flag(e_controller_index controller_index, e_challenge_progress_flag progress_flag);
extern void challenge_handle_progress_flag_warn_on_failure(e_controller_index controller_index, e_challenge_progress_flag progress_flag);

/* ---------- globals */

/* ---------- public code */

#endif // __CHALLENGES_H__

