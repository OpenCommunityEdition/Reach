#ifndef __ACTIVE_ROSTER_LIST_DATA_COMPONENT_H__
#define __ACTIVE_ROSTER_LIST_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_active_roster_list_data_component :
    public c_cui_object_component
{
public:
    class c_header
    {
    public:
        enum e_type
        {
            _type_none = 0,
            _type_squad = 1,
            _type_party = 2,
            _type_system_link_squad = 3,
            k_type_count = 4
        };

        long get_system_link_available_squad_index(void) const;
        long get_network_active_roster_absolute_player_index(void) const;

    private:
        c_enum<e_type, char, _type_none, k_type_count> m_type;
        unsigned char m_header_pad[3];
        long m_network_active_roster_absolute_player_index;
    };

    class c_player
    {
    public:
        long get_network_active_roster_absolute_player_index(void) const;
    };

    long get_item_count(void) const;
    c_player const * get_player(long item_index) const;
    c_header const * get_header(long item_index) const;
    c_team_switch_request_manager * get_team_switch_requestor(void);
    e_multiplayer_team get_controller_desired_team(e_controller_index controller_index) const;
    bool request_controller_team_switch_prev(e_controller_index controller_index)
    {
        e_multiplayer_team desired_team = get_controller_desired_team(controller_index);
        bool result = false;
        if (desired_team != _multiplayer_team_none)
        {
            result = m_team_switch_requestor.request_team_switch_prev(controller_index, get_milliseconds(), desired_team);
        }
        return result;
    }
    bool request_controller_team_switch_next(e_controller_index controller_index)
    {
        e_multiplayer_team desired_team = get_controller_desired_team(controller_index);
        bool result = false;
        if (desired_team != _multiplayer_team_none)
        {
            result = m_team_switch_requestor.request_team_switch_next(controller_index, get_milliseconds(), desired_team);
        }
        return result;
    }

private:
    unsigned char m_pad_38[0x48 - 0x38];
    c_team_switch_request_manager m_team_switch_requestor; // 0x48
};

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, c_active_roster_list_data_component * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_active_roster_list_data_component ** out_value);

/* ---------- globals */

/* ---------- public code */

inline long c_active_roster_list_data_component::c_header::get_network_active_roster_absolute_player_index(void) const
{
    return (m_type == _type_squad || m_type == _type_party) ? m_network_active_roster_absolute_player_index : NONE;
}

#endif // __ACTIVE_ROSTER_LIST_DATA_COMPONENT_H__

