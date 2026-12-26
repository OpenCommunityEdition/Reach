/* ---------- headers */

#include "omaha\interface\user_interface_controller.h"

#include <string.h>

#include "blamlib\player_grades.h"
#include "blamlib\player_rewards.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\game\player_rewards\player_commendations.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\gui_location_manager.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\online\voice.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\input\input.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\main\game_preferences.h"
#include "omaha\main\levels.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_controller.cpp"

#ifndef VALID_INDEX
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#endif
#ifndef ABS
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#endif
#ifndef SGN
#define SGN(x) ((x) ? ((x) < 0 ? -1 : 1) : 0)
#endif
#ifndef SHORT_MAX
#define SHORT_MAX 32767
#endif

/* ---------- constants */

enum
{
    k_gui_alert_controller_detached = 0x00040018,
    k_gui_alert_daily_offline_cookie_cap = 0x000400C5,
    k_gui_alert_daily_online_cookie_cap = 0x000400C6,
    k_gui_alert_online_rewards_available = 0x000400D4,
    k_gui_alert_campaign_complete = 0x000400D5,
    k_gui_dialog_become_online_rewards_player_prompt = 0x00060067
};

/* ---------- prototypes */

extern bool can_use_claws(void);
extern bool debugging_system_has_focus(void);
extern wchar_t * ustrnzcpy(wchar_t * destination, wchar_t const * source, long count);
extern void storage_device_manager_initialize(void);
extern void storage_device_manager_dispose(void);
extern void content_initialize(void);
extern void content_dispose(void);
extern void content_update(void);
extern void content_test_initialize(void);
extern void content_test_dispose(void);
extern void content_test_update(void);
extern void waypoint_profile_manager_dispose(void);
extern void waypoint_profile_manager_update(void);
extern void player_avatar_awards_initialize(void);
extern void player_avatar_awards_dispose(void);
extern void player_avatar_awards_update(void);
extern bool voice_guests_allowed(void);
extern bool player_rewards_reward_state_ever_online(e_controller_index controller_index);
extern unsigned char reward_persistence_get_purchasable_items_percentage_owned(e_controller_index controller_index);
extern void reward_persistence_notify_controller_wants_to_become_online_rewards_player(e_controller_index controller_index);

static void event_manager_update(unsigned long now);
static bool dpad_button_tabbed(bool tab_is_vertical, unsigned char button_frames, unsigned short button_msec);
static void send_stick_magnitude_events(e_controller_index controller_index, int16_point2d stick_position, e_gamepad_stick gamepad_stick);
static void event_manager_tab(e_gamepad_stick gamepad_stick, e_controller_index controller_index, int16_point2d const * vector, unsigned long now, e_controller_component component);
static void event_manager_alt_stick_depressed(e_controller_index controller_index, int16_point2d const * vector, e_controller_component component);
static void event_manager_button_pressed(e_controller_index controller_index, e_gamepad_button button);
static void user_interface_controller_input_event_submit(s_event_record const * event);
static void update_rewards_notifications(e_controller_index controller_index);
static bool is_window_available(e_window_index window_index);
static bool handle_become_online_rewards_player_prompt_dialog_result(c_dialog_result_message const * message);

/* ---------- globals */

static s_user_interface_controller_globals g_user_interface_controller_globals;
static s_user_interface_foreign_globals g_user_interface_foreign_globals;
static bool g_controller_was_tabbed_last_update[k_number_of_controllers][NUMBER_OF_GAMEPAD_STICKS];
static bool g_use_old_sloppy_stick_behavior;

/* ---------- public code */

void user_interface_controller_initialize(void)
{
    memset(&g_user_interface_controller_globals, 0, sizeof(g_user_interface_controller_globals));

    for (e_controller_index controller_index = user_interface_controller_get_next_controller(k_no_controller);
        controller_index != k_no_controller;
        controller_index = user_interface_controller_get_next_controller(controller_index))
    {
        user_interface_controller_reset(controller_index);
    }

    g_user_interface_controller_globals.suppressed = false;

    controllers_initialize();
    storage_device_manager_initialize();
    content_initialize();
    content_test_initialize();
    player_avatar_awards_initialize();

    g_user_interface_foreign_globals.last_campaign_id = _campaign_id_none;
    g_user_interface_foreign_globals.last_map_id = _map_id_none;
    memset(g_user_interface_foreign_globals.last_scenario_path, 0, sizeof(g_user_interface_foreign_globals.last_scenario_path));
}

void user_interface_controller_dispose(void)
{
    controllers_dispose();
    content_dispose();
    content_test_dispose();
    storage_device_manager_dispose();
    waypoint_profile_manager_dispose();
    player_avatar_awards_dispose();
}

void user_interface_queue_event(s_event_record const * event)
{
    vassert_tag_debug_untracked_jul_11_2011(205, event != NULL, "event!=NULL");
    vassert_tag_debug_untracked_jul_11_2011(206, event->type == _event_type_automation, "only automation events can be queued");

    long event_index = 0;
    for (; static_cast<unsigned int>(event_index) < k_maximum_number_of_queued_events; event_index++)
    {
        if (g_user_interface_controller_globals.queued_events[event_index].type == _event_type_none)
        {
            memcpy(&g_user_interface_controller_globals.queued_events[event_index], event, sizeof(s_event_record));
            break;
        }
    }

    if (static_cast<unsigned int>(event_index) == k_maximum_number_of_queued_events)
    {
        if (debugging_system_has_focus())
        {
            return;
        }
        generate_event(_event_warning, "ui: failed to queue event; event queue is full");
    }
}

void user_interface_controller_update(void)
{
    unsigned long now = user_interface_milliseconds();
    if (game_in_progress())
    {
        if (g_user_interface_controller_globals.queued_events[0].type != _event_type_none)
        {
            user_interface_controller_input_event_submit(&g_user_interface_controller_globals.queued_events[0]);

            for (long event_index = 1; static_cast<unsigned int>(event_index) < k_maximum_number_of_queued_events; event_index++)
            {
                memcpy(&g_user_interface_controller_globals.queued_events[event_index - 1], &g_user_interface_controller_globals.queued_events[event_index], sizeof(s_event_record));
            }

            memset(&g_user_interface_controller_globals.queued_events[3], 0, sizeof(g_user_interface_controller_globals.queued_events[3]));
        }
        else if (!g_user_interface_controller_globals.suppressed)
        {
            event_manager_update(now);
        }

        for (e_controller_index controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            user_interface_controller_update_network_properties(controller_index);
            if (game_is_ui_shell())
            {
                update_rewards_notifications(controller_index);
            }
        }
    }

    content_update();
    content_test_update();
    waypoint_profile_manager_update();
    player_avatar_awards_update();
    controllers_update(now);
}

