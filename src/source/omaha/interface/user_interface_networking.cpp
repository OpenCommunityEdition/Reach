/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha\interface\user_interface_networking.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\interface\user_interface_session.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\game.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_time.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "baselib\system_time_xenon.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\online\online_guide_xenon.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\text\unicode.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_watcher.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\interface\gui_pregame_setup_manager.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\rasterizer\rasterizer_loading_screen.h"
#include "omaha\networking\online\online_files.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_results.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\networking\online\online_achievements.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\networking\transport\transport_qos.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\logic\network_active_roster_join_manager.h"
#include "omaha\main\game_preferences.h"
#include "omaha\scenario\scenario.h"
#include "core\corelib\cseries\cseries_macros.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_networking.cpp"

/* ---------- constants */

static long const k_gui_dialog_missing_required_dlc_marketplace_prompt = 0x00060066;

/* ---------- prototypes */

void user_interface_network_dialogs_update(void);
bool user_interface_networking_handle_dialog_result(c_dialog_result_message const * message);
void user_interface_networking_reset(void);
void data_mine_insert_qos_service(s_transport_qos_result const * qos_result, e_online_nat_type nat_type);
void user_interface_networking_start_game_when_ready_update(void);
void user_interface_networking_join_update(void);
void user_interface_networking_in_progress_update(void);
void user_interface_sanitize_game_setup_preferences_for_remote_squad_join(void);
void user_interface_join_to_remote_squad_internal(
    bool join_squad,
    bool join_from_recruiting,
    bool join_to_public_slots,
    e_network_session_class session_class,
    s_transport_secure_identifier const * session_id,
    s_transport_secure_key const * session_key,
    s_transport_secure_address const * host_address);
static bool handle_missing_required_dlc_marketplace_prompt_result(c_dialog_result_message const * message);
extern bool network_build_is_compatible(long executable_type, long executable_version, long compatible_version);
extern void online_guide_show_marketplace(e_controller_index controller_index);

/* ---------- globals */

static s_user_interface_networking_globals user_interface_networking_globals;

/* ---------- public code */

void user_interface_networking_initialize(void)
{
    user_interface_networking_reset();
    user_interface_session_initialize();
}

void user_interface_networking_dispose(void)
{
    user_interface_networking_reset();
    user_interface_session_dispose();
}

void user_interface_networking_initialize_for_new_map(void)
{
    user_interface_networking_globals.dialog.construct();
    user_interface_networking_globals.join_in_progress.construct();
    user_interface_networking_globals.online_guide_in_progress.construct();
    user_interface_networking_globals.arena_message.construct();
    user_interface_networking_globals.no_storage_device_chosen.construct();
    user_interface_networking_globals.data_mine_in_progress.construct();
    user_interface_networking_globals.data_mine_in_progress_enabled = true;

    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        user_interface_networking_globals.challenge_toast[controller_index].construct();
    }

    network_banhammer_update_for_new_map();
    user_interface_networking_globals.start_game_when_ready = false;
}

void user_interface_networking_dispose_from_old_map(void)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        user_interface_networking_globals.challenge_toast[controller_index].destruct();
    }

    user_interface_networking_globals.data_mine_in_progress.destruct();
    user_interface_networking_globals.no_storage_device_chosen.destruct();
    user_interface_networking_globals.arena_message.destruct();
    user_interface_networking_globals.online_guide_in_progress.destruct();
    user_interface_networking_globals.join_in_progress.destruct();
    user_interface_networking_globals.dialog.destruct();
}

void user_interface_networking_memory_initialize(e_map_memory_configuration map_memory_configuration)
{
    user_interface_session_memory_initialize(map_memory_configuration);
}

void user_interface_networking_memory_dispose(void)
{
    user_interface_session_memory_dispose();
}

void user_interface_networking_update(void)
{
    user_interface_networking_start_game_when_ready_update();
    user_interface_network_dialogs_update();
    user_interface_networking_join_update();
    user_interface_networking_in_progress_update();
    user_interface_session_update();
}

