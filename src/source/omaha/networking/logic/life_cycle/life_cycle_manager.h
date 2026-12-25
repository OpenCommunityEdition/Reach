#ifndef __LIFE_CYCLE_MANAGER_H__
#define __LIFE_CYCLE_MANAGER_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\network_life_cycle.h"

/* ---------- constants */

/* ---------- definitions */

struct s_qos_listener_data
{
    bool logged_initial; // 0x0
    unsigned char m_pad_01[3];
    unsigned long update_time; // 0x4
    unsigned char qos_listener_stats[28]; // 0x8
}; // 0x24

class c_life_cycle_state_handler;
class c_matchmaking_quality;
class c_network_channel_manager;
class c_network_session;

class c_life_cycle_state_manager
{
public:
    void register_state_handler(e_life_cycle_state state, c_life_cycle_state_handler * handler);
    void deregister_state_handler(e_life_cycle_state state, c_life_cycle_state_handler const * handler);
    void request_state_change(e_life_cycle_state state, long state_token, long entry_data_size, void const * entry_data);
    c_network_session * get_squad_session(void) const;
    c_network_session * get_posse_session(void) const;
    c_network_session * get_group_session(void) const;
    c_network_session * get_target_session(void) const;
    c_matchmaking_quality * get_matchmaking_quality(void);
    c_network_channel_manager * get_channel_manager(void) const;
    void swap_squad_sessions(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_MANAGER_H__