bool user_interface_controller_connected(e_controller_index controller_index)
{
    assert_tag_debug_untracked_jul_11_2011(292, controller_index>=0 && controller_index<k_number_of_controllers);

    return input_has_gamepad(static_cast<short>(controller_index));
}

e_output_user_index user_interface_controller_get_output_user_index(e_controller_index controller_index)
{
    c_controller_interface const * controller_interface = controller_get(controller_index);
    e_output_user_index output_user_index = controller_interface->get_output_user_index();
    return output_user_index;
}

void user_interface_controller_set_output_user_index(e_controller_index controller_index, e_output_user_index output_user_index)
{
    c_controller_interface * controller_interface = controller_get(controller_index);
    controller_interface->set_output_user_index(output_user_index, true);
}

short user_interface_controller_get_signed_in_controller_count(void)
{
    short count = 0;
    for (e_controller_index controller_index = user_interface_controller_get_next_controller(k_no_controller);
        controller_index != k_no_controller;
        controller_index = user_interface_controller_get_next_controller(controller_index))
    {
        if (user_interface_controller_is_player_profile_valid(controller_index))
        {
            count++;
        }
    }
    return count;
}

void user_interface_controller_set_desired_multiplayer_team(e_controller_index controller_index, e_multiplayer_team desired_team)
{
    c_controller_interface * controller_interface = controller_get(controller_index);
    e_output_user_index output_user_index = controller_interface->get_output_user_index();
    if (VALID_INDEX(output_user_index, k_number_of_input_users))
    {
        network_session_interface_set_desired_multiplayer_team(output_user_index, desired_team);
    }
}

e_multiplayer_team user_interface_controller_get_team_index(e_controller_index controller_index)
{
    e_multiplayer_team team_index = _multiplayer_team_none;
    c_controller_interface * controller_interface = controller_get(controller_index);
    e_output_user_index output_user_index = controller_interface->get_output_user_index();
    if (output_user_index != NONE)
    {
        team_index = network_session_interface_get_team_index(output_user_index);
    }
    return team_index;
}

void user_interface_controller_set_griefer(e_controller_index controller_index, bool is_griefer)
{
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);
    controller->griefer = is_griefer;
}

s_user_interface_controller * user_interface_controller_get(e_controller_index controller_index)
{
    vassert_tag_debug_untracked_jul_11_2011(137, VALID_INDEX(controller_index, k_number_of_controllers), "invalid controller index!");

    return &g_user_interface_controller_globals.controllers[controller_index];
}

bool user_interface_controller_get_griefer(e_controller_index controller_index, bool unused_flag)
{
    (void)unused_flag;

    s_user_interface_controller const * controller = user_interface_controller_get(controller_index);
    return controller->griefer;
}

void user_interface_controller_set_bungienet_user(e_controller_index controller_index, t_bungienet_user_flags flags)
{
    bool update_required = false;
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);
    if (flags != controller->bungienet_user_flags)
    {
        update_required = true;
    }
    controller->bungienet_user_flags = flags;
    if (update_required)
    {
        user_interface_controller_update_network_properties(controller_index);
    }
}

t_bungienet_user_flags user_interface_controller_get_bungienet_user(e_controller_index controller_index)
{
    s_user_interface_controller const * controller = user_interface_controller_get(controller_index);
    return controller->bungienet_user_flags;
}

void user_interface_controller_set_hopper_access(e_controller_index controller_index, unsigned char hopper_access_flags)
{
    bool update_required = false;
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);
    if (hopper_access_flags != controller->hopper_access_flags)
    {
        update_required = true;
    }
    controller->hopper_access_flags = hopper_access_flags;
    if (update_required)
    {
        user_interface_controller_update_network_properties(controller_index);
    }
}

unsigned char user_interface_controller_get_hopper_access(e_controller_index controller_index)
{
    s_user_interface_controller const * controller = user_interface_controller_get(controller_index);
    return controller->hopper_access_flags;
}

void user_interface_controller_set_extras_portal_debug(e_controller_index controller_index, bool extras_portal_debug)
{
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);
    bool update_required = false;
    if (extras_portal_debug != controller->extras_portal_debug)
    {
        update_required = true;
    }
    controller->extras_portal_debug = extras_portal_debug;
    if (update_required)
    {
        user_interface_controller_update_network_properties(controller_index);
        c_player_marketplace::get(controller_index)->refresh();
    }
}

bool user_interface_controller_get_extras_portal_debug(e_controller_index controller_index)
{
    s_user_interface_controller const * controller = user_interface_controller_get(controller_index);
    return controller->extras_portal_debug;
}

bool user_interface_controller_get_notification_pending(e_controller_index controller_index)
{
    s_user_interface_controller const * controller = user_interface_controller_get(controller_index);
    return controller->notification_pending;
}

void user_interface_controller_set_notification_pending(e_controller_index controller_index, bool notification_pending)
{
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);
    controller->notification_pending = notification_pending;
}

