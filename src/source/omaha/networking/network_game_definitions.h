#pragma once
#ifndef __NETWORK_GAME_DEFINITIONS_H__
#define __NETWORK_GAME_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_bungienet_user_flags
{
    _bungienet_user_registered_bit = 0,
    _bungienet_user_pro_member_bit = 1,
    _bungienet_user_staff_bit = 2,
    _bungienet_user_community0_bit = 3,
    _bungienet_user_community1_bit = 4,
    _bungienet_user_community2_bit = 5,
    _bungienet_user_flag_6_bit = 6,
    k_bungienet_user_flag_count = 16
};

enum e_network_session_privacy
{
    _network_session_privacy_none = 0,
    k_network_session_privacy_count = 4
};

enum e_network_session_closed_status
{
    _network_session_closed_none = 0,
    _network_session_closed_not_closed = 1,
    _network_session_closed_in_game = 1,
    _network_session_closed_2 = 2,
    _network_session_closed_3 = 3,
    _network_session_closed_5 = 5,
    k_network_session_closed_status_count
};

enum e_network_game_privacy
{
    _network_game_privacy_open = 0,
    _network_game_privacy_friends_only = 1,
    _network_game_privacy_invite_only = 2,
    _network_game_privacy_closed = 3,
    k_network_game_privacy_count = 4
};

/* ---------- definitions */

struct s_network_session_privacy_mode
{
    e_network_game_privacy get_game_privacy(void) const;

    c_enum<e_network_session_privacy, char, 0, k_network_session_privacy_count> privacy_mode;
    c_enum<e_network_session_closed_status, unsigned char, 0, k_network_session_closed_status_count> closed_mode;
    unsigned char maximum_player_count;
    bool is_closed_by_user;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_GAME_DEFINITIONS_H__

