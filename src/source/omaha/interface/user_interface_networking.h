#pragma once
#ifndef __USER_INTERFACE_NETWORKING_H__
#define __USER_INTERFACE_NETWORKING_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\session\network_session_parameters.h"

/* ---------- constants */

enum e_network_session_boot_reason;

enum e_gui_game_mode;

/* ---------- definitions */

struct s_transport_qos_result;
class c_dialog_result_message;

/* ---------- prototypes */

extern void user_interface_networking_notify_booted_from_session(e_network_session_boot_reason boot_reason);

extern bool user_interface_networking_enter_pregame_location(e_gui_game_mode game_mode);
extern void user_interface_networking_clear_last_game_started(void);

extern void user_interface_networking_handle_missing_required_dlc(void);

extern void user_interface_network_update_live_service_qos(s_transport_qos_result const * qos_result);

extern bool user_interface_interactive_session_get_campaign_quit(void);
extern bool user_interface_interactive_session_request_campaign_quit(e_network_session_request_campaign_quit_reason reason);
extern bool user_interface_networking_get_start_game_when_ready(void);
extern void user_interface_networking_set_start_game_when_ready(bool start_when_ready, e_controller_index controller_index);
extern bool user_interface_network_get_is_processing_sign_in_error(void);
extern void user_interface_networking_dialogs_request_join(e_output_user_index output_user_index);
extern bool user_interface_networking_xbox_guide_was_active_recently(void);
extern bool user_interface_squad_exists(void);
extern bool user_interface_squad_in_or_after_countdown(void);
extern bool user_interface_networking_handle_dialog_result(c_dialog_result_message const * message);
extern bool user_interface_networking_dialogs_handle_results(c_dialog_result_message const * message);
extern bool storage_device_manager_handle_dialog_result_message(c_dialog_result_message const * message);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_NETWORKING_H__
