#ifndef __TEAM_UTILITIES_H__
#define __TEAM_UTILITIES_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_variant;

class c_team_switch_request_manager
{
public:
    c_team_switch_request_manager(long switch_delay_milliseconds);
    bool request_team_switch(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team);
    bool request_team_switch_prev(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team);
    bool request_team_switch_next(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team);
    void immediate_switch(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team, e_multiplayer_team new_team);
    bool is_controller_switching_teams(e_controller_index controller_index) const;
    bool is_request_valid(e_controller_index controller_index) const;
    long get_window_milliseconds(void) const;
    void set_window_milliseconds(long window_milliseconds);
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> get_requested_team(e_controller_index controller_index) const;
    void update(void);
    void update_request(e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team);

private:
    struct s_team_switch_request
    {
        unsigned long time;
        c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> team;
        bool sent;
        bool active;
    };

    bool request_team_switch(c_game_variant const * game_variant, e_controller_index controller_index, unsigned long current_time, e_multiplayer_team game_team);

    long m_switch_delay_milliseconds;
    s_static_array<s_team_switch_request, k_number_of_controllers> m_requests;
};

class c_multiplayer_team_names
{
public:
    void update(c_game_variant const * game_variant);
    wchar_t const * get(e_multiplayer_team team) const
    {
        return m_teams[team].name.get_string();
    }

private:
    struct s_info
    {
        long name_id;
        c_static_wchar_string<256> name;
    };

    s_static_array<s_info, k_multiplayer_team_game_team_count> m_teams;
};

/* ---------- prototypes */

extern e_multiplayer_team get_prev_team(c_game_variant const * game_variant, e_multiplayer_team game_team);
extern e_multiplayer_team get_next_team(c_game_variant const * game_variant, e_multiplayer_team game_team);

/* ---------- globals */

/* ---------- public code */

#endif // __TEAM_UTILITIES_H__

