#pragma once
#ifndef __ONLINE_FRIEND_XENON_H__
#define __ONLINE_FRIEND_XENON_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

// same layout as XONLINE_FRIEND
#pragma pack(push, 4)
struct s_online_friend
{
    unsigned __int64 xuid; // 0x0
    char gamertag[16]; // 0x8
    unsigned long friend_state; // 0x18
    unsigned char session_id[8]; // 0x1C
    unsigned long title_id; // 0x24
    unsigned long user_time[2]; // 0x28
    unsigned char invite_session_id[8]; // 0x30
    unsigned long game_invite_time[2]; // 0x38
    unsigned long rich_presence_length; // 0x40
    wchar_t rich_presence[64]; // 0x44
}; // 0xC4
#pragma pack(pop)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FRIEND_XENON_H__

