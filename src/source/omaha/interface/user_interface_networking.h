#pragma once
#ifndef __USER_INTERFACE_NETWORKING_H__
#define __USER_INTERFACE_NETWORKING_H__

/* ---------- headers */

#include "omaha\game\game_options.h"

/* ---------- constants */

enum e_network_session_boot_reason;

enum e_gui_game_mode;

/* ---------- definitions */

struct s_transport_qos_result;

/* ---------- prototypes */

extern void user_interface_networking_notify_booted_from_session(e_network_session_boot_reason boot_reason);

extern bool user_interface_networking_enter_pregame_location(e_gui_game_mode game_mode);
extern void user_interface_networking_clear_last_game_started(void);

extern void user_interface_networking_handle_missing_required_dlc(void);

extern void user_interface_network_update_live_service_qos(s_transport_qos_result const * qos_result);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_NETWORKING_H__
