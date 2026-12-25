#pragma once
#ifndef __NETWORK_FRIENDS_H__
#define __NETWORK_FRIENDS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_online_friend;

/* ---------- prototypes */

extern bool network_friends_get_friend_count(unsigned __int64 xuid, long * out_friend_count);
extern bool network_friends_get_friend(unsigned __int64 xuid, long friend_index, s_online_friend * out_friend);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_FRIENDS_H__

