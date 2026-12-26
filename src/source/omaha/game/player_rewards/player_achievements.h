#pragma once
#ifndef __PLAYER_ACHIEVEMENTS_H__
#define __PLAYER_ACHIEVEMENTS_H__

/* ---------- headers */

#include "omaha\networking\online\online_achievements.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void player_grant_achievement(long player_index, e_achievement achievement);
extern void player_grant_achievement_by_name(long player_index, long achievement_name);
extern bool game_achievements_enabled(void);
extern long achievement_get_name(e_achievement achievement);
extern e_achievement achievement_get_by_name(long name);
extern bool game_conditions_allow_achievement(e_controller_index controller_index, e_achievement achievement);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_ACHIEVEMENTS_H__

