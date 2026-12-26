#pragma once
#ifndef __PLAYER_GRADES_H__
#define __PLAYER_GRADES_H__

/* ---------- headers */

#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_player_grade
{
    k_player_grade_none = -1,
    _player_grade_0 = 0
};

enum e_player_sub_grade
{
    _player_sub_grade_0 = 0,
    k_player_sub_grade_count = 5
};

/* ---------- definitions */

/* ---------- prototypes */

extern e_player_grade operator++(e_player_grade & grade, int);
extern e_player_sub_grade operator++(e_player_sub_grade & sub_grade, int);
extern bool player_rewards_grade_and_subgrade_available(e_controller_index controller_index);
extern e_player_grade player_rewards_get_controller_grade(e_controller_index controller_index);
extern e_player_sub_grade player_rewards_get_controller_sub_grade(e_controller_index controller_index);

extern long player_rewards_get_controller_current_grade_name(e_controller_index controller_index);
extern long player_rewards_get_controller_next_grade_name(e_controller_index controller_index);
extern long player_rewards_get_controller_current_grade_cookie_threshold(e_controller_index controller_index);
extern long player_rewards_get_controller_next_grade_cookie_threshold(e_controller_index controller_index);
extern e_player_grade player_rewards_get_grade(long cookie_count);
extern e_player_sub_grade player_rewards_get_sub_grade(long cookie_count);
extern bool player_rewards_get_grade_cookie_definition(e_player_grade grade, e_player_sub_grade sub_grade, s_player_sub_grade_definition * definition);
extern bool player_rewards_grade_is_or_exceeds_max_grade(e_player_grade grade, e_player_sub_grade sub_grade);
extern bool player_rewards_get_next_grade_cookie_definition(e_player_grade grade, e_player_sub_grade sub_grade, s_player_sub_grade_definition * definition);
extern long player_rewards_get_controller_grade_hs(e_controller_index controller_index);
extern long player_rewards_get_controller_sub_grade_hs(e_controller_index controller_index);
extern void player_rewards_notify_game_starting(void);

/* ---------- globals */

extern long g_player_grade_override_cap;
extern long g_player_sub_grade_override_cap;

/* ---------- public code */

#endif // __PLAYER_GRADES_H__

