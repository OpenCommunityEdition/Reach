#pragma once
#ifndef __TRANSPORT_H__
#define __TRANSPORT_H__

/* ---------- headers */

/* ---------- constants */

enum e_transport_type
{
    _transport_type_none = 0,
    _transport_type_udp,
    _transport_type_tcp,
    k_transport_type_count,
};

enum e_with_voice
{
    _with_voice_none = 0,
    _with_voice = 1,
};

enum e_online_nat_type
{
    _online_nat_type_none = 0,
    _online_nat_type_open = 1,
    _online_nat_type_moderate = 2,
    _online_nat_type_strict = 3,
    k_online_nat_type_count
};

/* ---------- definitions */

typedef void (*transport_transition_function)(void *);

/* ---------- prototypes */

extern bool transport_available(void);
extern long transport_get_packet_overhead(long transport_type, e_with_voice with_voice);
extern long transport_get_packet_maximum_payload(long transport_type);
extern bool transport_is_wireless(void);
extern e_online_nat_type online_get_nat_type(void);

extern void transport_register_transition_functions(
    transport_transition_function startup_function,
    transport_transition_function shutdown_function,
    transport_transition_function reset_function,
    void * user_data);

extern void transport_global_update(void);
extern void transport_global_receive(void);
extern void transport_reset(void);

/* ---------- globals */

/* ---------- public code */

#endif // __TRANSPORT_H__
