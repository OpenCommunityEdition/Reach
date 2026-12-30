#pragma once
#ifndef __USER_INTERFACE_NETWORKING_H__
#define __USER_INTERFACE_NETWORKING_H__

/* ---------- headers */

#include "omaha\networking\transport\transport_security.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\interface\cui\cui_arena_message.h"
#include "omaha\interface\cui\cui_challenge_toast.h"

#include "omaha\game\game_options.h"
#include "omaha\interface\gui_location_manager.h"

/* ---------- constants */

enum e_desired_multiplayer_mode
{
    _desired_multiplayer_mode_none = -1,
    _desired_multiplayer_mode_coop = 0,
    _desired_multiplayer_mode_custom_game,
    _desired_multiplayer_mode_matchmaking,
    _desired_multiplayer_mode_film,
    k_number_of_desired_multiplayer_modes
};

enum e_network_session_boot_reason;

enum e_gui_game_mode;

/* ---------- definitions */

class c_game_results;

struct s_transport_qos_result;

class c_cui_challenge_toast_screen_reference;

enum e_network_session_class;
enum e_network_session_request_campaign_quit_reason;
enum e_output_user_index;

struct s_user_interface_networking_globals
{
    unsigned char unknown[8];
    bool joining;
    long join_error;
    bool start_game_when_ready;
    long last_game_started;
    e_controller_index start_game_controller;
    bool wait_for_join;
    long required_player_count;
    long sign_in_error;
    e_controller_index sign_in_controller;
    long current_screen_name;
    long active_alert;
    long active_dialog;
    c_typed_opaque_data<c_cui_dialog_reference, 8, 4> dialog;
    c_typed_opaque_data<c_cui_in_progress_reference, 8, 4> join_in_progress;
    c_typed_opaque_data<c_cui_in_progress_reference, 8, 4> online_guide_in_progress;
    c_typed_opaque_data<c_cui_arena_message_screen_reference, 8, 4> arena_message;
    c_typed_opaque_data<c_cui_in_progress_reference, 8, 4> data_mine_in_progress;
    bool data_mine_in_progress_enabled;
    c_typed_opaque_data<c_cui_challenge_toast_screen_reference, 8, 4> challenge_toast[k_number_of_controllers];
    c_typed_opaque_data<c_cui_dialog_reference, 8, 4> no_storage_device_chosen;
    bool xbox_guide_active;
    unsigned long xbox_guide_time;
    bool sign_in_dialog_dismissed;
    bool sign_in_pending;
    long join_dialog;
    bool join_from_recruiting;
    e_network_session_class session_class;
    s_transport_secure_identifier session_id;
    s_transport_secure_address host_address;
    s_transport_secure_key session_key;
    bool show_teams;
    bool missing_required_dlc;
};

/* ---------- prototypes */

struct s_content_item_metadata;
extern void user_interface_networking_notify_file_upload_complete(e_controller_index controller_index, s_content_item_metadata const * metadata);
extern void user_interface_networking_notify_file_download_complete(s_content_item_metadata const * metadata);

extern void user_interface_set_desired_multiplayer_mode(e_desired_multiplayer_mode desired_mode);
extern void user_interface_initialize_coop_game_settings(void);

extern c_game_results const * user_interface_networking_get_final_game_results(void);

extern void user_interface_networking_notify_booted_from_session(e_network_session_boot_reason boot_reason);

extern e_gui_location user_interface_networking_get_current_location(void);
extern bool user_interface_networking_get_start_game_when_ready(void);
extern void user_interface_networking_set_start_game_when_ready(bool start_game_when_ready, e_controller_index controller_index);
extern bool user_interface_networking_enter_pregame_location(e_gui_game_mode game_mode);
extern void user_interface_networking_clear_last_game_started(void);

extern void user_interface_networking_handle_missing_required_dlc(void);

extern void user_interface_network_update_live_service_qos(s_transport_qos_result const * qos_result);

extern c_cui_challenge_toast_screen_reference * user_interface_networking_get_challenge_toast_screen_reference(e_controller_index controller_index);
extern c_cui_arena_message_screen_reference * user_interface_networking_get_arena_message_screen_reference(void);
extern bool user_interface_networking_xbox_guide_was_active_recently(void);

extern bool user_interface_networking_dialogs_handle_results(c_dialog_result_message const * message);
extern bool user_interface_xbox_guide_is_active(void);
extern bool user_interface_squad_get_session_id(s_transport_secure_identifier * out_session_id);
extern c_game_variant const * user_interface_squad_get_game_variant(void);
extern bool user_interface_interactive_session_get_campaign_quit(void);
extern bool user_interface_interactive_session_request_campaign_quit(e_network_session_request_campaign_quit_reason reason);
extern bool user_interface_network_get_is_processing_sign_in_error(void);
extern void user_interface_networking_dialogs_request_join(e_output_user_index output_user_index);
extern bool user_interface_networking_handle_dialog_result(c_dialog_result_message const * message);
extern void user_interface_join_remote_session(
    bool join_from_recruiting,
    e_network_session_class session_class,
    s_transport_secure_identifier const * remote_session_id,
    s_transport_secure_address const * remote_host_address,
    s_transport_secure_key const * key);

/* ---------- globals */

/* ---------- public code */

extern bool user_interface_networking_build_is_compatible(long executable_type, long executable_version, long compatible_version);

#endif // __USER_INTERFACE_NETWORKING_H__
