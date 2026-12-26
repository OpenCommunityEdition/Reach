#pragma once
#ifndef __USER_INTERFACE_VOICE_H__
#define __USER_INTERFACE_VOICE_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_user_interface_voice_state
{
    _user_interface_voice_state_none = 0,
    _user_interface_voice_state_quiet,
    _user_interface_voice_state_speaking,
    _user_interface_voice_state_away_in_private_chat,
    _user_interface_voice_state_muted,
    k_user_interface_voice_state_count
};

enum e_ringspeak_bitmap_frame
{
    _ringspeak_bitmap_frame_none = -1,
    _ringspeak_bitmap_frame_controller_0 = 0,
    _ringspeak_bitmap_frame_controller_1 = 1,
    _ringspeak_bitmap_frame_controller_2 = 2,
    _ringspeak_bitmap_frame_controller_3 = 3,
    _ringspeak_bitmap_frame_quiet = 4,
    _ringspeak_bitmap_frame_speaking = 5,
    _ringspeak_bitmap_frame_away_in_private_chat = 6,
    _ringspeak_bitmap_frame_muted = 7,
    k_ringspeak_bitmap_frame_count
};

/* ---------- definitions */

struct s_user_interface_session_player_index;

/* ---------- prototypes */

extern bool user_interface_voice_is_squad(void);
extern bool user_interface_voice_is_posse(void);
extern bool user_interface_voice_is_group(void);
extern bool user_interface_voice_player_away_in_private_chat(s_user_interface_session_player_index const * player_index);
extern bool user_interface_voice_player_has_voice(s_user_interface_session_player_index const * player_index);
extern bool user_interface_voice_lifecycle_allows_any_local_player_to_communicate_with_player(s_user_interface_session_player_index const * player_index);
extern bool user_interface_voice_lifecycle_allows_controller_to_communicate_with_player(e_controller_index controller_index, s_user_interface_session_player_index const * player_index);
extern bool user_interface_voice_player_is_talking(s_user_interface_session_player_index const * player_index);
extern bool user_interface_voice_any_local_player_muting(s_user_interface_session_player_index const * player_index);
extern bool user_interface_voice_get_controller_player_index(e_controller_index controller_index, s_user_interface_session_player_index * player_index_out);
extern bool user_interface_voice_get_mute(s_user_interface_session_player_index const * source_player_index, s_user_interface_session_player_index const * dest_player_index);
extern bool user_interface_voice_get_voluntary_mute_mask(s_user_interface_session_player_index const * player_index, c_flags<long, unsigned long, 16> * mute_mask_out);
extern bool user_interface_voice_get_local_mute_through_guide(s_user_interface_session_player_index const * source_player_index, s_user_interface_session_player_index const * dest_player_index);
extern void user_interface_voice_set_mute(s_user_interface_session_player_index const * source_player_index, s_user_interface_session_player_index const * dest_player_index, bool mute);
extern e_user_interface_voice_state user_interface_voice_get_player_state(e_controller_index controller_index, s_user_interface_session_player_index const * session_player_index);
extern bool user_interface_session_player_matches_voice_session(s_user_interface_session_player_index const * player_index);
extern void build_user_interface_session_player_from_voice(long absolute_player_index, s_user_interface_session_player_index * player_index_out);
extern e_ringspeak_bitmap_frame user_interface_get_ringspeak_bitmap_frame(e_controller_index controller_index, e_user_interface_voice_state voice_state);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_VOICE_H__

