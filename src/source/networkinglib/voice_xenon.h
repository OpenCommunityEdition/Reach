#pragma once
#ifndef __VOICE_XENON_H__
#define __VOICE_XENON_H__

/* ---------- headers */

#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\online\voice.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern bool g_network_voice_diagnostics;
extern bool g_force_match_configuration;
extern bool g_force_restrict_open_channel;
extern bool g_force_hud;
extern e_hopper_voice_configuration g_force_pre_match_voice_configuration;
extern e_hopper_voice_configuration g_force_in_match_voice_configuration;
extern e_hopper_voice_configuration g_force_post_match_voice_configuration;
extern e_voice_player_hud_configuration g_force_voice_hud_configuration;
extern e_voice_player_hud_status g_force_voice_hud_status;
extern bool g_voice_force_global_repeater_use;
extern bool g_voice_randomize_repeater_allocation;
extern bool g_voice_force_host_to_be_only_repeater;

/* ---------- public code */

#endif // __VOICE_XENON_H__