void user_interface_controller_get_player_configuration(e_controller_index controller_index, s_player_identifier * player_identifier, s_player_configuration * player_data)
{
    s_user_interface_controller const * controller = user_interface_controller_get(controller_index);
    c_controller_interface * controller_interface = controller_get(controller_index);
    c_player_profile_interface const * player_profile = controller_interface->get_player_profile_interface();

    e_output_user_index output_user_index = controller_interface->get_output_user_index();
    bool valid_user_index = VALID_INDEX(output_user_index, k_number_of_input_users);

    if (player_identifier != NULL)
    {
        controller_interface->get_player_identifier(player_identifier);
    }

    e_controller_index old_controller_index;
    if (player_data != NULL)
    {
        s_player_voice_settings voice_settings;
        memset(&voice_settings, 0, sizeof(voice_settings));
        player_configuration_initialize(player_data);
        if (!valid_user_index || !network_session_interface_get_local_user_properties(output_user_index, &old_controller_index, player_data, &voice_settings))
        {
            player_configuration_initialize(player_data);
        }

        memset(player_data->client.desired_name, 0, sizeof(player_data->client.desired_name));
        ustrnzcpy(player_data->client.desired_name, controller_interface->get_display_name(), sizeof(player_data->client.desired_name) / sizeof(wchar_t));

        player_profile->get_player_appearance(&player_data->client.appearance);

        player_data->client.flags.set(_player_configuration_from_client_is_griefer_bit, controller->griefer);
        player_data->client.campaign_difficulty_completed = user_interface_controller_calculate_campaign_completion(player_profile);
        player_data->client.commendation_percent_completed = 0;
        player_data->client.purchasable_items_percentage_owned = 0;

        bool show_rewards = false;
        if (controller_interface != NULL && !controller_interface->is_unsigned_in_user() && !controller_interface->is_guest())
        {
            show_rewards = true;
        }
        if (controller_interface->is_silver_or_gold_live() && !controller_interface->is_guest() && online_is_connected_to_live() && !player_rewards_reward_state_is_online(controller_index))
        {
            player_appearance_initialize(&player_data->client.appearance);
            show_rewards = false;
        }

        if (show_rewards)
        {
            player_data->client.player_grade = player_rewards_get_controller_grade(controller_index);
            player_data->client.flags.set(_player_configuration_from_client_recently_advanced_grades_bit, player_profile->get_recently_advanced_grades());
            player_data->client.player_sub_grade = player_rewards_get_controller_sub_grade(controller_index);
            player_data->client.flags.set(_player_configuration_from_client_recently_advanced_sub_grades_bit, player_profile->get_recently_advanced_sub_grades());
            player_data->client.purchasable_items_percentage_owned = reward_persistence_get_purchasable_items_percentage_owned(controller_index);
            player_data->client.commendation_percent_completed = player_rewards_commendation_calculate_percent_completed(controller_index);
        }
        else
        {
            c_enum<e_player_grade, char, -1, 21> default_grade;
            c_enum<e_player_sub_grade, char, -1, 5> default_sub_grade;
            if (controller_interface->is_guest())
            {
                default_grade = k_player_grade_none;
                default_sub_grade = static_cast<e_player_sub_grade>(-1);
            }
            else
            {
                default_grade = _player_grade_0;
                default_sub_grade = _player_sub_grade_0;
            }
            player_data->client.player_grade = default_grade;
            player_data->client.player_sub_grade = default_sub_grade;
            player_data->client.flags.set(_player_configuration_from_client_recently_advanced_grades_bit, false);
            player_data->client.flags.set(_player_configuration_from_client_recently_advanced_sub_grades_bit, false);
        }

        challenge_get_player_state(controller_index, reinterpret_cast<s_player_challenge_state *>(player_data->client.challenge_state));
        player_data->client.hopper_access_flags = controller->hopper_access_flags;
        player_data->client.bungienet_user_flags = controller->bungienet_user_flags;
        player_data->client.flags.set(
            _player_configuration_from_client_controller_attached_bit,
            controller_interface->is_attached() || (get_debug_temporary_user_controllers_always_attached() && controller_interface->is_unsigned_in_user()));
        player_data->client.user_selected_team_index = _multiplayer_team_none;
        player_data->client.cheat_flags = network_banhammer_get_controller_cheat_flags(controller_index);
        player_data->client.ban_flags = network_banhammer_get_controller_ban_flags(controller_index);
        player_data->client.repeated_play_coefficient = network_banhammer_get_controller_repeated_play_coefficient(controller_index);
    }
}

void user_interface_controller_update_network_properties(e_controller_index controller_index)
{
    c_controller_interface const * controller_interface = controller_get(controller_index);
    e_output_user_index output_user_index = controller_interface->get_output_user_index();
    if (VALID_INDEX(output_user_index, k_number_of_input_users) && network_session_interface_local_user_exists(output_user_index))
    {
        s_player_configuration player_data;
        s_player_identifier controller_user_identifier;
        s_player_voice_settings const * player_voice_settings = voice_get_controller_settings(controller_index);
        user_interface_controller_get_player_configuration(controller_index, &controller_user_identifier, &player_data);

        s_player_identifier network_user_identifier;
        if (network_session_interface_get_local_user_identifier(output_user_index, &network_user_identifier, false))
        {
            assert_tag_debug_untracked_jul_11_2011(665, memcmp(&controller_user_identifier, &network_user_identifier, sizeof(s_player_identifier))==0);
            network_session_interface_set_local_user_properties(output_user_index, controller_index, &player_data, player_voice_settings);
        }
        else
        {
            memset(&network_user_identifier, 0, sizeof(network_user_identifier));
            generate_event(_event_warning, "ui:controller: controller #%d had no session local user but tried to set network properties", controller_index);
        }
    }
}

bool user_interface_controller_xbox_live_account_signed_in(e_controller_index controller_index)
{
    c_controller_interface const * controller_interface = controller_get(controller_index);
    return controller_interface->is_silver_or_gold_live();
}

bool user_interface_controller_xbox_live_is_guest_account(e_controller_index controller_index)
{
    c_controller_interface const * controller_interface = controller_get(controller_index);
    return controller_interface->is_guest();
}

e_controller_index user_interface_controller_get_first_xbox_live_signed_in_non_guest(void)
{
    e_controller_index controller_index_out = k_no_controller;
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (user_interface_controller_xbox_live_account_signed_in(controller_index) &&
            !user_interface_controller_xbox_live_is_guest_account(controller_index))
        {
            controller_index_out = controller_index;
            break;
        }
    }
    return controller_index_out;
}

e_controller_index user_interface_controller_get_next_controller(e_controller_index controller_index)
{
    switch (controller_index)
    {
    case k_no_controller:
        controller_index = static_cast<e_controller_index>(0);
        break;
    case 0:
        controller_index = static_cast<e_controller_index>(1);
        break;
    case 1:
        controller_index = static_cast<e_controller_index>(2);
        break;
    case 2:
        controller_index = static_cast<e_controller_index>(3);
        break;
    default:
        controller_index = k_no_controller;
        break;
    }
    return controller_index;
}

bool user_interface_controller_is_player_profile_valid(e_controller_index controller_index)
{
    c_controller_interface const * controller_interface = controller_get(controller_index);
    return controller_interface->in_use();
}

bool user_interface_controller_get_rumble_enabled(e_controller_index controller_index)
{
    (void)controller_index;
    bool enabled = true;
    return enabled;
}

bool user_interface_controller_get_autolevel_enabled(e_controller_index controller_index)
{
    c_controller_interface const * controller_interface = controller_get(controller_index);
    bool enabled = false;
    if (controller_interface->in_use())
    {
        enabled = controller_interface->get_player_profile_interface()->get_controller_auto_center_look();
    }
    return enabled;
}

bool user_interface_controller_get_southpaw_enabled(e_controller_index controller_index)
{
    c_controller_interface const * controller_interface = controller_get(controller_index);
    bool enabled = false;
    if (controller_interface->in_use())
    {
        enabled = controller_interface->get_player_profile_interface()->get_controller_southpaw();
    }
    return enabled;
}

bool user_interface_controller_get_clench_protection_enabled(e_controller_index controller_index)
{
    c_controller_interface const * controller_interface = controller_get(controller_index);
    bool enabled = false;
    if (controller_interface->in_use())
    {
        enabled = controller_interface->get_player_profile_interface()->get_controller_clench_protection();
    }
    return enabled;
}

wchar_t const * user_interface_controller_get_player_profile_name(e_controller_index controller_index)
{
    wchar_t const * player_name;
    c_controller_interface const * controller_interface = controller_get(controller_index);
    if (controller_interface->in_use())
    {
        player_name = controller_interface->get_display_name();
    }
    else
    {
        player_name = L"";
    }
    return player_name;
}

