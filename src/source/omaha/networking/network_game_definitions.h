#pragma once
#ifndef __NETWORK_GAME_DEFINITIONS_H__
#define __NETWORK_GAME_DEFINITIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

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
    _network_session_privacy_1 = 1,
    k_network_session_privacy_count = 4
};

enum e_network_session_closed_status
{
    _network_session_closed_none = 0,
    _network_session_closed_not_closed = 1,
    _network_session_closed_in_game = 1,
    _network_session_closed_2 = 2,
    _network_session_closed_3 = 3,
    _network_session_closed_matchmaking = 4,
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

enum e_network_social_axis
{
    _network_social_axis_motivation = 0,
    _network_social_axis_tone = 1,
    _network_social_axis_chattiness = 2,
    _network_social_axis_teamwork = 3,
    k_network_social_axis_count = 4,
};

enum e_network_game_type
{
    _network_game_type_none = 0,
    k_network_game_type_count = 4
};

enum e_network_session_quality
{
    _network_session_quality_unknown = 0,
    k_network_session_quality_count = 5
};

/* ---------- definitions */

class c_network_session_membership;

struct s_network_social_preferences
{
    s_static_array<float, k_network_social_axis_count> axis_values;
};

struct s_network_session_privacy_mode
{
    e_network_game_privacy get_game_privacy(void) const;
    bool is_closed(void) const;

    c_enum<e_network_session_privacy, char, 0, k_network_session_privacy_count> privacy_mode;
    c_enum<e_network_session_closed_status, unsigned char, 0, k_network_session_closed_status_count> closed_mode;
    unsigned char maximum_player_count;
    bool is_closed_by_user;
};

/* ---------- prototypes */

enum e_session_game_start_error;
enum e_session_game_start_warning;

class c_game_engine;
extern c_game_engine const * current_game_engine(void);

extern char const * network_game_start_error_to_string(e_session_game_start_error error);
extern char const * network_game_start_warning_to_string(e_session_game_start_warning warning);
extern bool network_social_preferences_valid(s_network_social_preferences const * preferences);
extern void matchmaking_evaluate_session_composition_host_quality(
    c_network_session_membership const * membership,
    long * out_good_host_count,
    long * out_great_host_count,
    long * out_best_host_estimated_maximum_player_count,
    long * out_best_host_peer_index);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_GAME_DEFINITIONS_H__
