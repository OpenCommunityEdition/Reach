#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_MATCHMAKING_H__
#define __NETWORK_SESSION_PARAMETERS_MATCHMAKING_H__

/* ---------- headers */

#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

static t_network_session_parameter_mask const k_base_squad_matchmaking_session_parameter_mask =
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_31) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_29) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_33);

static t_network_session_parameter_mask const k_base_posse_matchmaking_session_parameter_mask =
    k_base_squad_matchmaking_session_parameter_mask;

static t_network_session_parameter_mask const k_base_group_matchmaking_session_parameter_mask =
    k_base_posse_matchmaking_session_parameter_mask |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_28) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_27) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_8) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_12) |
    t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_9);

enum e_network_session_parameter_session_messaging_type
{
    _network_session_parameter_session_messaging_none = 0,
    _network_session_parameter_session_messaging_idle_controller = 1,
    _network_session_parameter_session_messaging_matchmaking_start_failed = 3
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_MATCHMAKING_H__
