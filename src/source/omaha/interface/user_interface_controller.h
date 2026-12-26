#pragma once
#ifndef __USER_INTERFACE_CONTROLLER_H__
#define __USER_INTERFACE_CONTROLLER_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\interface\user_interface.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_game_definitions.h"

/* ---------- constants */

enum
{
    k_analog_stick_recognition_threshold = 15000,
    k_button_press_event_value = 255,
    k_maximum_number_of_queued_events = 4,
    k_maximum_last_scenario_path_length = 260
};

/* ---------- definitions */

typedef c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> t_bungienet_user_flags;

struct s_user_interface_controller
{
    t_bungienet_user_flags bungienet_user_flags;
    unsigned char hopper_access_flags;
    bool extras_portal_debug;
    bool griefer;
    bool notification_pending;
    bool daily_offline_cookie_cap_reached;
    bool daily_online_cookie_cap_reached;
    bool online_rewards_player_prompt_shown;
    unsigned char m_alignment_09[3];
    long online_cookie_loss_count;
    long online_presence_flags;
    bool online_session_id_valid;
    unsigned char online_session_id[8];
    unsigned char m_alignment_1D[3];
};

struct s_user_interface_controller_globals
{
    s_user_interface_controller controllers[k_number_of_controllers];
    s_event_record queued_events[k_maximum_number_of_queued_events];
    bool controller_removed_dialog_required[k_number_of_controllers];
    bool suppressed;
    unsigned char m_alignment_C5[3];
};

struct s_user_interface_foreign_globals
{
    enum e_campaign_id last_campaign_id;
    enum e_map_id last_map_id;
    char last_scenario_path[k_maximum_last_scenario_path_length];
};

struct s_player_identifier;
class c_player_profile_interface;

/* ---------- prototypes */

extern c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> user_interface_controller_get_bungienet_user(e_controller_index controller_index);
extern void user_interface_controller_set_griefer(e_controller_index controller_index, bool is_griefer);
extern void user_interface_controller_update_network_properties(e_controller_index controller_index);
extern e_controller_index user_interface_controller_get_first_xbox_live_signed_in_non_guest(void);
extern void user_interface_controller_set_daily_offline_cookie_cap_reached(e_controller_index controller_index, bool cap_reached);
extern void user_interface_controller_set_daily_online_cookie_cap_reached(e_controller_index controller_index, bool cap_reached);
extern void user_interface_controller_set_online_cookie_loss_count(e_controller_index controller_index, long loss_count);

extern void user_interface_controller_initialize(void);
extern void user_interface_controller_dispose(void);
extern void user_interface_queue_event(s_event_record const * event);
extern void user_interface_controller_update(void);
extern bool user_interface_controller_connected(e_controller_index controller_index);
extern e_output_user_index user_interface_controller_get_output_user_index(e_controller_index controller_index);
extern void user_interface_controller_set_output_user_index(e_controller_index controller_index, e_output_user_index output_user_index);
extern short user_interface_controller_get_signed_in_controller_count(void);
extern void user_interface_controller_set_desired_multiplayer_team(e_controller_index controller_index, e_multiplayer_team desired_team);
extern e_multiplayer_team user_interface_controller_get_team_index(e_controller_index controller_index);
extern void user_interface_controller_set_bungienet_user(e_controller_index controller_index, t_bungienet_user_flags flags);
extern s_user_interface_controller * user_interface_controller_get(e_controller_index controller_index);
extern bool user_interface_controller_get_griefer(e_controller_index controller_index, bool unused_flag);
extern void user_interface_controller_set_hopper_access(e_controller_index controller_index, unsigned char hopper_access_flags);
extern unsigned char user_interface_controller_get_hopper_access(e_controller_index controller_index);
extern void user_interface_controller_set_extras_portal_debug(e_controller_index controller_index, bool extras_portal_debug);
extern bool user_interface_controller_get_extras_portal_debug(e_controller_index controller_index);
extern bool user_interface_controller_get_notification_pending(e_controller_index controller_index);
extern void user_interface_controller_set_notification_pending(e_controller_index controller_index, bool notification_pending);
extern void user_interface_controller_get_player_configuration(e_controller_index controller_index, s_player_identifier * player_identifier, s_player_configuration * player_data);
extern bool user_interface_controller_xbox_live_account_signed_in(e_controller_index controller_index);
extern bool user_interface_controller_xbox_live_is_guest_account(e_controller_index controller_index);
extern e_controller_index user_interface_controller_get_next_controller(e_controller_index controller_index);
extern bool user_interface_controller_is_player_profile_valid(e_controller_index controller_index);
extern bool user_interface_controller_get_rumble_enabled(e_controller_index controller_index);
extern bool user_interface_controller_get_autolevel_enabled(e_controller_index controller_index);
extern bool user_interface_controller_get_southpaw_enabled(e_controller_index controller_index);
extern bool user_interface_controller_get_clench_protection_enabled(e_controller_index controller_index);
extern wchar_t const * user_interface_controller_get_player_profile_name(e_controller_index controller_index);
extern void user_interface_set_last_campaign_level(enum e_campaign_id campaign_id, enum e_map_id map_id);
extern void user_interface_controller_hack_invert_look_all_controllers(void);
extern void user_interface_controller_hack_look_speed_all_controllers(short look_speed);
extern bool user_interface_controller_voice_allowed(e_controller_index controller_index);
extern bool user_interface_controller_voice_automuted(e_controller_index controller_index);
extern bool user_interface_controller_voice_is_for_friends_only(e_controller_index controller_index);
extern bool user_interface_any_controller_voice_not_allowed(void);
extern bool user_interface_any_controller_voice_is_for_friends_only(void);
extern void user_interface_controller_detached(e_controller_index controller_index);
extern void user_interface_controller_attached(e_controller_index controller_index);
extern void user_interface_controller_reset(e_controller_index controller_index);
extern void user_interface_controller_clear(e_controller_index controller_index);
extern e_campaign_progress user_interface_controller_calculate_campaign_completion(c_player_profile_interface const * player_profile);
extern e_controller_index user_interface_controller_get_new_user_controller_index(void);
extern void user_interface_get_last_campaign_level(enum e_campaign_id * campaign_id, enum e_map_id * map_id);
extern char * user_interface_get_last_campaign_level_path(char * path, long maximum_characters);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_CONTROLLER_H__
