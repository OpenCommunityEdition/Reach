#ifndef __GAME_CONSTANTS_H__
#define __GAME_CONSTANTS_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_multiplayer_team_designator
{
    _multiplayer_team_designator_none = -1,
    _multiplayer_team_designator_defender = 0,
    _multiplayer_team_designator_attacker = 1,
    _multiplayer_team_designator_0 = 0,
    _multiplayer_team_designator_1 = 1,
    _multiplayer_team_designator_2 = 2,
    _multiplayer_team_designator_3 = 3,
    _multiplayer_team_designator_4 = 4,
    _multiplayer_team_designator_5 = 5,
    _multiplayer_team_designator_6 = 6,
    _multiplayer_team_designator_7 = 7,
    _multiplayer_team_designator_8 = 8,
    _multiplayer_team_designator_neutral = _multiplayer_team_designator_8,
    k_multiplayer_team_designator_count = 9
};

/* ---------- definitions */

struct s_multiplayer_team_designator_string_resolver
{
    static void to_string(e_multiplayer_team_designator value, c_static_string<64> * buffer);
};

/* ---------- prototypes */

extern e_multiplayer_team_designator & operator++(e_multiplayer_team_designator & team_designator);
extern e_multiplayer_team_designator operator++(e_multiplayer_team_designator & team_designator, int);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_CONSTANTS_H__
