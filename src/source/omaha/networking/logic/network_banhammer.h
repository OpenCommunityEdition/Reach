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

struct s_machine_locality;

class c_game_results;

/* ---------- prototypes */

extern s_machine_locality const * network_banhammer_get_machine_locality(void);

extern void network_banhammer_set_controller_repeated_play_coefficient(enum e_controller_index controller_index, long repeated_play_coefficient);
extern void network_banhammer_local_box_caught_cheating(c_flags<e_network_banhammer_cheat_flags, unsigned char, k_network_banhammer_cheat_flag_count> flags);
extern void network_banhammer_notify_match_starting(void);
extern void network_banhammer_notify_match_quit(void);
extern void network_banhammer_notify_match_ending(c_game_results const * game_results);

extern bool network_banhammer_controller_idle_for_too_long(enum e_controller_index controller_index);

extern bool network_banhammer_initialize(void);
extern void network_banhammer_update(void);
extern bool network_banhammer_get_controller_idle_status(enum e_controller_index controller_index, bool * out_idle, long quadrant_count, long * out_quadrants, long * out_stick_time_msec, long * out_quadrant_time_msec, long * out_button_time_msec);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BANHAMMER_H__
