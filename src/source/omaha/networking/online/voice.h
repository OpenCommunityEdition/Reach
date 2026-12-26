#pragma once
#ifndef __VOICE_H__
#define __VOICE_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_voice_player_hud_configuration
{
    _voice_player_hud_configuration_none = 0,
    _voice_player_hud_configuration_unavailable_due_to_user,
    _voice_player_hud_configuration_unavailable_due_to_game,
    _voice_player_hud_configuration_push_to_talk,
    _voice_player_hud_configuration_open_channel,
    k_voice_player_hud_configuration_count
};

enum e_voice_player_hud_status
{
    _voice_player_hud_status_none = 0,
    _voice_player_hud_status_broadcasting_push_to_talk,
    _voice_player_hud_status_broadcasting_open_channel,
    k_voice_player_hud_status_count
};

enum e_voice_session
{
    _voice_session_none = 0,
    _voice_session_squad,
    _voice_session_posse,
    _voice_session_group,
    k_voice_session_count
};

/* ---------- definitions */

/* ---------- prototypes */

extern s_player_voice_settings const * voice_get_controller_settings(e_controller_index controller_index);

extern e_voice_session voice_get_session(void);
extern bool voice_player_away_in_private_chat(long player_index);
extern bool voice_player_has_voice(long player_index);
extern bool voice_lifecycle_allows_any_local_player_to_communicate_with_player(long player_index);
extern bool voice_lifecycle_allows_controller_to_communicate_with_player(e_controller_index controller_index, long player_index);
extern bool voice_player_is_talking(long player_index);
extern bool voice_any_local_player_muting(long player_index);
extern long voice_get_controller_player_index(e_controller_index controller_index);
extern bool voice_get_mute(long source_player_index, long dest_player_index);
extern c_flags<long, unsigned long, 16> voice_get_player_voluntary_mute_mask(long player_index);
extern bool voice_get_local_mute_through_guide(long source_player_index, long dest_player_index);
extern void voice_set_mute(long source_player_index, long dest_player_index, bool mute);

/* ---------- globals */

/* ---------- public code */

#endif // __VOICE_H__

