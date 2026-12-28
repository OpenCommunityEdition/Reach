#pragma once
#ifndef __SYSTEM_LINK_GAME_PLAYERS_DATA_COMPONENT_H__
#define __SYSTEM_LINK_GAME_PLAYERS_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\logic\network_life_cycle.h"

/* ---------- constants */

/* ---------- definitions */

class c_system_link_game_players_data_component :
    public c_cui_object_component
{
public:
    c_system_link_game_players_data_component(void);
    c_system_link_game_players_data_component(c_system_link_game_players_data_component const & other);

    long get_available_squad_index(void) const
    {
        return m_available_squad_index;
    }
    void set_available_squad_index(long available_squad_index)
    {
        m_available_squad_index = available_squad_index;
    }
    long get_item_count(void) const
    {
        return m_players.count();
    }
    wchar_t const * get_item_name(long index) const
    {
        return reinterpret_cast<wchar_t const *>(
            reinterpret_cast<char const *>(&m_players[index]) + 0xC8);
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    long m_available_squad_index; // 0x38
    c_static_sized_dynamic_array<s_network_session_status_data_player, 16> m_players; // 0x40
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SYSTEM_LINK_GAME_PLAYERS_DATA_COMPONENT_H__

