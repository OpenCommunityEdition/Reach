/* ---------- headers */

#include "networkinglib\voice_xenon.h"

#include "omaha\game\player_rewards\player_grade_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_network_voice_diagnostics = false;
bool g_force_match_configuration = false;
bool g_force_restrict_open_channel = false;
bool g_force_hud = false;
e_hopper_voice_configuration g_force_pre_match_voice_configuration = _hopper_voice_configuration_0;
e_hopper_voice_configuration g_force_in_match_voice_configuration = _hopper_voice_configuration_0;
e_hopper_voice_configuration g_force_post_match_voice_configuration = _hopper_voice_configuration_0;
e_voice_player_hud_configuration g_force_voice_hud_configuration = _voice_player_hud_configuration_none;
e_voice_player_hud_status g_force_voice_hud_status = _voice_player_hud_status_none;
bool g_voice_force_global_repeater_use = false;
bool g_voice_randomize_repeater_allocation = false;
bool g_voice_force_host_to_be_only_repeater = false;

/* ---------- public code */

/* ---------- private code */
