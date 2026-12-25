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

/* ---------- definitions */

/* ---------- prototypes */

extern s_player_voice_settings const * voice_get_controller_settings(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __VOICE_H__

