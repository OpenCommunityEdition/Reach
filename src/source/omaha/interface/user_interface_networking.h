#pragma once
#ifndef __USER_INTERFACE_NETWORKING_H__
#define __USER_INTERFACE_NETWORKING_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\interface\gui_location_manager.h"

/* ---------- constants */

enum e_network_session_boot_reason;

enum e_gui_game_mode;

/* ---------- definitions */

class c_game_results;

struct s_transport_qos_result;

class c_cui_challenge_toast_screen_reference;

/* ---------- prototypes */

extern c_game_results const * user_interface_networking_get_final_game_results(void);

extern void user_interface_networking_notify_booted_from_session(e_network_session_boot_reason boot_reason);

extern e_gui_location user_interface_networking_get_current_location(void);
extern bool user_interface_networking_get_start_game_when_ready(void);
extern bool user_interface_networking_enter_pregame_location(e_gui_game_mode game_mode);
extern void user_interface_networking_clear_last_game_started(void);

extern void user_interface_networking_handle_missing_required_dlc(void);

extern void user_interface_network_update_live_service_qos(s_transport_qos_result const * qos_result);

extern c_cui_challenge_toast_screen_reference * user_interface_networking_get_challenge_toast_screen_reference(e_controller_index controller_index);
extern bool user_interface_networking_xbox_guide_was_active_recently(void);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_NETWORKING_H__
