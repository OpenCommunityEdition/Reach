#pragma once
#ifndef __DAMAGE_OWNER_H__
#define __DAMAGE_OWNER_H__

/* ---------- headers */

#include "omaha\game\game_allegiance.h"

/* ---------- constants */

/* ---------- definitions */

struct s_damage_owner
{
    long owner_player_index;
    long owner_object_index;
    c_game_team owner_team_index;
    char unknown_0a;
    unsigned char pad_0b[1];
};

/* ---------- prototypes */

extern void damage_owner_set(s_damage_owner * damage_owner, long damage_owner_object_index, long damage_owner_player_index, c_game_team damage_owner_team_index);
extern void assert_damage_owner_valid(s_damage_owner const * damage_owner);
extern void damage_owner_handle_deleted_object(s_damage_owner * damage_owner, long deleted_object_index);
extern void damage_compute_damage_owner_from_object_index(long object_index, s_damage_owner * damage_owner);

/* ---------- globals */

extern s_damage_owner const *const global_damage_owner_unknown;

/* ---------- public code */

#endif // __DAMAGE_OWNER_H__