void user_interface_set_last_campaign_level(e_campaign_id campaign_id, e_map_id map_id)
{
    s_gui_game_setup_storage game_setup_storage;
    bool success = global_preferences_get_last_game_setup(&game_setup_storage);
    assert_tag_debug_untracked_jul_11_2011(820, success);

    game_setup_storage.campaign.campaign_id = campaign_id;
    game_setup_storage.campaign.map_id = map_id;
    global_preferences_set_last_game_setup(&game_setup_storage);
}

void user_interface_controller_hack_invert_look_all_controllers(void)
{
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (controller_get(controller_index)->in_use())
        {
            c_player_profile_interface * player_profile = controller_get(controller_index)->get_player_profile_interface_writable();
            if (player_profile != NULL)
            {
                player_profile->set_controller_look_inverted(!player_profile->get_controller_look_inverted(), true);
            }
        }
    }
}

void user_interface_controller_hack_look_speed_all_controllers(short look_speed)
{
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        debug_set_look_sensitivity(controller_index, look_speed);
    }
}

bool user_interface_controller_voice_allowed(e_controller_index controller_index)
{
    bool allowed = false;
    assert_tag_debug_untracked_jul_11_2011(873, VALID_CONTROLLER(controller_index));

    if (user_interface_squad_get_session_class() == _network_session_class_2)
    {
        allowed = true;
    }
    else
    {
        c_controller_interface const * controller_interface = controller_get(controller_index);
        bool friends_only = false;
        allowed = (!controller_interface->is_guest() || voice_guests_allowed()) &&
            controller_interface->is_allowed_communications(&friends_only);
        if (allowed && network_life_cycle_in_matchmaking())
        {
            c_flags<e_network_banhammer_ban_flags, unsigned short, k_network_banhammer_ban_flags_count> ban_flags =
                network_banhammer_get_controller_ban_flags(controller_index);
            allowed = allowed && !ban_flags.test(_network_banhammer_voice_banned_bit);
        }
    }
    return allowed;
}

bool voice_guests_allowed(void)
{
    return false;
}

bool user_interface_controller_voice_automuted(e_controller_index controller_index)
{
    bool automuted = false;
    assert_tag_debug_untracked_jul_11_2011(906, VALID_INDEX(controller_index, k_number_of_controllers));

    if (user_interface_squad_get_session_class() == _network_session_class_2)
    {
        automuted = false;
    }
    else if (network_life_cycle_in_matchmaking())
    {
        c_flags<e_network_banhammer_ban_flags, unsigned short, k_network_banhammer_ban_flags_count> ban_flags =
            network_banhammer_get_controller_ban_flags(controller_index);
        automuted = ban_flags.test(_network_banhammer_voice_automuted_bit);
    }
    return automuted;
}

bool user_interface_controller_voice_is_for_friends_only(e_controller_index controller_index)
{
    bool for_friends_only = false;
    assert_tag_debug_untracked_jul_11_2011(932, VALID_CONTROLLER(controller_index));

    if (user_interface_squad_get_session_class() != _network_session_class_2)
    {
        c_controller_interface const * controller_interface = controller_get(controller_index);
        bool friends_only = false;
        for_friends_only = user_interface_controller_voice_allowed(controller_index) &&
            controller_interface->is_allowed_communications(&friends_only);
        for_friends_only = for_friends_only && friends_only;
    }
    return for_friends_only;
}

bool user_interface_any_controller_voice_not_allowed(void)
{
    bool any_voice_not_allowed = false;
    if (user_interface_squad_get_session_class() != _network_session_class_2)
    {
        for (e_controller_index controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            c_controller_interface * controller = controller_get(controller_index);
            bool friends_only = false;
            if (controller->is_signed_in_to_machine() &&
                controller->is_signed_in_to_live() &&
                !controller->is_guest() &&
                !controller->is_allowed_communications(&friends_only))
            {
                any_voice_not_allowed = true;
                break;
            }
        }
    }
    return any_voice_not_allowed;
}

bool user_interface_any_controller_voice_is_for_friends_only(void)
{
    bool any_voice_for_friends_only = false;
    if (user_interface_squad_get_session_class() != _network_session_class_2)
    {
        for (e_controller_index controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            c_controller_interface * controller = controller_get(controller_index);
            bool friends_only = false;
            if (controller->is_signed_in_to_machine() &&
                controller->is_signed_in_to_live() &&
                !controller->is_guest() &&
                controller->is_allowed_communications(&friends_only) &&
                friends_only)
            {
                any_voice_for_friends_only = true;
                break;
            }
        }
    }
    return any_voice_for_friends_only;
}

void user_interface_controller_detached(e_controller_index controller_index)
{
    if (user_interface_controller_is_player_profile_valid(controller_index) &&
        !user_interface_automation_is_active() &&
        (controller_get(controller_index)->is_unsigned_in_user() || !game_in_progress() || !game_is_ui_shell()))
    {
        g_user_interface_controller_globals.controller_removed_dialog_required[controller_index] = true;
        if (!network_globals.m_detached_controller_check_disabled)
        {
            user_interface_error_manager_get()->post_error(k_gui_alert_controller_detached, controller_index, true);
        }
    }
    else
    {
        g_user_interface_controller_globals.controller_removed_dialog_required[controller_index] = false;
    }

    user_interface_controller_update_network_properties(controller_index);
}

bool user_interface_automation_is_active(void)
{
    return false;
}

void user_interface_controller_attached(e_controller_index controller_index)
{
    g_user_interface_controller_globals.controller_removed_dialog_required[controller_index] = false;
    user_interface_error_manager_get()->clear_error(k_gui_alert_controller_detached, controller_index);
    user_interface_controller_update_network_properties(controller_index);
}

void user_interface_controller_set_daily_offline_cookie_cap_reached(e_controller_index controller_index, bool reached)
{
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);
    controller->daily_offline_cookie_cap_reached = reached;
}

void user_interface_controller_set_daily_online_cookie_cap_reached(e_controller_index controller_index, bool reached)
{
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);
    controller->daily_online_cookie_cap_reached = reached;
}

void user_interface_controller_set_online_cookie_loss_count(e_controller_index controller_index, long count)
{
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);
    controller->online_cookie_loss_count = count;
}

void user_interface_controller_reset(e_controller_index controller_index)
{
    c_controller_interface * controller_interface = controller_get(controller_index);
    if (user_interface_controller_is_player_profile_valid(controller_index))
    {
        generate_event(_event_message, "ui:controller: controller #%d signed out", controller_index);
    }

    user_interface_controller_clear(controller_index);

    if (controller_interface->in_use())
    {
        e_output_user_index output_user_index = controller_interface->get_output_user_index();
        if (static_cast<long>(output_user_index) != -1)
        {
            network_session_interface_remove_local_user(output_user_index);
        }
    }

    if (controller_interface->is_unsigned_in_user())
    {
        controller_activate_as_unsigned_in_user(controller_index, false);
    }

    controller_interface->reset_output_user_index();
}

