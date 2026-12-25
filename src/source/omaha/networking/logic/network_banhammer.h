#pragma once
#ifndef __NETWORK_BANHAMMER_H__
#define __NETWORK_BANHAMMER_H__

/* ---------- headers */

/* ---------- constants */

enum e_network_banhammer_ban_flags
{
    k_network_banhammer_ban_flags_count = 16
};

enum e_network_banhammer_cheat_flags
{
    _network_banhammer_cheat_flag_5 = 5,
    k_network_banhammer_cheat_flag_count = 6
};

/* ---------- definitions */

/* ---------- prototypes */

extern void network_banhammer_local_box_caught_cheating(c_flags<e_network_banhammer_cheat_flags, unsigned char, k_network_banhammer_cheat_flag_count> flags);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BANHAMMER_H__
