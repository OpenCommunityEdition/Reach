#pragma once
#ifndef __NETWORK_LIFE_CYCLE_GLOBALS_H__
#define __NETWORK_LIFE_CYCLE_GLOBALS_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_end_game_write_stats.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_end_match_write_stats.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_in_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_in_match.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_joining.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_leaving.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_arbitration.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_assemble_match.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_assemble_team.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_find_and_assemble_match.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_find_and_assemble_team.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_prepare_map.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_prepare_rematch.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_recycle.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_select_host.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_start.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_none.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_post_match.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_pre_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_start_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"

/* ---------- constants */

/* ---------- definitions */

struct s_network_life_cycle_globals
{
    bool initialized;
    c_life_cycle_state_manager life_cycle_state_manager;
    c_life_cycle_state_handler_none life_cycle_state_handler_none;
    c_life_cycle_state_handler_pre_game life_cycle_state_handler_pre_game;
    c_life_cycle_state_handler_start_game life_cycle_state_handler_start_game;
    c_life_cycle_state_handler_in_game life_cycle_state_handler_in_game;
    c_life_cycle_state_handler_end_game_write_stats life_cycle_state_handler_end_game_write_stats;
    c_life_cycle_state_handler_leaving life_cycle_state_handler_leaving;
    c_life_cycle_state_handler_joining life_cycle_state_handler_joining;
    c_life_cycle_state_handler_matchmaking_start life_cycle_state_handler_matchmaking_start;
    c_life_cycle_state_handler_matchmaking_recycle life_cycle_state_handler_matchmaking_recycle;
    c_life_cycle_state_handler_matchmaking_find_and_assemble_team life_cycle_state_handler_matchmaking_find_and_assemble_team;
    c_life_cycle_state_handler_matchmaking_assemble_team life_cycle_state_handler_matchmaking_assemble_team;
    c_life_cycle_state_handler_matchmaking_find_and_assemble_match life_cycle_state_handler_matchmaking_find_and_assemble_match;
    c_life_cycle_state_handler_matchmaking_assemble_match life_cycle_state_handler_matchmaking_assemble_match;
    c_life_cycle_state_handler_matchmaking_select_host life_cycle_state_handler_matchmaking_select_host;
    c_life_cycle_state_handler_matchmaking_arbitration life_cycle_state_handler_matchmaking_arbitration;
    c_life_cycle_state_handler_matchmaking_prepare_map life_cycle_state_handler_matchmaking_prepare_map;
    c_life_cycle_state_handler_in_match life_cycle_state_handler_in_match;
    c_life_cycle_state_handler_end_match_write_stats life_cycle_state_handler_end_match_write_stats;
    c_life_cycle_state_handler_end_match_prepare_rematch life_cycle_state_handler_end_match_prepare_rematch;
    c_life_cycle_state_handler_post_match life_cycle_state_handler_post_match;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LIFE_CYCLE_GLOBALS_H__