void user_interface_controller_clear(e_controller_index controller_index)
{
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);
    controller->hopper_access_flags = 0;
    controller->bungienet_user_flags.clear();
    controller->griefer = false;
    controller->notification_pending = false;
    controller->daily_offline_cookie_cap_reached = false;
    controller->daily_online_cookie_cap_reached = false;
    controller->online_rewards_player_prompt_shown = false;
    controller->online_cookie_loss_count = -1;
    controller->online_session_id_valid = false;
    memset(controller->online_session_id, 0, sizeof(controller->online_session_id));
}

e_campaign_progress user_interface_controller_calculate_campaign_completion(c_player_profile_interface const * player_profile)
{
    assert_tag_debug_untracked_jul_11_2011(1628, player_profile);

    e_campaign_progress result = _campaign_progress_none;
    bool level_completion[k_campaign_difficulty_levels_count][64];
    bool any_level_completed[k_campaign_difficulty_levels_count];
    bool whole_game_completed[k_campaign_difficulty_levels_count];

    long campaign_levels = levels_get_campaign_level_count(_campaign_id_default);
    if (campaign_levels > 0)
    {
        for (long difficulty_index = _campaign_difficulty_level_impossible; difficulty_index >= _campaign_difficulty_level_easy; difficulty_index--)
        {
            any_level_completed[difficulty_index] = false;
            whole_game_completed[difficulty_index] = true;

            for (long level_index = 0; level_index < campaign_levels; level_index++)
            {
                bool level_completed =
                    player_profile->get_map_completed_at_difficulty_level(_campaign_game_mode_solo, level_index, static_cast<e_campaign_difficulty_level>(difficulty_index)) ||
                    player_profile->get_map_completed_at_difficulty_level(_campaign_game_mode_coop, level_index, static_cast<e_campaign_difficulty_level>(difficulty_index));
                bool level_completed_on_difficulty_or_higher = false;

                level_completion[difficulty_index][level_index] = level_completed;
                any_level_completed[difficulty_index] = any_level_completed[difficulty_index] || level_completed;

                for (long higher_difficulty_index = difficulty_index; higher_difficulty_index < k_campaign_difficulty_levels_count; higher_difficulty_index++)
                {
                    level_completed_on_difficulty_or_higher = level_completed_on_difficulty_or_higher || level_completion[higher_difficulty_index][level_index];
                }

                whole_game_completed[difficulty_index] = whole_game_completed[difficulty_index] && level_completed_on_difficulty_or_higher;
            }
        }

        if (whole_game_completed[_campaign_difficulty_level_impossible])
        {
            result = _campaign_progress_complete_impossible;
        }
        else if (whole_game_completed[_campaign_difficulty_level_hard])
        {
            result = _campaign_progress_complete_hard;
        }
        else if (whole_game_completed[_campaign_difficulty_level_normal])
        {
            result = _campaign_progress_complete_normal;
        }
        else if (whole_game_completed[_campaign_difficulty_level_easy])
        {
            result = _campaign_progress_complete_easy;
        }
        else if (any_level_completed[_campaign_difficulty_level_impossible])
        {
            result = _campaign_progress_partial_impossible;
        }
        else if (any_level_completed[_campaign_difficulty_level_hard])
        {
            result = _campaign_progress_partial_hard;
        }
        else if (any_level_completed[_campaign_difficulty_level_normal])
        {
            result = _campaign_progress_partial_normal;
        }
        else if (any_level_completed[_campaign_difficulty_level_easy])
        {
            result = _campaign_progress_partial_easy;
        }
    }

    return result;
}

e_controller_index user_interface_controller_get_new_user_controller_index(void)
{
    e_controller_index result = k_no_controller;
    if (user_interface_controller_get_signed_in_controller_count() == 1)
    {
        e_controller_index controller_index = controller_get_first_signed_in_controller_with_real_profile();
        if (VALID_INDEX(controller_index, k_number_of_controllers))
        {
            c_controller_interface const * controller = controller_get(controller_index);
            if (controller->player_profile_interface_has_valid_contents())
            {
                c_player_profile_interface const * profile = controller->get_player_profile_interface();
                if (profile != NULL && !profile->test_new_user_experience_flag(_new_user_experience_0))
                {
                    result = controller_index;
                }
            }
        }
    }
    return result;
}

void user_interface_get_last_campaign_level(e_campaign_id * campaign_id, e_map_id * map_id)
{
    c_global_preferences_accessor accessor;
    s_gui_game_setup_storage * game_setup = accessor.get_last_game_setup();

    assert_tag_debug_untracked_jul_11_2011(1742, campaign_id);
    assert_tag_debug_untracked_jul_11_2011(1743, map_id);
    assert_tag_debug_untracked_jul_11_2011(1744, game_setup);

    *campaign_id = game_setup->campaign.campaign_id;
    *map_id = game_setup->campaign.map_id;

    if (!game_setup->campaign.is_valid() || *campaign_id == _campaign_id_none || *map_id == _map_id_none)
    {
        *campaign_id = _campaign_id_default;
        *map_id = _map_id_first;
    }
}

char * user_interface_get_last_campaign_level_path(char * path, long maximum_characters)
{
    vassert_tag_debug_untracked_jul_11_2011(1764, path != NULL, "path!=NULL");
    vassert_tag_debug_untracked_jul_11_2011(1765, maximum_characters > 0, "maximum_characters>0");

    e_campaign_id campaign_id;
    e_map_id map_id;
    user_interface_get_last_campaign_level(&campaign_id, &map_id);
    if (campaign_id != _campaign_id_none && map_id != _map_id_none)
    {
        if (campaign_id == g_user_interface_foreign_globals.last_campaign_id &&
            map_id == g_user_interface_foreign_globals.last_map_id)
        {
            strncpy(path, g_user_interface_foreign_globals.last_scenario_path, k_maximum_last_scenario_path_length);
        }
        else
        {
            path[0] = '\0';
            levels_get_path(campaign_id, map_id, path, maximum_characters);
            strncpy(g_user_interface_foreign_globals.last_scenario_path, path, k_maximum_last_scenario_path_length);
            g_user_interface_foreign_globals.last_campaign_id = campaign_id;
            g_user_interface_foreign_globals.last_map_id = map_id;
        }
    }
    return path;
}

/* ---------- private code */

