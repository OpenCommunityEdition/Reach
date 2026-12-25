#pragma once
#ifndef __NETWORK_PRESENCE_H__
#define __NETWORK_PRESENCE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cache\optional_cache_constants.h"
#include "omaha\interface\c_controller.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\online_presence_xenon.h"

/* ---------- constants */

enum
{
    k_network_presence_subscription_delay_milliseconds = 3000,
};

enum e_network_presence_controller_flags
{
    _network_presence_controller_recently_subscribed_bit = 0,
    _network_presence_controller_dirty_bit = 1,
    k_network_presence_controller_flags_count = 2,
};

/* ---------- definitions */

struct s_network_presence_controller
{
    c_flags_no_init<e_network_presence_controller_flags, unsigned char, k_network_presence_controller_flags_count> flags;
    long presence_player_count;
    s_static_array<s_online_presence, k_maximum_online_presence_players> presence_players;
    long desired_presence_player_count;
    s_static_array<unsigned __int64, k_maximum_online_presence_players> desired_presence_players;
    unsigned long subscription_time;
};

class c_presence_controller_monitor : public c_controller_monitor
{
public:
    c_presence_controller_monitor(void)
    {
    }

    virtual bool controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);
};

struct s_network_presence_globals
{
    c_online_presence_enumerate_task * presence_enumeration_task;
    unsigned __int64 presence_enumeration_xuid;
    c_presence_controller_monitor controller_monitor;
    s_static_array<s_network_presence_controller, k_number_of_controllers> controllers;
};

/* ---------- prototypes */

extern bool network_presence_initialize(void);
extern void network_presence_memory_initialize(e_map_memory_configuration memory_configuration);
extern void network_presence_memory_dispose(void);
extern void network_presence_update(void);
extern void network_presence_dispose(void);
extern bool network_presence_set_desired_players(unsigned __int64 controller_xuid, long desired_player_count, unsigned __int64 const * desired_players);
extern bool network_presence_get_available_player_count(unsigned __int64 controller_xuid, long * player_count);
extern bool network_presence_get_player(unsigned __int64 controller_xuid, long absolute_player_index, s_online_presence * online_presence);
extern bool network_presence_notify_controller_presence_changed(unsigned __int64 controller_xuid);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_PRESENCE_H__

