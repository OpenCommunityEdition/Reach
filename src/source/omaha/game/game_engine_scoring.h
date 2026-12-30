#pragma once
#ifndef __GAME_ENGINE_SCORING_H__
#define __GAME_ENGINE_SCORING_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

enum e_multiplayer_team;

struct s_game_engine_score_list
{
    s_static_array<long, 16> player_indices; // 0x00
    s_static_array<e_multiplayer_team, 8> team_indices; // 0x40
    signed char player_compound_ranks[16]; // 0x60
    signed char team_compound_ranks[8]; // 0x70
    short player_count; // 0x78
    short team_count; // 0x7A
}; // 0x7C

/* ---------- prototypes */

extern void game_engine_scoring_notify_statborg_reset(void);
extern void game_engine_scoring_update_leaders_make_dirty(void);
extern bool game_engine_scoring_update_leaders_is_dirty(void);
extern void game_engine_scoring_build_score_list(s_game_engine_score_list * score_list, long flags, bool use_total_score);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_SCORING_H__


