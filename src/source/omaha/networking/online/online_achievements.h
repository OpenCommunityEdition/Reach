#pragma once
#ifndef __ONLINE_ACHIEVEMENTS_H__
#define __ONLINE_ACHIEVEMENTS_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_achievement
{
    _achievement_complete_all_daily_challenges = 35,
    _achievement_commendation_silver = 38,
    _achievement_complete_weekly_challenge = 39,
    _achievement_dlc1 = 49,
    _achievement_dlc4 = 52,
    _achievement_dlc7 = 55,
    k_achievement_count = 79
};

/* ---------- definitions */

/* ---------- prototypes */

extern void controller_grant_achievement(e_controller_index controller_index, e_achievement achievement);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_ACHIEVEMENTS_H__

