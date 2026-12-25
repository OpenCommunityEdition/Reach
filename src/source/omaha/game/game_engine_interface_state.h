#pragma once
#ifndef __GAME_ENGINE_INTERFACE_STATE_H__
#define __GAME_ENGINE_INTERFACE_STATE_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_objective_status
{
    c_flags<long, unsigned long, k_network_maximum_players_per_session> player_flags;
};

/* ---------- prototypes */

extern bool game_engine_get_objective_status(e_output_user_index output_user_index, s_objective_status * status);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_INTERFACE_STATE_H__