void user_interface_network_dialogs_update(void)
{
    long desired_alert = k_string_id_invalid;
    long desired_dialog = k_string_id_invalid;
    e_controller_index desired_controller = k_no_controller;

    if (user_interface_networking_globals.active_alert != k_string_id_invalid)
    {
        assert_tag_debug_untracked_jul_11_2011(303, user_interface_networking_globals.active_dialog == k_string_id_invalid);
        if (!user_interface_error_manager_get()->get_error(k_any_controller, user_interface_networking_globals.active_alert, NULL))
        {
            for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
            {
                if (network_session_interface_get_local_user_state(output_user_index) >= _network_interface_user_state_3)
                {
                    network_session_interface_set_is_zombie_local_user(output_user_index, true);
                }
            }
            user_interface_networking_globals.active_alert = k_string_id_invalid;
            user_interface_networking_globals.sign_in_error = 0;
            user_interface_networking_globals.sign_in_controller = k_no_controller;
        }
    }

    if (user_interface_networking_globals.active_dialog != k_string_id_invalid)
    {
        c_cui_dialog_reference const * dialog_reference = user_interface_networking_globals.dialog.get_const();
        bool dialog_active = false;
        if (dialog_reference->is_valid() && dialog_reference->get_name() == user_interface_networking_globals.active_dialog)
        {
            dialog_active = true;
        }
        else
        {
            c_message const * message = NULL;
            while (user_interface_messaging_get_next_message(-1, k_any_controller, static_cast<e_window_index>(255), &message))
            {
                if (message->get_type() == 6)
                {
                    c_dialog_result_message const * result = static_cast<c_dialog_result_message const *>(message);
                    if (result->get_dialog_name() == user_interface_networking_globals.active_dialog)
                    {
                        dialog_active = true;
                        break;
                    }
                }
            }
        }
        if (!dialog_active)
        {
            user_interface_networking_globals.active_dialog = k_string_id_invalid;
            user_interface_networking_globals.sign_in_error = 0;
            user_interface_networking_globals.sign_in_controller = k_no_controller;
            user_interface_networking_globals.current_screen_name = k_string_id_invalid;
            user_interface_networking_globals.dialog.get()->destroy();
        }
    }

    long desired_error_state = 0;
    long signed_in_user_count = 0;
    desired_controller = k_no_controller;
    for (e_output_user_index output_user_index = first_output_user(); output_user_index != k_output_user_none; output_user_index = next_output_user(output_user_index))
    {
        e_network_interface_user_state user_state = network_session_interface_get_local_user_state(output_user_index);
        if (network_session_interface_get_is_user_signed_in(output_user_index))
        {
            ++signed_in_user_count;
        }
        if (user_state == desired_error_state)
        {
            desired_controller = k_any_controller;
        }
        else if (user_state > desired_error_state)
        {
            desired_error_state = user_state;
            desired_controller = k_any_controller;
        }
    }

    if (!user_interface_networking_xbox_guide_was_active_recently() &&
        !signed_in_user_count &&
        desired_error_state < 14 &&
        (network_life_cycle_in_squad_session(NULL) || user_interface_networking_globals.active_alert == 0x40044) &&
        game_in_progress())
    {
        if (game_is_ui_shell())
        {
            desired_error_state = 14;
        }
        else
        {
            user_interface_leave_sessions(_user_interface_session_leave_to_pre_game_lobby, _user_interface_session_leaving_all_controllers_signed_out);
        }
    }

    if (desired_error_state >= _network_interface_user_state_3)
    {
        if (desired_error_state >= user_interface_networking_globals.sign_in_error)
        {
            switch (desired_error_state)
            {
            case 13:
                if (network_squad_session_get_session_class() == _network_session_class_xbox_live)
                {
                    desired_dialog = 0x60004;
                }
                else
                {
                    desired_dialog = 0x60005;
                }
                break;
            case 3:
                desired_dialog = 0x6000C;
                break;
            case 4:
                desired_alert = 0x400AC;
                break;
            case 5:
                desired_alert = 0x4007D;
                break;
            case 6:
                desired_alert = 0x40080;
                break;
            case 8:
                desired_alert = 0x4007E;
                break;
            case 9:
                desired_alert = 0x4007F;
                break;
            case 7:
                desired_alert = 0x40081;
                break;
            case 10:
                desired_alert = 0x4007C;
                break;
            case 11:
                desired_alert = 0x40002;
                break;
            case 14:
                desired_alert = 0x40044;
                break;
            case 12:
                desired_dialog = 0x60006;
                break;
            default:
                generate_event(_event_warning, "ui:networking: bad error state %d - can't map it to a dialog", desired_error_state);
            }
        }
        else
        {
            desired_alert = user_interface_networking_globals.active_alert;
            desired_dialog = user_interface_networking_globals.active_dialog;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(503, desired_alert == k_string_id_invalid || desired_dialog == k_string_id_invalid);
    if (user_interface_xbox_guide_is_active())
    {
        desired_dialog = k_string_id_invalid;
        desired_alert = k_string_id_invalid;
        user_interface_networking_globals.sign_in_pending = false;
        user_interface_networking_globals.xbox_guide_active = true;
        user_interface_networking_globals.xbox_guide_time = network_time_get();
    }
    else
    {
        if (user_interface_networking_globals.xbox_guide_active)
        {
            user_interface_networking_globals.xbox_guide_time = network_time_get();
            user_interface_networking_globals.xbox_guide_active = false;
            desired_dialog = k_string_id_invalid;
            desired_alert = k_string_id_invalid;
        }
        else if (network_time_since(user_interface_networking_globals.xbox_guide_time) < 500)
        {
            desired_dialog = k_string_id_invalid;
            desired_alert = k_string_id_invalid;
        }

        if (user_interface_networking_globals.sign_in_pending)
        {
            desired_dialog = k_string_id_invalid;
            desired_alert = k_string_id_invalid;
        }
    }

    if (user_interface_networking_globals.active_alert != k_string_id_invalid &&
        (user_interface_networking_globals.active_alert != desired_alert || user_interface_networking_globals.sign_in_controller != desired_controller))
    {
        user_interface_error_manager_get()->clear_error(user_interface_networking_globals.active_alert, user_interface_networking_globals.sign_in_controller);
        user_interface_networking_globals.active_alert = k_string_id_invalid;
        user_interface_networking_globals.sign_in_error = 0;
        user_interface_networking_globals.sign_in_controller = k_no_controller;
    }

    if (user_interface_networking_globals.active_dialog != k_string_id_invalid &&
        (user_interface_networking_globals.active_dialog != desired_dialog || user_interface_networking_globals.sign_in_controller != desired_controller))
    {
        assert_tag_debug_untracked_jul_11_2011(559, user_interface_networking_globals.current_screen_name != k_string_id_invalid);
        bool dialog_valid = user_interface_networking_globals.dialog.get_const()->is_valid();
        user_interface_networking_globals.dialog.get()->destroy();
        if (dialog_valid)
        {
            user_interface_networking_globals.sign_in_dialog_dismissed = true;
            user_interface_networking_globals.active_dialog = k_string_id_invalid;
            user_interface_networking_globals.sign_in_error = 0;
            user_interface_networking_globals.sign_in_controller = k_no_controller;
            user_interface_networking_globals.current_screen_name = k_string_id_invalid;
        }
    }

    if (user_interface_networking_globals.active_alert == k_string_id_invalid &&
        user_interface_networking_globals.active_dialog == k_string_id_invalid &&
        (desired_alert != k_string_id_invalid || desired_dialog != k_string_id_invalid))
    {
        if (desired_alert != k_string_id_invalid)
        {
            user_interface_error_manager_get()->post_error(desired_alert, desired_controller, false);
            if (desired_alert == 0x40044)
            {
                network_life_cycle_end();
            }
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(594, desired_dialog != k_string_id_invalid);
            long screen_name = k_string_id_invalid;
            bool created = false;
            {
                c_cui_screen_parameters screen_parameters(_console_window, desired_controller);
                c_cui_dialog_parameters dialog_parameters;
                screen_parameters.m_unknown_10 = false;
                cui_dialog_parameters_load(desired_dialog, &dialog_parameters);
                dialog_parameters.dialog_result_callback = user_interface_networking_dialogs_handle_results;
                screen_name = 0;
                created = user_interface_networking_globals.dialog.get()->create(cui_screen_manager_get(), &screen_parameters, &dialog_parameters);
            }
            if (created)
            {
                user_interface_networking_globals.current_screen_name = screen_name;
            }
            else
            {
                generate_event(_event_warning, "ui:networking: unable to load dialog");
                desired_error_state = 0;
                desired_controller = k_no_controller;
                desired_dialog = k_string_id_invalid;
            }
        }
        user_interface_networking_globals.sign_in_error = desired_error_state;
        user_interface_networking_globals.sign_in_controller = desired_controller;
        user_interface_networking_globals.active_alert = desired_alert;
        user_interface_networking_globals.active_dialog = desired_dialog;
    }
}

long c_cui_dialog_reference::get_name(void) const
{
    c_cui_dialog_pipe const * pipe = get_pipe();
    return pipe ? *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00) : -1;
}

c_cui_dialog_pipe * c_cui_dialog_reference::get_pipe(void) const
{
    return static_cast<c_cui_dialog_pipe *>(c_cui_screen_reference::get_pipe());
}

inline unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

bool user_interface_networking_dialogs_handle_results(c_dialog_result_message const * message)
{
    bool handled = false;
    bool update_user_state = false;
    e_network_interface_user_state new_state = _network_interface_user_state_none;

    switch (message->get_dialog_name())
    {
    case 0x60004:
        switch (message->get_dialog_result())
        {
        case _gui_dialog_choice_first:
            online_guide_show_sign_in_ui(4, 0);
            user_interface_networking_globals.sign_in_pending = true;
            break;
        default:
            if (!user_interface_networking_globals.sign_in_dialog_dismissed)
                update_user_state = true;
            break;
        }
        handled = true;
        break;

    case 0x60005:
        switch (message->get_dialog_result())
        {
        case _gui_dialog_choice_first:
            online_guide_show_sign_in_ui(4, 0);
            user_interface_networking_globals.sign_in_pending = true;
            break;
        case static_cast<e_gui_dialog_choice>(1):
        {
            e_output_user_index output_user_index = controller_get(message->get_controller())->get_or_create_output_user_index();
            if (output_user_index >= 0 && output_user_index < k_number_of_output_users)
                network_session_interface_set_local_user_state(output_user_index, static_cast<e_network_interface_user_state>(12));
            break;
        }
        default:
            if (!user_interface_networking_globals.sign_in_dialog_dismissed)
                update_user_state = true;
            break;
        }
        handled = true;
        break;

    case 0x60006:
        switch (message->get_dialog_result())
        {
        case _gui_dialog_choice_first:
            controller_get(message->get_controller())->set_as_unsigned_in_user(true);
            break;
        }
        update_user_state = true;
        handled = true;
        break;

    case 0x6000C:
    case 0x6000D:
    case 0x6000E:
    case 0x6000F:
        switch (message->get_dialog_result())
        {
        default:
            online_guide_show_sign_in_ui(4, 4);
            user_interface_networking_globals.sign_in_pending = true;
            break;
        case static_cast<e_gui_dialog_choice>(1):
            user_interface_squad_set_session_advertisement(static_cast<e_gui_network_session_advertisement_mode>(4));
            update_user_state = true;
            new_state = _network_interface_user_state_valid;
            break;
        }
        handled = true;
        break;
    }

    if (handled == true)
    {
        if (update_user_state)
        {
            for (e_output_user_index user_index = first_output_user(); user_index != k_output_user_none; user_index = next_output_user(user_index))
            {
                if (network_session_interface_get_local_user_state(user_index) == user_interface_networking_globals.sign_in_error)
                    network_session_interface_set_local_user_state(user_index, new_state);
            }
        }

        user_interface_networking_globals.active_dialog = -1;
        user_interface_networking_globals.sign_in_error = 0;
        user_interface_networking_globals.sign_in_controller = k_no_controller;
        user_interface_networking_globals.sign_in_dialog_dismissed = false;
        user_interface_networking_globals.dialog.get()->destroy();
    }
    return handled;
}

void user_interface_networking_dialogs_request_join(e_output_user_index output_user_index)
{
    long join_in_progress = 0;
    for (e_output_user_index user_index = first_output_user(); user_index != k_output_user_none; user_index = next_output_user(user_index))
    {
        if (network_session_interface_get_local_user_state(user_index) >= _network_interface_user_state_3)
        {
            join_in_progress = 1;
        }
    }

    if (!join_in_progress)
    {
        bool can_join = true;
        if (user_interface_squad_exists())
        {
            e_network_join_refuse_reason refuse_reason = user_interface_squad_is_joinable();
            if (refuse_reason != _network_join_refuse_reason_none)
            {
                network_session_set_player_failure_reason(output_user_index, refuse_reason);
                can_join = false;
            }
        }

        if (can_join)
        {
            network_session_interface_set_local_user_state(output_user_index, _network_interface_user_state_13);
        }
    }
}

void user_interface_set_desired_multiplayer_mode(e_desired_multiplayer_mode desired_mode)
{
    assert_tag_debug_untracked_jul_11_2011(810, IN_RANGE_INCLUSIVE(desired_mode, _desired_multiplayer_mode_none, k_number_of_desired_multiplayer_modes));

    for (e_controller_index controller_index = user_interface_controller_get_next_controller(k_no_controller);
         controller_index != k_no_controller;
         controller_index = user_interface_controller_get_next_controller(controller_index))
    {
        wchar_t const * profile_name = user_interface_controller_get_player_profile_name(controller_index);
        if (profile_name && ustrlen(profile_name) > 0)
        {
            user_interface_session_set_name(profile_name, profile_name);
            break;
        }
    }

    if (desired_mode == _desired_multiplayer_mode_none)
    {
        user_interface_squad_set_start_mode(_network_game_start_mode_none);
    }
    else if (desired_mode == _desired_multiplayer_mode_coop)
    {
        user_interface_squad_set_start_mode(_network_game_start_mode_custom_game);
        user_interface_initialize_coop_game_settings();
    }
    else if (desired_mode == _desired_multiplayer_mode_custom_game)
    {
        user_interface_squad_set_start_mode(_network_game_start_mode_custom_game);
    }
    else if (desired_mode == _desired_multiplayer_mode_matchmaking)
    {
        user_interface_squad_set_start_mode(_network_game_start_mode_matchmaking);
    }
    else if (desired_mode == _desired_multiplayer_mode_film)
    {
        user_interface_squad_set_start_mode(_network_game_start_mode_film);
    }
}

bool user_interface_networking_xbox_guide_was_active_recently(void)
{
    bool result = false;

    if (user_interface_xbox_guide_is_active())
    {
        result = true;
    }
    else if (network_time_since(user_interface_networking_globals.xbox_guide_time) < 500)
    {
        result = true;
    }

    return result;
}

void user_interface_simulation_describe_status(long * status_string, float * progress)
{
    assert_tag_debug_untracked_jul_11_2011(878, status_string!=NULL);
    assert_tag_debug_untracked_jul_11_2011(879, progress!=NULL);

    e_simulation_status status = simulation_get_status();
    switch (status)
    {
    case _simulation_status_2:
        *status_string = 816;
        break;

    case _simulation_status_1:
    case _simulation_status_3:
        *status_string = 817;
        break;

    case _simulation_status_9:
    case _simulation_status_11:
        *status_string = 818;
        break;

    case _simulation_status_4:
    case _simulation_status_10:
        *status_string = 819;
        break;

    case _simulation_status_5:
    case _simulation_status_7:
    case _simulation_status_8:
        *status_string = 820;
        break;

    case _simulation_status_6:
    case _simulation_status_12:
    case _simulation_status_13:
        *status_string = 821;
        break;

    default:
        *status_string = 815;
        break;
    }

    *progress = 0.0f;
}

void user_interface_network_update_live_service_qos(s_transport_qos_result const * qos_result)
{
    assert_tag_debug_untracked_jul_11_2011(935, qos_result);

    data_mine_insert_qos_service(qos_result, online_get_nat_type());
    network_bandwidth_notify_live_service_qos_measurement(qos_result);
    network_session_interface_set_live_service_qos(qos_result);
}

bool user_interface_network_get_live_connection_info(
    s_transport_qos_result * qos_result,
    e_online_nat_type * nat_type,
    long * estimated_bandwidth_bps)
{
    return network_session_interface_get_live_connection_info(qos_result, nat_type, estimated_bandwidth_bps);
}

bool user_interface_network_get_is_processing_sign_in_error(void)
{
    return user_interface_networking_globals.active_alert != -1 || user_interface_networking_globals.active_dialog != -1;
}

long user_interface_networking_get_name_from_gui_game_mode(e_gui_game_mode game_mode)
{
    long name = -1;
    switch (game_mode)
    {
    case 0:
        name = 0x20081;
        break;
    case 1:
        name = 0x20083;
        break;
    case 6:
        name = 0x20084;
        break;
    case 2:
        name = 0x20082;
        break;
    case 3:
        name = 809;
        break;
    case 4:
        name = 0x20087;
        break;
    case 5:
        name = 0x20088;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(978, "unreachable");
    }
    return name;
}

e_gui_location user_interface_networking_get_current_location(void)
{
    e_gui_location location = _gui_location_none;
    if (user_interface_squad_exists_or_is_leaving())
    {
        switch (user_interface_get_session_game_mode())
        {
        case _session_game_mode_none:
            break;

        case _session_game_mode_pregame:
            if (user_interface_networking_globals.start_game_when_ready || user_interface_networking_globals.last_game_started == 2)
            {
                location = _gui_location_none;
            }
            else
            {
                location = _gui_location_pregame_lobby;
            }
            break;

        case _session_game_mode_matchmaking:
        {
            s_life_cycle_matchmaking_progress progress;
            user_interface_matchmaking_get_matchmaking_progress(&progress);
            switch (progress.progress_type)
            {
            case _life_cycle_matchmaking_progress_none:
                break;

            case _life_cycle_matchmaking_progress_searching_for_match:
            case _life_cycle_matchmaking_progress_assembling_match:
            case _life_cycle_matchmaking_progress_setting_up_match:
                location = _gui_location_matchmaking_searching;
                break;

            case _life_cycle_matchmaking_progress_configuring_match:
                location = _gui_location_matchmaking_configuring_match;
                break;

            case _life_cycle_matchmaking_progress_post_match:
                location = _gui_location_postgame_lobby;
                break;

            default:
                halt_tag_debug_untracked_jul_11_2011(1027, "unreachable");
                break;
            }
            break;
        }

        case _session_game_mode_in_game:
            location = _gui_location_in_game;
            break;

        case _session_game_mode_postgame:
            location = _gui_location_postgame_lobby;
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(1038, "unreachable");
            break;
        }
    }
    else if (user_interface_target_squad_exists())
    {
        // Keep the location unset while joining the target squad.
    }
    else
    {
        location = _gui_location_main_menu;
        if (game_in_progress() && !game_is_ui_shell())
        {
            location = _gui_location_in_game;
        }
    }

    return location;
}

bool user_interface_networking_enter_pregame_location(e_gui_game_mode game_mode)
{
    bool success = true;
    bool new_squad = false;

    if (!user_interface_squad_exists())
    {
        success = user_interface_create_new_squad(
            user_interface_all_local_players_are_online_enabled() && online_is_connected_to_live()
                ? _network_session_class_xbox_live
                : _network_session_class_system_link);
        new_squad = true;
    }

    if (success)
    {
        success = c_gui_pregame_setup_manager::get()->initialize_game_mode(game_mode, new_squad);
    }

    return success;
}

void user_interface_networking_set_start_game_when_ready(bool start_game_when_ready, e_controller_index controller_index)
{
    user_interface_networking_globals.start_game_when_ready = start_game_when_ready;
    user_interface_networking_globals.start_game_controller = controller_index;
    user_interface_networking_globals.last_game_started = start_game_when_ready ? 1 : 0;

    if (!start_game_when_ready)
    {
        user_interface_leave_sessions(_user_interface_session_leave_to_main_menu, _user_interface_session_leaving_backing_out_of_pre_game);
        c_rasterizer_loading_screen::stop();
    }
}

void user_interface_networking_clear_last_game_started(void)
{
    generate_event(_event_message, "networking:ui: clearning last game started flag");
    user_interface_networking_globals.last_game_started = 0;
}

bool user_interface_networking_get_start_game_when_ready(void)
{
    return user_interface_networking_globals.start_game_when_ready;
}

e_controller_index user_interface_networking_get_saved_game_controller(void)
{
    e_controller_index controller_index = k_no_controller;
    if (user_interface_squad_get_player_count() == 1)
    {
        s_user_interface_session_player_index player_index;
        for (s_user_interface_session_player_index * player = user_interface_squad_get_first_valid_player(&player_index);
             player != NULL;
             player = user_interface_squad_get_next_valid_player(&player_index))
        {
            controller_index = user_interface_squad_get_controller_index(player);
            if (controller_index != k_no_controller)
            {
                break;
            }
        }
    }
    return controller_index;
}

bool user_interface_networking_build_is_compatible(long executable_type, long executable_version, long compatible_version)
{
    return network_build_is_compatible(executable_type, executable_version, compatible_version);
}

void user_interface_initialize_coop_game_settings(void)
{
    if (user_interface_squad_local_peer_is_leader())
    {
        if (!user_interface_squad_set_simulation_protocol(_network_game_simulation_protocol_synchronous))
        {
            generate_event(_event_warning, "ui:networking: failed to request change to simulation protocl to set up coop");
        }
    }
}

void user_interface_networking_set_ui_upload_quota(long bits_per_second)
{
    online_files_set_upstream_quota(bits_per_second == NONE ? NONE : bits_per_second / 8);
}

c_game_results const * user_interface_networking_get_final_game_results(void)
{
    c_game_results const * result = NULL;
    c_game_results const * game_results = game_results_get_final_results();
    if (game_results && game_results->valid_for_user_interface)
    {
        result = game_results;
    }
    return result;
}

void user_interface_networking_show_signed_out_while_in_live_alert(void)
{
    long alert_name = 0x40082;
    user_interface_error_manager_get()->post_error(alert_name, k_any_controller, false);
}

void user_interface_join_remote_session(
    bool join_from_recruiting,
    e_network_session_class session_class,
    s_transport_secure_identifier const * remote_session_id,
    s_transport_secure_address const * remote_host_address,
    s_transport_secure_key const * key)
{
    long dialog_name = -1;
    bool sanitize_preferences = true;

    assert_tag_debug_untracked_jul_11_2011(1202, remote_session_id);
    assert_tag_debug_untracked_jul_11_2011(1203, remote_host_address);
    assert_tag_debug_untracked_jul_11_2011(1204, key);

    if (user_interface_squad_exists())
    {
        bool alone = user_interface_squad_get_player_count() <= user_interface_squad_get_local_player_count();
        bool can_bring_squad = !alone && user_interface_squad_local_peer_is_leader() && session_class == network_squad_session_get_session_class();
        switch (user_interface_get_session_game_mode())
        {
        default:
            break;
        case 1:
        case 2:
        case 4:
            if (user_interface_squad_get_player_count() - user_interface_squad_get_local_player_count() > 0)
            {
                if (can_bring_squad)
                    dialog_name = 0x6001E;
                else if (!alone)
                    dialog_name = 0x6001F;
            }
            break;

        case 3:
            switch (user_interface_squad_get_ui_game_mode())
            {
            default:
                break;
            case _gui_game_mode_campaign_lobby:
                if (alone)
                    dialog_name = 0x60059;
                else if (can_bring_squad)
                    dialog_name = 0x6004A;
                else
                    dialog_name = 0x6004B;
                break;
            case _gui_game_mode_survival_lobby:
                if (alone)
                    dialog_name = 0x6005A;
                else if (can_bring_squad)
                    dialog_name = 0x6004C;
                else
                    dialog_name = 0x6004D;
                break;
            case _gui_game_mode_matchmaking_lobby:
                {
                    s_hopper_information hopper_information;
                    if (user_interface_matchmaking_get_hopper_information(user_interface_matchmaking_get_hopper(), &hopper_information))
                    {
                        if (hopper_information.field_4A && hopper_information.field_4B)
                            dialog_name = can_bring_squad ? 0x60052 : 0x60053;
                        else if (hopper_information.field_4A)
                            dialog_name = can_bring_squad ? 0x60050 : 0x60051;
                        else if (hopper_information.field_4B)
                            dialog_name = can_bring_squad ? 0x60054 : 0x60055;
                        else
                            dialog_name = can_bring_squad ? 0x6004E : 0x6004F;
                    }
                }
                break;
            case _gui_game_mode_custom_games_lobby:
            case _gui_game_mode_map_editor_lobby:
                if (alone)
                    dialog_name = 0x60058;
                else if (can_bring_squad)
                    dialog_name = 0x6001E;
                else
                    dialog_name = 0x6001F;
                break;
            case _gui_game_mode_theater_lobby:
                if (alone)
                    dialog_name = 0x6005B;
                else if (can_bring_squad)
                    dialog_name = 0x60056;
                else
                    dialog_name = 0x60057;
                break;
            }
            break;
        }
    }

    if (dialog_name != -1)
    {
        bool success = false;
        c_cui_screen_parameters screen_parameters(_console_window, k_any_controller);
        c_cui_dialog_parameters dialog_parameters;
        screen_parameters.m_unknown_10 = false;
        cui_dialog_parameters_load(dialog_name, &dialog_parameters);
        dialog_parameters.dialog_result_callback = user_interface_networking_handle_dialog_result;
        success = user_interface_networking_globals.dialog.get()->create(cui_screen_manager_get(), &screen_parameters, &dialog_parameters);
        if (success)
        {
            user_interface_networking_globals.join_dialog = dialog_name;
            user_interface_networking_globals.join_from_recruiting = join_from_recruiting;
            user_interface_networking_globals.session_class = session_class;
            user_interface_networking_globals.session_id = *remote_session_id;
            user_interface_networking_globals.host_address = *remote_host_address;
            user_interface_networking_globals.session_key = *key;
        }
    }
    else
    {
        if (user_interface_get_session_game_mode() == _session_game_mode_matchmaking)
        {
            network_life_cycle_abort_matchmaking();
            sanitize_preferences = false;
        }
        user_interface_join_to_remote_squad_internal(!network_squad_session_local_peer_is_leader(),
            join_from_recruiting, true, session_class, remote_session_id, key, remote_host_address);
    }

    if (sanitize_preferences)
        user_interface_sanitize_game_setup_preferences_for_remote_squad_join();
}

bool user_interface_join_squad_active(void)
{
    return network_join_is_join_to_squad_in_progress();
}

bool user_interface_networking_handle_dialog_result(c_dialog_result_message const * message)
{
    bool handled = false;
    switch (message->get_dialog_name())
    {
    case 0x6001E:
    case 0x6004A:
    case 0x6004C:
    case 0x60056:
        switch (message->get_dialog_result())
        {
        case _gui_dialog_choice_first:
            user_interface_join_to_remote_squad_internal(
                false,
                user_interface_networking_globals.join_from_recruiting,
                true,
                user_interface_networking_globals.session_class,
                &user_interface_networking_globals.session_id,
                &user_interface_networking_globals.session_key,
                &user_interface_networking_globals.host_address);
            break;
        case _gui_dialog_choice_second:
            user_interface_join_to_remote_squad_internal(
                true,
                user_interface_networking_globals.join_from_recruiting,
                true,
                user_interface_networking_globals.session_class,
                &user_interface_networking_globals.session_id,
                &user_interface_networking_globals.session_key,
                &user_interface_networking_globals.host_address);
            break;
        }
        handled = true;
        break;
    case 0x6001F:
    case 0x6004B:
    case 0x6004D:
    case 0x6004E:
    case 0x6004F:
    case 0x60050:
    case 0x60051:
    case 0x60052:
    case 0x60053:
    case 0x60054:
    case 0x60055:
    case 0x60057:
    case 0x60058:
    case 0x60059:
    case 0x6005A:
    case 0x6005B:
        switch (message->get_dialog_result())
        {
        case _gui_dialog_choice_first:
            if (user_interface_get_session_game_mode() == _session_game_mode_matchmaking)
            {
                network_life_cycle_abort_matchmaking();
            }
            user_interface_join_to_remote_squad_internal(
                true,
                user_interface_networking_globals.join_from_recruiting,
                true,
                user_interface_networking_globals.session_class,
                &user_interface_networking_globals.session_id,
                &user_interface_networking_globals.session_key,
                &user_interface_networking_globals.host_address);
            break;
        }
        handled = true;
        break;
    }
    return handled;
}

void user_interface_networking_notify_booted_from_session(e_network_session_boot_reason boot_reason)
{
    switch (boot_reason)
    {
    case static_cast<e_network_session_boot_reason>(0):
        generate_event(_event_message, "networking:ui: posting alert and taking us back to the pre-game lobby (in-game)");
        user_interface_error_manager_get()->post_error(0x4000C, k_any_controller, false);
        user_interface_leave_sessions(_user_interface_session_leave_to_pre_game_lobby, _user_interface_session_leaving_booted);
        break;

    case static_cast<e_network_session_boot_reason>(4):
        generate_event(_event_message, "networking:ui: posting alert and taking us back to the pre-game lobby (from-ui)");
        user_interface_error_manager_get()->post_error(0x4000D, k_any_controller, false);
        user_interface_leave_sessions(_user_interface_session_leave_to_pre_game_lobby, _user_interface_session_leaving_booted);
        break;
    }
}

void user_interface_networking_notify_file_transfer_event(s_content_item_metadata const * metadata, long toast_name)
{
    c_static_wchar_string<1024> event_string;
    if (user_interface_global_string_get(toast_name, &event_string))
    {
        c_static_wchar_string<1024> message;
        message.set(metadata->display.name);
        message.append(event_string.get_string());
        user_interface_error_manager_get()->post_toast_with_custom_message(toast_name, NULL, message.get_string());
    }
}

void user_interface_networking_notify_file_download_started(s_content_item_metadata const * metadata)
{
    user_interface_networking_notify_file_transfer_event(metadata, _string_id_toast_file_download_started);
}

void user_interface_networking_notify_file_download_paused(s_content_item_metadata const * metadata)
{
    user_interface_networking_notify_file_transfer_event(metadata, _string_id_toast_file_download_paused);
}

void user_interface_networking_notify_file_download_resumed(s_content_item_metadata const * metadata)
{
    long toast = k_string_id_invalid;
    switch (metadata->general.type)
    {
    case _content_item_type_film:
    case _content_item_type_film_clip:
        toast = 0x40086;
        break;
    case _content_item_type_game_variant:
        toast = 0x40087;
        break;
    case _content_item_type_map_variant:
        toast = 0x40088;
        break;
    case _content_item_type_screenshot:
        toast = 0x40089;
        break;
    }

    if (toast == k_string_id_invalid)
    {
        toast = 0x4004A;
        generate_event(_event_warning, "ui:networking:download: didn't match file of type %d to a toast", metadata->general.type);
    }

    user_interface_networking_notify_file_transfer_event(metadata, toast);
}

void user_interface_networking_notify_file_download_complete(s_content_item_metadata const * metadata)
{
    long toast_name = -1;
    switch (metadata->general.type)
    {
    case _content_item_type_film:
    case _content_item_type_film_clip:
        toast_name = 0x4008A;
        break;

    case _content_item_type_game_variant:
        toast_name = 0x4008B;
        break;

    case _content_item_type_map_variant:
        toast_name = 0x4008C;
        break;

    case _content_item_type_screenshot:
        toast_name = 0x4008D;
        break;
    }

    if (toast_name == -1)
    {
        toast_name = 0x4004A;
        generate_event(_event_warning, "ui:networking:download: didn't match file of type %d to a toast", metadata->general.type);
    }

    user_interface_networking_notify_file_transfer_event(metadata, toast_name);
}

void user_interface_networking_notify_file_upload_started(s_content_item_metadata const * metadata)
{
    user_interface_networking_notify_file_transfer_event(metadata, _string_id_toast_file_upload_started);
}

void user_interface_networking_notify_file_upload_paused(s_content_item_metadata const * metadata)
{
    user_interface_networking_notify_file_transfer_event(metadata, _string_id_toast_file_upload_paused);
}

void user_interface_networking_notify_file_upload_resumed(s_content_item_metadata const * metadata)
{
    user_interface_networking_notify_file_transfer_event(metadata, _string_id_toast_file_upload_resumed);
}

void user_interface_networking_notify_file_upload_complete(e_controller_index controller_index, s_content_item_metadata const * metadata)
{
    long toast_name = -1;
    switch (metadata->general.type)
    {
    case _content_item_type_film:
    case _content_item_type_film_clip:
        toast_name = 0x40091;
        if (VALID_CONTROLLER(controller_index) && metadata->creation_history.author_xuid == controller_get(controller_index)->get_player_xuid())
        {
            challenge_handle_progress_flag(controller_index, _challenge_progress_flag_upload_film_clip_that_you_authored);
        }
        break;

    case _content_item_type_game_variant:
        toast_name = 0x40092;
        break;

    case _content_item_type_map_variant:
        toast_name = 0x40093;
        break;

    case _content_item_type_screenshot:
        toast_name = 0x40094;
        break;
    }

    if (toast_name == -1)
    {
        toast_name = 0x4005D;
        generate_event(_event_warning, "ui:networking:upload: didn't match file of type %d to a toast", metadata->general.type);
    }

    user_interface_networking_notify_file_transfer_event(metadata, toast_name);
    if (VALID_CONTROLLER(controller_index))
    {
        controller_grant_achievement(controller_index, static_cast<e_achievement>(34));
    }
}

bool user_interface_networking_should_show_teams(void)
{
    bool show_teams = false;
    if (user_interface_squad_in_matchmaking())
    {
        s_life_cycle_matchmaking_progress progress;
        user_interface_matchmaking_get_matchmaking_progress(&progress);
        if (progress.progress_type == _life_cycle_matchmaking_progress_none)
        {
            show_teams = user_interface_networking_globals.show_teams;
        }
        else if (progress.common.hopper_is_team)
        {
            show_teams |= progress.progress_type == _life_cycle_matchmaking_progress_configuring_match;
            show_teams |= progress.progress_type == _life_cycle_matchmaking_progress_post_match && progress.common.hopper_is_ranked;
        }
        user_interface_networking_globals.show_teams = show_teams;
    }
    else
    {
        e_gui_game_mode game_mode = user_interface_squad_get_ui_game_mode();
        if (game_mode == _gui_game_mode_custom_games_lobby || game_mode == _gui_game_mode_map_editor_lobby)
        {
            c_game_variant const * game_variant = user_interface_squad_get_game_variant();
            show_teams = game_variant && game_engine_variant_has_teams(game_variant);
        }
    }
    return show_teams;
}

bool user_interface_networking_should_allow_team_switching(void)
{
    bool allow_team_switching = false;
    if (!user_interface_squad_in_matchmaking())
    {
        e_gui_game_mode game_mode = user_interface_squad_get_ui_game_mode();
        if (game_mode != _gui_game_mode_theater_lobby)
        {
            c_game_variant const * game_variant = user_interface_squad_get_game_variant();
            if (game_variant)
            {
                allow_team_switching = game_engine_variant_has_teams(game_variant) || game_engine_variant_is_observer_allowed(game_variant);
            }
        }
    }
    return allow_team_switching;
}

bool user_interface_networking_should_show_skill(void)
{
    bool show_skill = false;
    if (user_interface_squad_in_matchmaking())
    {
        s_life_cycle_matchmaking_progress progress;
        user_interface_matchmaking_get_matchmaking_progress(&progress);
        show_skill = progress.common.hopper_is_ranked;
    }
    else if (user_interface_squad_exists() && user_interface_squad_get_ui_game_mode() == _gui_game_mode_matchmaking_lobby)
    {
        unsigned short hopper_identifier = user_interface_matchmaking_get_hopper();
        s_hopper_information hopper_information;
        show_skill = hopper_identifier != 0xFFFF
            && user_interface_matchmaking_get_hopper_information(hopper_identifier, &hopper_information)
            && hopper_information.field_4A;
    }

    return show_skill;
}

c_cui_arena_message_screen_reference * user_interface_networking_get_arena_message_screen_reference(void)
{
    return user_interface_networking_globals.arena_message.try_and_get();
}

c_cui_in_progress_reference * user_interface_networking_get_data_mine_in_progress_reference(void)
{
    return user_interface_networking_globals.data_mine_in_progress_enabled ? user_interface_networking_globals.data_mine_in_progress.try_and_get() : NULL;
}

void user_interface_networking_set_data_mine_in_progress_enabled(bool enabled)
{
    c_cui_in_progress_reference * reference = user_interface_networking_globals.data_mine_in_progress.try_and_get();
    user_interface_networking_globals.data_mine_in_progress_enabled = enabled;
    if (!enabled && reference)
    {
        reference->destroy();
    }
}

c_cui_challenge_toast_screen_reference * user_interface_networking_get_challenge_toast_screen_reference(e_controller_index controller_index)
{
    assert_tag_debug_untracked_jul_11_2011(1800, VALID_CONTROLLER(controller_index));
    return user_interface_networking_globals.challenge_toast[controller_index].try_and_get();
}

c_cui_in_progress_reference * user_interface_networking_get_online_guide_in_progress_reference(void)
{
    return user_interface_networking_globals.online_guide_in_progress.try_and_get();
}

c_cui_dialog_reference * user_interface_controller_get_no_storage_device_chosen_reference(void)
{
    return user_interface_networking_globals.no_storage_device_chosen.try_and_get();
}

void user_interface_networking_handle_missing_required_dlc(void)
{
    if (!user_interface_networking_globals.missing_required_dlc)
    {
        if (cui_screen_manager_available())
        {
            c_game_tag_defense_push_scope tag_defense(false);
            c_cui_screen_parameters screen_parameters(_console_window, k_any_controller);
            c_cui_dialog_parameters dialog_parameters;
            c_cui_dialog_reference dialog_reference;
            screen_parameters.m_unknown_14 = 0;

            cui_dialog_parameters_load(k_gui_dialog_missing_required_dlc_marketplace_prompt, &dialog_parameters);
            dialog_parameters.dialog_result_callback = handle_missing_required_dlc_marketplace_prompt_result;

            if (dialog_reference.create(cui_screen_manager_get(), &screen_parameters, &dialog_parameters))
            {
                user_interface_networking_globals.missing_required_dlc = true;
            }
            else
            {
                generate_event(_event_error, "ui:networking: failed to create dialog reference for missing required DLC marketplace prompt");
            }
        }
        else
        {
            generate_event(_event_error, "ui:networking: user_interface_networking_handle_missing_required_dlc() could not create a notification because the screen manager is unavailable.");
        }
    }
}

c_cui_dialog_reference::c_cui_dialog_reference(void)
{
}

void user_interface_networking_game_start_when_ready(void)
{
    user_interface_networking_globals.start_game_when_ready = true;
    user_interface_networking_globals.wait_for_join = true;
    user_interface_networking_globals.required_player_count = 0;
}

void user_interface_networking_game_start_when_joined(long required_player_count)
{
    user_interface_networking_globals.start_game_when_ready = true;
    user_interface_networking_globals.wait_for_join = true;
    user_interface_networking_globals.required_player_count = required_player_count;
}

void user_interface_networking_reset(void)
{
    memset(&user_interface_networking_globals, 0, sizeof(user_interface_networking_globals));
    user_interface_networking_globals.sign_in_controller = k_no_controller;
    user_interface_networking_globals.current_screen_name = -1;
    user_interface_networking_globals.active_alert = -1;
    user_interface_networking_globals.active_dialog = -1;
    user_interface_networking_globals.join_error = -1;
}

void data_mine_insert_qos_service(s_transport_qos_result const * qos_result, e_online_nat_type nat_type)
{
    c_datamine event(0, "qos", 1, "networking");
    event.add_long("probes_sent", qos_result->probes_sent);
    event.add_long("probes_received", qos_result->probes_received);
    event.add_long("ping_msec_minimum", qos_result->ping_msec_minimum);
    event.add_long("ping_msec_median", qos_result->ping_msec_median);
    event.add_long("bandwidth_upstream_bps", qos_result->m_upstream_bandwidth_bps);
    event.add_long("bandwidth_downstream_bps", qos_result->m_downstream_bandwidth_bps);
    event.add_long("nat_type", nat_type);
}

void user_interface_networking_start_game_when_ready_update(void)
{
    e_controller_index controller_index;
    if (user_interface_networking_globals.start_game_when_ready)
    {
        bool ready = true;
        bool cancel = false;
        controller_index = user_interface_networking_globals.start_game_controller;

        ready = ready && user_interface_squad_exists();
        ready = ready && user_interface_squad_fully_established();
        ready = ready && user_interface_get_session_game_mode() == _session_game_mode_pregame;

        cancel = cancel || !user_interface_squad_exists();
        cancel = cancel || (user_interface_get_session_game_mode() != _session_game_mode_none && user_interface_get_session_game_mode() != _session_game_mode_pregame);

        if (ready && user_interface_networking_globals.wait_for_join &&
            user_interface_squad_get_player_count() < user_interface_networking_globals.required_player_count)
        {
            ready = false;
        }

        if (ready && window_manager_get()->get_fading_amount() == 1.0f)
        {
            e_session_game_start_error start_error;
            unsigned long start_error_player_mask;
            e_session_game_start_status start_status = user_interface_squad_get_game_start_status(NULL, NULL, &start_error, &start_error_player_mask);

            if (start_status == _session_game_start_status_ready)
            {
                user_interface_squad_start_countdown_timer(controller_index, 0, 0);
            }
            else if (start_status == _session_game_start_status_error && start_error != _session_game_start_error_map_load_precaching)
            {
                generate_event(
                    _event_message,
                    "ui:networking: compaign start failed due to start error '%s' for players %04X",
                    network_game_start_error_to_string(start_error),
                    start_error_player_mask);
                user_interface_error_manager_get()->post_error(0x40011, controller_index, false);
                user_interface_leave_sessions(_user_interface_session_leave_to_pre_game_lobby, _user_interface_session_leaving_failed_to_start);
                user_interface_networking_globals.start_game_when_ready = false;
            }
        }

        if (cancel)
        {
            user_interface_networking_globals.start_game_when_ready = false;
        }
    }

    if ((!game_in_progress() || !game_is_ui_shell()) && !user_interface_networking_globals.wait_for_join)
    {
        user_interface_networking_globals.start_game_when_ready = false;
    }

    if (user_interface_networking_globals.last_game_started == 1 && game_in_progress() && !game_is_ui_shell())
    {
        user_interface_networking_globals.last_game_started = 2;
    }
    else if (user_interface_networking_globals.last_game_started == 2 && game_in_progress() && game_is_ui_shell())
    {
        user_interface_networking_globals.last_game_started = 0;
    }
}

void user_interface_networking_join_update(void)
{
    e_life_cycle_join_result join_result = network_join_get_squad_join_result(_network_join_squad_join_source_none);
    if (join_result == _life_cycle_join_result_in_progress)
    {
        s_network_active_roster_outgoing_join_session_data session_data;
        e_network_active_roster_outgoing_join_update_type update_type;
        if (!network_active_roster_outgoing_join_in_progress(&session_data, &update_type))
        {
            user_interface_networking_globals.joining = true;
        }
    }
    else if (join_result != _life_cycle_join_result_in_progress && user_interface_networking_globals.joining)
    {
        long error_name = -1;
        switch (join_result)
        {
        case _life_cycle_join_result_none:
        case _life_cycle_join_result_in_progress:
            break;
        case _life_cycle_join_result_generic_error:
            error_name = 0x40029;
            break;
        case 3:
            error_name = 0x40026;
            break;
        case 4:
            error_name = 0x4002D;
            break;
        case 5:
            error_name = 0x40028;
            break;
        case 6:
            error_name = 0x40030;
            break;
        case 7:
            error_name = 0x4002A;
            break;
        case 8:
            error_name = 0x4002E;
            break;
        case 9:
            error_name = 0x4002B;
            break;
        case 10:
            error_name = 0x40033;
            break;
        case 11:
            error_name = 0x40032;
            break;
        case 12:
            error_name = 0x40031;
            break;
        case 13:
            error_name = 0x40036;
            break;
        case 14:
            error_name = 0x40035;
            break;
        case 15:
            error_name = 0x40034;
            break;
        case 16:
            error_name = 0x4002C;
            break;
        case 17:
            error_name = 0x40027;
            break;
        case 18:
            error_name = 0x40024;
            break;
        case 20:
            error_name = 0x40025;
            break;
        case 19:
            error_name = 0x400AD;
            break;
        default:
            error_name = 0x40029;
            generate_event(_event_warning, "ui:networking: unknown join error code '%d'", join_result);
            break;
        }

        if (error_name != -1)
        {
            user_interface_error_manager_get()->post_error(error_name, k_any_controller, false);
            user_interface_networking_globals.join_error = error_name;
        }

        network_join_clear_squad_join_result(_network_join_squad_join_source_none);
        user_interface_networking_globals.joining = false;
    }
}

void user_interface_networking_in_progress_update(void)
{
    long title_string_id = k_string_id_invalid;
    long message_string_id = k_string_id_invalid;

    if (user_interface_networking_globals.joining)
    {
        title_string_id = 0x200E8;
        message_string_id = 0x200E9;
    }
    else if (user_interface_session_is_verifying_strings())
    {
        title_string_id = 0x200EE;
        message_string_id = 0x200EF;
    }

    if (title_string_id != k_string_id_invalid)
    {
        if (!user_interface_networking_globals.join_in_progress.get_const()->is_valid())
        {
            if (title_string_id == 0x200E8 && user_interface_networking_globals.join_error != -1)
            {
                user_interface_error_manager_get()->clear_error(user_interface_networking_globals.join_error, k_any_controller);
                user_interface_networking_globals.join_error = -1;
            }

            c_cui_in_progress_parameters parameters(title_string_id, message_string_id);
            cui_in_progress_reference_create(user_interface_networking_globals.join_in_progress.get(), cui_screen_manager_get(), _console_window, k_any_controller, &parameters);
        }
    }
    else
    {
        user_interface_networking_globals.join_in_progress.get()->destroy();
    }
}

void user_interface_sanitize_game_setup_preferences_for_remote_squad_join(void)
{
    s_gui_game_setup_storage game_setup;
    global_preferences_get_last_game_setup(&game_setup);
    global_preferences_set_last_game_setup(&game_setup);
}

void user_interface_join_to_remote_squad_internal(
    bool join_squad,
    bool join_from_recruiting,
    bool join_to_public_slots,
    e_network_session_class session_class,
    s_transport_secure_identifier const * session_id,
    s_transport_secure_key const * session_key,
    s_transport_secure_address const * host_address)
{
    network_active_roster_join_manager_notify_outgoing_join();
    network_join_to_remote_squad(
        _network_join_squad_join_source_none,
        join_squad,
        join_from_recruiting,
        join_to_public_slots,
        session_class,
        session_id,
        session_key,
        host_address);
}

static bool handle_missing_required_dlc_marketplace_prompt_result(c_dialog_result_message const * message)
{
    switch (message->get_dialog_result())
    {
    case _gui_dialog_choice_first:
        online_guide_show_marketplace(message->get_controller());
        break;
    }

    return true;
}

c_cui_in_progress_reference::c_cui_in_progress_reference(void)
{
}

c_cui_screen_pipe * c_cui_screen_reference::get_pipe(void) const
{
    return m_endpoint.get_pipe();
}