static void event_manager_update(unsigned long now)
{
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        s_game_input_state * input_state;
        input_abstraction_get_input_state(controller_index, &input_state);

        if (can_use_claws() &&
            input_state->abstract_gamepad_buttons[_gamepad_binary_button_left_thumb].down_frames() > 0 &&
            input_state->abstract_gamepad_buttons[_gamepad_binary_button_right_thumb].down_frames() > 0)
        {
            continue;
        }

        e_controller_component component = _controller_component_stick_left_thumb;
        bool event_was_processed = true;
        int16_point2d vector = { 0 };
        bool suppress_ui_events = false;
        if (can_use_claws())
        {
            suppress_ui_events =
                input_state->abstract_gamepad_buttons[_gamepad_binary_button_left_thumb].down_frames() != 0 &&
                input_state->abstract_gamepad_buttons[_gamepad_binary_button_right_thumb].down_frames() != 0;
        }

        if (!suppress_ui_events)
        {
            if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_a].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_a));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_b].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_b));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_x].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_x));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_y].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_y));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_left_bumper].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_left_bumper));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_right_bumper].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_right_bumper));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_start].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_start));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_back].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_back));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_analog_button_left_trigger].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_analog_button_left_trigger));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_analog_button_right_trigger].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_analog_button_right_trigger));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_left_thumb].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_left_thumb));
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_right_thumb].down_frames() == 1)
            {
                event_manager_button_pressed(controller_index, static_cast<e_gamepad_button>(_gamepad_binary_button_right_thumb));
            }
            else
            {
                event_was_processed = false;

                if (input_state->abstract_sticks[_gamepad_stick_left].x != 0 ||
                    input_state->abstract_sticks[_gamepad_stick_left].y != 0)
                {
                    vector.x = ABS(input_state->abstract_sticks[_gamepad_stick_left].x) >= k_analog_stick_recognition_threshold
                        ? input_state->abstract_sticks[_gamepad_stick_left].x
                        : 0;
                    vector.y = ABS(input_state->abstract_sticks[_gamepad_stick_left].y) >= k_analog_stick_recognition_threshold
                        ? input_state->abstract_sticks[_gamepad_stick_left].y
                        : 0;
                }

                if (vector.x == 0 && vector.y == 0)
                {
                    long dpad_directions_tabbed = 0;

                    if (dpad_button_tabbed(true,
                        input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_up].down_frames(),
                        input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_up].down_msec()))
                    {
                        vector.x = 0;
                        vector.y = 1;
                        component = _controller_component_button_dpad_up;
                        dpad_directions_tabbed++;
                    }

                    if (dpad_button_tabbed(true,
                        input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_down].down_frames(),
                        input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_down].down_msec()))
                    {
                        vector.x = 0;
                        vector.y = -1;
                        component = _controller_component_button_dpad_down;
                        dpad_directions_tabbed++;
                    }

                    if (dpad_button_tabbed(false,
                        input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_right].down_frames(),
                        input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_right].down_msec()))
                    {
                        vector.x = 1;
                        vector.y = 0;
                        component = _controller_component_button_dpad_right;
                        dpad_directions_tabbed++;
                    }

                    if (dpad_button_tabbed(false,
                        input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_left].down_frames(),
                        input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_left].down_msec()))
                    {
                        vector.x = -1;
                        vector.y = 0;
                        component = _controller_component_button_dpad_left;
                        dpad_directions_tabbed++;
                    }

                    if (dpad_directions_tabbed > 1)
                    {
                        vector.x = 0;
                        vector.y = 0;
                    }

                    if (vector.x != 0 || vector.y != 0)
                    {
                        vector.x *= SHORT_MAX;
                        vector.y *= SHORT_MAX;
                    }
                }

                if (vector.x != 0 || vector.y != 0)
                {
                    event_manager_tab(_gamepad_stick_left, controller_index, &vector, now, component);
                    g_controller_was_tabbed_last_update[controller_index][_gamepad_stick_left] = true;
                }
                else if (g_controller_was_tabbed_last_update[controller_index][_gamepad_stick_left])
                {
                    assert_tag_debug_untracked_jul_11_2011(1272, vector.x==0);
                    assert_tag_debug_untracked_jul_11_2011(1273, vector.y==0);

                    event_manager_tab(_gamepad_stick_left, controller_index, &vector, now, component);
                    g_controller_was_tabbed_last_update[controller_index][_gamepad_stick_left] = false;
                }

                vector.x = ABS(input_state->abstract_sticks[_gamepad_stick_right].x) >= k_analog_stick_recognition_threshold
                    ? input_state->abstract_sticks[_gamepad_stick_right].x
                    : 0;
                vector.y = ABS(input_state->abstract_sticks[_gamepad_stick_right].y) >= k_analog_stick_recognition_threshold
                    ? input_state->abstract_sticks[_gamepad_stick_right].y
                    : 0;

                if (vector.x != 0 || vector.y != 0)
                {
                    event_manager_tab(_gamepad_stick_right, controller_index, &vector, now, component);
                    g_controller_was_tabbed_last_update[controller_index][_gamepad_stick_right] = true;
                    event_manager_alt_stick_depressed(controller_index, &vector, component);
                }
                else if (g_controller_was_tabbed_last_update[controller_index][_gamepad_stick_right])
                {
                    event_manager_tab(_gamepad_stick_right, controller_index, &vector, now, component);
                    g_controller_was_tabbed_last_update[controller_index][_gamepad_stick_right] = false;
                }
            }

            send_stick_magnitude_events(controller_index, input_state->abstract_sticks[_gamepad_stick_left], _gamepad_stick_left);
            send_stick_magnitude_events(controller_index, input_state->abstract_sticks[_gamepad_stick_right], _gamepad_stick_right);
        }
        else
        {
            event_was_processed = false;
        }

        if (event_was_processed)
        {
            break;
        }
    }
}

static bool dpad_button_tabbed(bool tab_is_vertical, unsigned char button_frames, unsigned short button_msec)
{
    (void)tab_is_vertical;

    bool tabbed = false;
    s_user_interface_shared_globals const * ui_globals = user_interface_shared_tag_globals_try_and_get();
    if (ui_globals != NULL)
    {
        if (button_frames == 1)
        {
            tabbed = true;
        }
        else if (button_msec >= ui_globals->navigation_tab_delay)
        {
            tabbed = true;
        }
    }
    return tabbed;
}

static void send_stick_magnitude_events(e_controller_index controller_index, int16_point2d stick_position, e_gamepad_stick gamepad_stick)
{
    if (stick_position.x != 0 || stick_position.y != 0)
    {
        bool left_stick = (gamepad_stick == _gamepad_stick_left);
        if (stick_position.x != 0)
        {
            s_event_record event;
            event.controller = controller_index;
            event.type = _event_type_stick_magnitude;
            event.event_value = stick_position.x;
            event.component = left_stick ? _controller_component_stick_left_x : _controller_component_stick_right_x;
            user_interface_controller_input_event_submit(&event);
        }
        if (stick_position.y != 0)
        {
            s_event_record event;
            event.controller = controller_index;
            event.type = _event_type_stick_magnitude;
            event.event_value = stick_position.y;
            event.component = left_stick ? _controller_component_stick_left_y : _controller_component_stick_right_y;
            user_interface_controller_input_event_submit(&event);
        }
    }
}

