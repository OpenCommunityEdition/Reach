#pragma once
#ifndef __NETWORK_USER_MESSAGING_H__
#define __NETWORK_USER_MESSAGING_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\tools\network_blf.h"

/* ---------- constants */

enum
{
    k_user_messaging_chunk_type = 'umsg',
    k_user_messaging_chunk_major_version = 1
};

/* ---------- definitions */

struct s_files_user_messaging
{
    s_blf_header header; // 0x0
    long nag_message_index; // 0xC
    unsigned __int64 nag_message_expiration_time; // 0x10
}; // 0x18

struct s_network_user_messaging_data
{
    s_files_user_messaging file; // 0x0
    unsigned __int64 player_xuid; // 0x18
}; // 0x20

struct s_network_user_messaging_globals
{
    s_static_array<s_network_user_messaging_data, k_number_of_controllers> user_messaging; // 0x0
}; // 0x80

/* ---------- prototypes */

extern bool network_user_messaging_initialize(void);
extern bool network_user_messaging_notify_user_file_updated(unsigned __int64 player_xuid, bool file_found);
extern long network_user_messaging_get_per_user_nag_message_index(e_controller_index controller_index);

/* ---------- globals */

extern s_network_user_messaging_globals g_network_user_messaging_globals;

/* ---------- public code */

#endif // __NETWORK_USER_MESSAGING_H__
