#pragma once
#ifndef __LIFE_CYCLE_HELPERS_H__
#define __LIFE_CYCLE_HELPERS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_network_session;
struct s_matchmaking_session_properties;
struct s_qos_listener_data;

class c_life_cycle_helpers
{
public:
    static void update_advertised_session(s_matchmaking_session_properties const * session_properties);
    static void close_advertised_session(c_network_session * session, bool a2);
    static void update_qos_listener_data(c_network_session * session, s_qos_listener_data * qos_listener_data);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HELPERS_H__

