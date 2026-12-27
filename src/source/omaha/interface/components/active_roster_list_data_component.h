#ifndef __ACTIVE_ROSTER_LIST_DATA_COMPONENT_H__
#define __ACTIVE_ROSTER_LIST_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\cseries.h"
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

