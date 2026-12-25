#pragma once
#ifndef __NETWORK_FRIENDS_H__
#define __NETWORK_FRIENDS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cache\optional_cache_constants.h"
#include "omaha\interface\c_controller.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\online_friend_xenon.h"

/* ---------- constants */

enum e_network_friend_controller_flags
{
    _network_friend_controller_friends_dirty_bit = 0,
    k_network_friend_controller_flag_count = 1,
};

enum
{
    k_network_friends_minimum_monitored_time_milliseconds = 2000,
};

/* ---------- definitions */

struct s_network_friend_controller
{
    c_flags_no_init<e_network_friend_controller_flags, unsigned char, k_network_friend_controller_flag_count> flags;
    long friend_count;
    s_static_array<s_online_friend, k_maximum_online_friends> friends;
};

class c_friends_controller_monitor :
    public c_controller_monitor
{
public:
    virtual bool controller_should_be_monitored(
        e_controller_index controller_index,
        c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);
};

struct s_network_friends_globals
{
    c_online_friends_enumerate_task * friend_enumeration_task;
    unsigned __int64 friend_enumeration_xuid;
    c_friends_controller_monitor controller_monitor;
    s_static_array<s_network_friend_controller, k_number_of_controllers> controllers;
};

/* ---------- prototypes */

extern bool network_friends_initialize(void);
extern void network_friends_memory_initialize(e_map_memory_configuration configuration);
extern void network_friends_memory_dispose(void);
extern void network_friends_update(void);
extern void network_friends_dispose(void);
extern bool network_friends_notify_controller_friend_state_changed(unsigned __int64 controller_xuid);
extern bool network_friends_get_friend_count(unsigned __int64 controller_xuid, long * friend_count);
extern bool network_friends_get_friend(unsigned __int64 controller_xuid, long friend_index, s_online_friend * online_friend);
extern void network_friends_initialize_internal(void);
extern void network_friends_initialize_state(void);
extern void network_friends_dispose_internal(void);
extern void network_friends_register_online_user_notification(void);
extern void network_friends_unregister_online_user_notification(void);
extern void network_friends_update_enumeration(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_FRIENDS_H__

