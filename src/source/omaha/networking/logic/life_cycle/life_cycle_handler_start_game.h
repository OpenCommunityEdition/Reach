#pragma once
#ifndef __LIFE_CYCLE_HANDLER_START_GAME_H__
#define __LIFE_CYCLE_HANDLER_START_GAME_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

/* ---------- definitions */

class c_network_session;

class c_life_cycle_state_handler_start_game :
    public c_life_cycle_state_handler
{
    friend class c_life_cycle_state_handler_matchmaking_select_host;

private:
    static bool check_host(c_network_session * session, bool allow_host_migration, bool * attempted_delegation);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_START_GAME_H__

