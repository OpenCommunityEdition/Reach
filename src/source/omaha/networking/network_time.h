#pragma once
#ifndef __NETWORK_TIME_H__
#define __NETWORK_TIME_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_transport_secure_identifier;
class c_network_session_manager;

struct s_network_time_globals
{
    bool clock_paused;
    unsigned char m_pad_01[3];
    unsigned long time;
    c_network_session_manager * session_manager;
};

/* ---------- prototypes */

extern void network_time_lock(bool locked);
extern void network_session_time_register_session_manager(c_network_session_manager * session_manager);
extern void network_session_time_deregister_session_manager(void);
extern bool network_session_time_exists(s_transport_secure_identifier const * session_id);
extern unsigned long network_session_time_get_time(s_transport_secure_identifier const * session_id);
extern bool network_session_time_get_id_and_time(long session_index, s_transport_secure_identifier * session_id, unsigned long * time);

extern long network_time_since(unsigned long timestamp);
extern unsigned long network_time_get(void);
extern unsigned long network_time_get_exact(void);
extern long network_time_difference_msec(unsigned long start_time, unsigned long end_time);

/* ---------- globals */

extern s_network_time_globals network_time_globals;

/* ---------- public code */

extern unsigned long system_milliseconds(void);

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline unsigned long network_time_get(void)
{
    unsigned long result;
    if (network_time_globals.clock_paused)
    {
        result = network_time_globals.time;
    }
    else
    {
        result = network_time_get_exact();
    }
    return result;
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

#endif // __NETWORK_TIME_H__
