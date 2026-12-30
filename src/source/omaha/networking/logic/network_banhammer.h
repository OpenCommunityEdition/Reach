#pragma once
#ifndef __NETWORK_BANHAMMER_H__
#define __NETWORK_BANHAMMER_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_network_banhammer_ban_flags
{
    _network_banhammer_ban_flag_cookie_earning = 9,
    _network_banhammer_voice_banned_bit = 7,
    _network_banhammer_voice_automuted_bit = 10,
    k_network_banhammer_ban_flags_count = 16
};

enum e_network_banhammer_cheat_flags
{
    _network_banhammer_cheat_flag_5 = 5,
    k_network_banhammer_cheat_flag_count = 6
};

enum
{
    k_network_matchmaking_repeated_play_coefficient_none = -1
};

/* ---------- definitions */

struct s_machine_locality;

class c_game_results;
enum e_network_banhammer_upload_failure_type;

/* ---------- prototypes */

extern void network_banhammer_update_for_new_map(void);
extern void network_banhammer_notify_controller_upload_failure(enum e_controller_index controller_index, enum e_network_banhammer_upload_failure_type failure_type);
extern void network_banhammer_notify_machine_upload_failure(e_network_banhammer_upload_failure_type failure_type);
extern void network_banhammer_set_machine_locality(s_machine_locality const * machine_locality);

extern s_machine_locality const * network_banhammer_get_machine_locality(void);

extern bool network_banhammer_controller_is_xuid(enum e_controller_index controller_index, unsigned __int64 player_xuid);
extern c_flags<e_network_banhammer_cheat_flags, unsigned char, k_network_banhammer_cheat_flag_count> network_banhammer_get_controller_cheat_flags(enum e_controller_index controller_index);
extern long network_banhammer_get_controller_repeated_play_coefficient(enum e_controller_index controller_index);
extern void network_banhammer_modify_repeated_play_list(enum e_controller_index controller_index, unsigned short hopper_identifier, unsigned __int64 const * opponent_xuids, long opponent_count);
extern void network_banhammer_compute_repeated_play_adjustment_weight(
    enum e_controller_index controller_index,
    unsigned short hopper_identifier,
    long repeated_opponents_to_consider_for_penalty,
    long repeated_opponents_skill_throttle_start,
    long repeated_opponents_skill_throttle_stop,
    unsigned __int64 const * opponent_xuids,
    long opponent_count,
    long * skill_adjustment_weight,
    bool * allow_experience);
extern void network_banhammer_set_controller_repeated_play_coefficient(enum e_controller_index controller_index, long repeated_play_coefficient);
extern void network_banhammer_local_box_caught_cheating(c_flags<e_network_banhammer_cheat_flags, unsigned char, k_network_banhammer_cheat_flag_count> flags);
extern void network_banhammer_notify_match_starting(void);
extern void network_banhammer_notify_match_quit(void);
extern void network_banhammer_notify_match_ending(c_game_results const * game_results);

extern c_flags<e_network_banhammer_ban_flags, unsigned short, k_network_banhammer_ban_flags_count> network_banhammer_get_controller_ban_flags(enum e_controller_index controller_index);
extern bool network_banhammer_controller_idle_for_too_long(enum e_controller_index controller_index);

extern bool network_banhammer_initialize(void);
extern bool network_banhammer_notify_machine_file_updated(bool file_found);
extern void network_banhammer_notify_machine_file_failed(enum e_download_status download_status);
extern bool network_banhammer_notify_user_file_updated(unsigned __int64 player_xuid, bool file_found);
extern void network_banhammer_notify_user_file_failed(unsigned __int64 player_xuid);
extern void network_banhammer_update(void);
extern bool network_banhammer_get_controller_idle_status(enum e_controller_index controller_index, bool * out_idle, long quadrant_count, long * out_quadrants, long * out_stick_time_msec, long * out_quadrant_time_msec, long * out_button_time_msec);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BANHAMMER_H__