static void event_manager_tab(e_gamepad_stick gamepad_stick, e_controller_index controller_index, int16_point2d const * vector, unsigned long now, e_controller_component component)
{
    s_user_interface_shared_globals const * ui_globals = user_interface_shared_tag_globals_try_and_get();
    if (ui_globals != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(1352, VALID_CONTROLLER(controller_index));

        c_controller_interface * controller = controller_get(controller_index);
        unsigned long tab_timer = 0;
        unsigned long initial_run_tab_timer = 0;
        int16_point2d last_tab = { 0 };

        if (controller != NULL)
        {
            tab_timer = controller->get_tab_timer(gamepad_stick);
            initial_run_tab_timer = controller->get_initial_run_tab_timer(gamepad_stick);
            last_tab = controller->get_last_tab(gamepad_stick);
        }

        bool tab_horiz_now = ABS(vector->x) >= k_analog_stick_recognition_threshold;
        bool horizontal_tabbed_last = ABS(last_tab.x) > k_analog_stick_recognition_threshold;
        bool tab_vert_now = ABS(vector->y) >= k_analog_stick_recognition_threshold;
        bool tab_vert_last = ABS(last_tab.y) > k_analog_stick_recognition_threshold;

        bool use_fast_tab = initial_run_tab_timer && now - initial_run_tab_timer >= ui_globals->navigation_tab_fast_wait;
        bool repeat_tab = false;
        bool tabbed = false;
        if (tab_timer)
        {
            repeat_tab = now - tab_timer >= (use_fast_tab ? ui_globals->navigation_tab_fast_delay : ui_globals->navigation_tab_delay);
        }

        if (g_use_old_sloppy_stick_behavior)
        {
            tabbed |= (tab_horiz_now && !horizontal_tabbed_last);
            tabbed |= (tab_vert_now && !tab_vert_last);
            tabbed |= repeat_tab;
        }
        else
        {
            tabbed |= tab_horiz_now && (!horizontal_tabbed_last || repeat_tab) && (!tab_vert_now && !tab_vert_last);
            tabbed |= tab_vert_now && (!tab_vert_last || repeat_tab) && (!tab_horiz_now && !horizontal_tabbed_last);
        }

        if (!vector->x && !vector->y)
        {
            tab_timer = 0;
            initial_run_tab_timer = 0;
        }
        else
        {
            s_event_record event;
            event.controller = controller_index;
            event.component = component;
            event.event_value = NONE;

            if (ABS(vector->x) >= k_analog_stick_recognition_threshold)
            {
                if (tabbed)
                {
                    if (SGN(vector->x) > 0)
                    {
                        event.type = gamepad_stick == _gamepad_stick_left ? _event_type_tab_right : _event_type_alt_tab_right;
                    }
                    else
                    {
                        event.type = gamepad_stick == _gamepad_stick_left ? _event_type_tab_left : _event_type_alt_tab_left;
                    }
                    user_interface_controller_input_event_submit(&event);

                    tab_timer = now;
                    if (!initial_run_tab_timer)
                    {
                        initial_run_tab_timer = now;
                    }
                }

                s_event_record button_event = event;
                button_event.type = _event_type_button_press;
                if (SGN(vector->x) > 0)
                {
                    button_event.component = (gamepad_stick == _gamepad_stick_right)
                        ? _controller_component_stick_right_stick_right
                        : (component == _controller_component_stick_left_thumb ? _controller_component_stick_left_stick_right : component);
                }
                else
                {
                    button_event.component = (gamepad_stick == _gamepad_stick_right)
                        ? _controller_component_stick_right_stick_left
                        : (component == _controller_component_stick_left_thumb ? _controller_component_stick_left_stick_left : component);
                }
                user_interface_controller_input_event_submit(&button_event);
            }
            if (ABS(vector->y) >= k_analog_stick_recognition_threshold)
            {
                if (tabbed)
                {
                    if (SGN(vector->y) > 0)
                    {
                        event.type = gamepad_stick == _gamepad_stick_left ? _event_type_tab_up : _event_type_alt_tab_up;
                    }
                    else
                    {
                        event.type = gamepad_stick == _gamepad_stick_left ? _event_type_tab_down : _event_type_alt_tab_down;
                    }
                    user_interface_controller_input_event_submit(&event);

                    tab_timer = now;
                    if (!initial_run_tab_timer)
                    {
                        initial_run_tab_timer = now;
                    }
                }

                s_event_record button_event = event;
                button_event.type = _event_type_button_press;
                if (SGN(vector->y) > 0)
                {
                    button_event.component = (gamepad_stick == _gamepad_stick_right)
                        ? _controller_component_stick_right_stick_up
                        : (component == _controller_component_stick_left_thumb ? _controller_component_stick_left_stick_up : component);
                }
                else
                {
                    button_event.component = (gamepad_stick == _gamepad_stick_right)
                        ? _controller_component_stick_right_stick_down
                        : (component == _controller_component_stick_left_thumb ? _controller_component_stick_left_stick_down : component);
                }
                user_interface_controller_input_event_submit(&button_event);
            }
        }

        if (controller != NULL)
        {
            controller->set_tab_timer(gamepad_stick, tab_timer);
            controller->set_initial_run_tab_timer(gamepad_stick, initial_run_tab_timer);
            controller->set_last_tab(gamepad_stick, *vector);
        }
    }
}

static void event_manager_alt_stick_depressed(e_controller_index controller_index, int16_point2d const * vector, e_controller_component component)
{
    assert_tag_debug_untracked_jul_11_2011(1505, VALID_CONTROLLER(controller_index));

    s_event_record event;
    event.controller = controller_index;
    event.component = component;
    event.event_value = NONE;

    if (ABS(vector->x) >= k_analog_stick_recognition_threshold)
    {
        if (SGN(vector->x) > 0)
        {
            event.type = _event_type_alt_stick_right;
        }
        else
        {
            event.type = _event_type_alt_stick_left;
        }
        user_interface_controller_input_event_submit(&event);
    }
    else if (ABS(vector->y) >= k_analog_stick_recognition_threshold)
    {
        if (SGN(vector->y) > 0)
        {
            event.type = _event_type_alt_stick_up;
        }
        else
        {
            event.type = _event_type_alt_stick_down;
        }
        user_interface_controller_input_event_submit(&event);
    }
}

