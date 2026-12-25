#pragma once
#ifndef __LOGIC_MATCHMAKING_CONFIGURATION_H__
#define __LOGIC_MATCHMAKING_CONFIGURATION_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"

/* ---------- constants */

/* ---------- definitions */

class c_hopper_configuration;
class c_network_session_membership;
enum e_session_game_start_error;

/* ---------- prototypes */

extern c_hopper_configuration const * multiplayer_game_hoppers_get_current_hopper_configuration(void);
extern e_session_game_start_error multiplayer_game_is_playable(
    unsigned short hopper_identifier,
    bool a2,
    bool a3,
    c_network_session_membership const * membership,
    c_flags<long, unsigned long, 16> * player_mask_out);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_CONFIGURATION_H__

