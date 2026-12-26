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

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_ACHIEVEMENTS_H__

