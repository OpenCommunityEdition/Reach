#pragma once
#ifndef __ONLINE_PARTY_XENON_H__
#define __ONLINE_PARTY_XENON_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum
{
    k_maximum_online_party_users = 32
};

/* ---------- definitions */

// mirrors XPARTY_USER_INFO
struct s_online_party_user
{
    unsigned __int64 xuid; // 0x0
    char gamertag[16]; // 0x8
    unsigned long user_index; // 0x18
    unsigned long nat_type; // 0x1C
    unsigned long title_id; // 0x20
    unsigned long flags; // 0x24
    unsigned char session_info[60]; // 0x28
    unsigned __int64 custom_data[2]; // 0x68
};

// mirrors XPARTY_USER_LIST
struct s_online_party
{
    long player_count; // 0x0
    s_static_array<s_online_party_user, k_maximum_online_party_users> players; // 0x8
};

/* ---------- prototypes */

extern bool online_party_get_membership(s_online_party * party);
extern unsigned __int64 online_party_get_bandwidth_used_since_boot(void);
extern bool online_party_user_is_local(s_online_party_user const * online_party_user);
extern bool online_party_user_is_in_party_voice(s_online_party_user const * online_party_user);
extern bool online_party_user_is_talking(s_online_party_user const * online_party_user);
extern bool online_party_user_in_game_session(s_online_party_user const * online_party_user);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_PARTY_XENON_H__

