#pragma once
#ifndef __LOGIC_MATCHMAKING_CONFIGURATION_H__
#define __LOGIC_MATCHMAKING_CONFIGURATION_H__

/* ---------- headers */

#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"

/* ---------- constants */

/* ---------- definitions */

class c_hopper_configuration;

/* ---------- prototypes */

extern c_hopper_configuration const * multiplayer_game_hoppers_get_current_hopper_configuration(void);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_CONFIGURATION_H__