static void event_manager_button_pressed(e_controller_index controller_index, e_gamepad_button button)
{
    s_event_record event;
    event.type = _event_type_button_press;
    event.controller = controller_index;

    switch (button)
    {
    case _gamepad_binary_button_a:
        event.component = _controller_component_button_a;
        break;
    case _gamepad_binary_button_b:
        event.component = _controller_component_button_b;
        break;
    case _gamepad_binary_button_x:
        event.component = _controller_component_button_x;
        break;
    case _gamepad_binary_button_y:
        event.component = _controller_component_button_y;
        break;
    case _gamepad_binary_button_left_bumper:
        event.component = _controller_component_button_left_shoulder;
        break;
    case _gamepad_binary_button_right_bumper:
        event.component = _controller_component_button_right_shoulder;
        break;
    case _gamepad_analog_button_left_trigger:
        event.component = _controller_component_button_left_trigger;
        break;
    case _gamepad_analog_button_right_trigger:
        event.component = _controller_component_button_right_trigger;
        break;
    case _gamepad_binary_button_start:
        event.component = _controller_component_button_start;
        break;
    case _gamepad_binary_button_back:
        event.component = _controller_component_button_back;
        break;
    case _gamepad_binary_button_left_thumb:
        event.component = _controller_component_button_left_stick;
        break;
    case _gamepad_binary_button_right_thumb:
        event.component = _controller_component_button_right_stick;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1551, "unreachable");
        break;
    }

    event.event_value = k_button_press_event_value;
    user_interface_controller_input_event_submit(&event);
}

static void user_interface_controller_input_event_submit(s_event_record const * event)
{
    window_manager_get()->handle_global_controller_event(event);
}

static void update_rewards_notifications(e_controller_index controller_index)
{
    s_user_interface_controller * controller = user_interface_controller_get(controller_index);

    if (controller->daily_offline_cookie_cap_reached)
    {
        controller->daily_offline_cookie_cap_reached = !user_interface_error_manager_get()->post_controller_toast(k_gui_alert_daily_offline_cookie_cap, controller_index);
    }

    if (controller->daily_online_cookie_cap_reached)
    {
        controller->daily_online_cookie_cap_reached = !user_interface_error_manager_get()->post_controller_toast(k_gui_alert_daily_online_cookie_cap, controller_index);
    }

    if (!controller->online_rewards_player_prompt_shown && controller->online_cookie_loss_count > 0)
    {
        c_cui_screen_parameters screen_parameters(_console_window, controller_index);
        c_cui_dialog_parameters dialog_parameters;
        c_cui_dialog_reference dialog_reference;
        screen_parameters.m_unknown_14 = 0;

        cui_dialog_parameters_load(k_gui_dialog_become_online_rewards_player_prompt, &dialog_parameters);
        dialog_parameters.user_data = controller->online_cookie_loss_count;
        dialog_parameters.dialog_result_callback = handle_become_online_rewards_player_prompt_dialog_result;

        if (!dialog_reference.create(cui_screen_manager_get(), &screen_parameters, &dialog_parameters))
        {
            generate_event(_event_error, "ui: failed to create dialog reference for becoming online rewards player prompt");
        }

        controller->online_cookie_loss_count = -1;
        controller->online_rewards_player_prompt_shown = true;
    }

    {
        c_player_profile_interface * player_profile_interface = controller_get(controller_index)->try_and_get_player_profile_interface_writable();
        bool can_display_alerts = false;
        if (cui_screen_manager_available())
        {
            e_window_index window_index = user_interface_get_window_for_controller(controller_index);
            can_display_alerts = (window_index == _console_window)
                ? is_window_available(_console_window)
                : (is_window_available(_console_window) && is_window_available(window_index));
        }

        if (can_display_alerts && player_profile_interface != NULL)
        {
            if (player_rewards_grade_and_subgrade_available(controller_index) &&
                player_rewards_get_controller_grade(controller_index) > _player_grade_0 &&
                !player_profile_interface->test_new_user_experience_flag(_new_user_experience_2) &&
                !player_rewards_reward_state_ever_online(controller_index) &&
                !controller->online_rewards_player_prompt_shown)
            {
                e_gui_location location = user_interface_networking_get_current_location();
                if (location == _gui_location_main_menu || location == _gui_location_pregame_lobby)
                {
                    user_interface_error_manager_get()->post_error(k_gui_alert_online_rewards_available, controller_index, false);
                    player_profile_interface->set_new_user_experience_flag(_new_user_experience_2, true, true);
                }
            }

            if (!player_profile_interface->test_new_user_experience_flag(_new_user_experience_3))
            {
                e_campaign_progress progress = user_interface_controller_calculate_campaign_completion(player_profile_interface);
                if (progress >= _campaign_progress_complete_easy && progress <= _campaign_progress_complete_impossible)
                {
                    e_gui_location location = user_interface_networking_get_current_location();
                    if (location == _gui_location_main_menu || location == _gui_location_pregame_lobby)
                    {
                        user_interface_error_manager_get()->post_error(k_gui_alert_campaign_complete, controller_index, false);
                        player_profile_interface->set_new_user_experience_flag(_new_user_experience_3, true, true);
                    }
                }
            }
        }
    }
}

static bool is_window_available(e_window_index window_index)
{
    bool available = false;
    if (cui_screen_manager_available())
    {
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        available =
            !screen_manager->category_active(window_index, _cui_screen_category_2) &&
            !screen_manager->category_active(window_index, _cui_screen_category_3) &&
            !screen_manager->category_active(window_index, _cui_screen_category_7) &&
            !screen_manager->category_active(window_index, _cui_screen_category_8) &&
            !screen_manager->category_active(window_index, _cui_screen_category_13);
    }
    return available;
}

static bool handle_become_online_rewards_player_prompt_dialog_result(c_dialog_result_message const * message)
{
    if (message->get_dialog_result() == _gui_dialog_choice_first)
    {
        reward_persistence_notify_controller_wants_to_become_online_rewards_player(message->get_controller());
    }
    return true;
}

unsigned long c_controller_interface::get_tab_timer(e_gamepad_stick stick)
{
    return m_tab_states[stick].tab_timer;
}

void c_controller_interface::set_tab_timer(e_gamepad_stick stick, unsigned long timer)
{
    m_tab_states[stick].tab_timer = timer;
}

unsigned long c_controller_interface::get_initial_run_tab_timer(e_gamepad_stick stick)
{
    return m_tab_states[stick].initial_run_tab_timer;
}

void c_controller_interface::set_initial_run_tab_timer(e_gamepad_stick stick, unsigned long timer)
{
    m_tab_states[stick].initial_run_tab_timer = timer;
}

int16_point2d c_controller_interface::get_last_tab(e_gamepad_stick stick)
{
    return m_tab_states[stick].last_tab;
}

void c_controller_interface::set_last_tab(e_gamepad_stick stick, int16_point2d last_tab)
{
    m_tab_states[stick].last_tab = last_tab;
}

bool c_player_profile_interface::get_recently_advanced_grades(void) const
{
    return m_recently_advanced_grades;
}

bool c_player_profile_interface::get_recently_advanced_sub_grades(void) const
{
    return m_recently_advanced_sub_grades;
}

bool c_player_profile_interface::test_new_user_experience_flag(e_new_user_experience flag) const
{
    return m_new_user_experience_flags.test(flag);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
