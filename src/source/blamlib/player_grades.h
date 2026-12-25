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

extern bool player_rewards_grade_and_subgrade_available(e_controller_index controller_index);
extern e_player_grade player_rewards_get_controller_grade(e_controller_index controller_index);
extern e_player_sub_grade player_rewards_get_controller_sub_grade(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_GRADES_H__

