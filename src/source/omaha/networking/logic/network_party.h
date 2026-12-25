#pragma once
#ifndef __NETWORK_PARTY_H__
#define __NETWORK_PARTY_H__

/* ---------- headers */

#include "omaha\cache\optional_cache_constants.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\online_party_xenon.h"

/* ---------- constants */

enum e_network_party_flags
{
    _network_party_state_changed_bit = 0,
    k_network_party_flag_count = 1
};

/* ---------- definitions */

struct s_online_party;

struct s_network_party_globals
{
    c_flags_no_init<e_network_party_flags, unsigned char, k_network_party_flag_count> flags; // 0x0
    s_online_party online_party; // 0x8
    s_online_party online_party_local; // 0xF10
    s_online_party online_party_non_local; // 0x1E18
};

/* ---------- prototypes */

extern bool network_party_initialize(void);
extern void network_party_memory_initialize(e_map_memory_configuration memory_configuration);
extern void network_party_memory_dispose(void);
extern void network_party_dispose(void);
extern void network_party_update(void);
extern void network_party_notify_party_state_changed(void);
extern bool network_party_get_membership(s_online_party * online_party_out);
extern bool network_party_get_membership_local(s_online_party * online_party_out);
extern bool network_party_get_membership_non_local(s_online_party * online_party_out);
extern void network_party_initialize_internal(void);
extern void network_party_initialize_state(void);
extern void network_party_dispose_internal(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_PARTY_H__
