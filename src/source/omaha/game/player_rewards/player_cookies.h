#pragma once
#ifndef __PLAYER_COOKIES_H__
#define __PLAYER_COOKIES_H__

/* ---------- headers */

#include "blamlib\player_grades.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_cookie_award_host_authoritative_type
{
    _cookie_award_host_authoritative_type_invasion = 0,
    _cookie_award_host_authoritative_type_bounties = 1,
    _cookie_award_host_authoritative_type_heat = 2,
    _cookie_award_host_authoritative_type_mission_scripting = 3,
    k_cookie_award_host_authoritative_type_count = 4
};

enum e_cookie_award_client_authoritative_type
{
    _cookie_award_client_authoritative_type_commendation = 0,
    _cookie_award_client_authoritative_type_challenge = 1,
    _cookie_award_client_authoritative_type_achievement = 2,
    _cookie_award_client_authoritative_type_console_scripting = 3,
    _cookie_award_client_authoritative_type_game_complete = 4,
    _cookie_award_client_authoritative_type_time_spent = 5,
    _cookie_award_client_authoritative_type_winning = 6,
    _cookie_award_client_authoritative_type_hopper = 7,
    _cookie_award_client_authoritative_type_slot_machine = 8,
    _cookie_award_client_authoritative_type_lsp_jackpot = 9,
    k_cookie_award_client_authoritative_type_count = 10
};

/* ---------- definitions */

/* ---------- prototypes */

extern long player_rewards_reconcile_cookies_from_game_results(e_controller_index controller_index, long cookies_already_awarded, long cookies_in_game_results, e_cookie_award_host_authoritative_type award_type);
extern long player_rewards_add_cookies_direct(e_controller_index controller_index, long cookie_count, bool bypass_daily_caps);
extern bool player_rewards_add_cookies_to_controller_hs(e_controller_index controller_index, long cookie_count);
extern bool player_rewards_add_cookies_to_controller(e_controller_index controller_index, long cookie_count, e_cookie_award_client_authoritative_type award_type);
extern bool player_rewards_add_cookies_local(e_controller_index controller_index, long cookie_count, e_cookie_award_client_authoritative_type award_type);
extern bool player_rewards_add_cookies_to_player_hs(long player_index, long cookie_count);
extern bool player_rewards_add_cookies_to_player(long player_index, long cookie_count, e_cookie_award_host_authoritative_type award_type);
extern long player_rewards_get_cookie_total(e_controller_index controller_index);
extern long player_rewards_get_spent_cookies(e_controller_index controller_index);
extern long player_rewards_get_available_cookies(e_controller_index controller_index);
extern void player_rewards_notify_grade_advancement(e_controller_index controller_index, e_player_grade old_grade, e_player_grade new_grade);
extern void player_rewards_notify_sub_grade_advancement(e_controller_index controller_index, e_player_sub_grade old_sub_grade, e_player_sub_grade new_sub_grade);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_COOKIES_H__
