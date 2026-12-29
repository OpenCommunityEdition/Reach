#ifndef __TEAM_UTILITIES_H__
#define __TEAM_UTILITIES_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\math\integer_math.h"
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
    bool get(e_multiplayer_team team, wchar_t const ** out_name) const
    {
        assert_decomp(out_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/team_utilities.h", 107);
        bool result = false;
        if (team >= _multiplayer_team_first && team < k_multiplayer_team_game_team_count)
        {
            *out_name = m_teams[team].name.get_string();
            result = true;
        }
        return result;
    }

private:
    struct s_info
    {
        s_info(void) : name_id(0), name() {}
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

inline long c_team_switch_request_manager::get_window_milliseconds(void) const
{
    return m_switch_delay_milliseconds;
}

inline void c_team_switch_request_manager::set_window_milliseconds(long window_milliseconds)
{
    m_switch_delay_milliseconds = int_max(0, window_milliseconds);
}

inline bool c_team_switch_request_manager::is_request_valid(e_controller_index controller_index) const
{
    assert_decomp(VALID_CONTROLLER(controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/team_utilities.h", 62);
    return m_requests[controller_index].active;
}

inline c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> c_team_switch_request_manager::get_requested_team(e_controller_index controller_index) const
{
    assert_decomp(is_request_valid(controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/team_utilities.h", 70);
    return m_requests[controller_index].team;
}

#endif // __TEAM_UTILITIES_H__

