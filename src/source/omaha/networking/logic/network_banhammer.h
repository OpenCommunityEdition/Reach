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

class c_game_results;

/* ---------- prototypes */

extern void network_banhammer_set_controller_repeated_play_coefficient(enum e_controller_index controller_index, long repeated_play_coefficient);
extern void network_banhammer_local_box_caught_cheating(c_flags<e_network_banhammer_cheat_flags, unsigned char, k_network_banhammer_cheat_flag_count> flags);
extern void network_banhammer_notify_match_ending(c_game_results const * game_results);

extern bool network_banhammer_controller_idle_for_too_long(enum e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BANHAMMER_H__
