/* ---------- headers */

#include "interfacelib\leave_lobby_component.h"

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\main.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_leave_lobby_component_type_name = 0x0010009F,
    k_leave_lobby_component_category = 9,

    k_dialog_back_out_lobby_local_players_with_profile = 0x00060010,
    k_dialog_back_out_lobby_local_players_no_profile = 0x00060011,
    k_dialog_back_out_lobby_remote_players = 0x00060012,
    k_dialog_back_out_main_menu_no_profile = 0x00060013,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_leave_lobby_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_leave_lobby_component_type_name,
    k_leave_lobby_component_category,
    &cui_component_create<c_leave_lobby_component>,
    &cui_component_clone<c_leave_lobby_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_leave_lobby_component::c_leave_lobby_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_leave_lobby_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance()),
    m_dialog_reference()
{
}

c_leave_lobby_component::c_leave_lobby_component(c_leave_lobby_component const & other) :
    c_event_handler_component(other),
    m_dialog_reference(other.m_dialog_reference)
{
}

/* ---------- private code */

void c_leave_lobby_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    s_cui_dialog_result dialog_result;
    if (m_dialog_reference.get_result(&dialog_result))
    {
        if (dialog_result.dialog_name == k_dialog_back_out_lobby_local_players_with_profile &&
            dialog_result.selection_index == 0)
        {
            user_interface_leave_sessions(
                _user_interface_session_leave_to_main_menu,
                _user_interface_session_leaving_backing_out_of_pre_game);
        }
        else if (dialog_result.dialog_name == k_dialog_back_out_lobby_local_players_no_profile)
        {
            if (dialog_result.selection_index == 0)
            {
                user_interface_leave_sessions(
                    _user_interface_session_leave_to_main_menu,
                    _user_interface_session_leaving_backing_out_of_pre_game);
            }
            else if (dialog_result.selection_index == 1)
            {
                controller_get(dialog_result.selection_event.get_controller_index())->set_as_unsigned_in_user(false);
            }
        }
        else if (dialog_result.dialog_name == k_dialog_back_out_main_menu_no_profile &&
            dialog_result.selection_index == 0)
        {
            controller_get(dialog_result.selection_event.get_controller_index())->set_as_unsigned_in_user(false);
        }
        else if (dialog_result.dialog_name == k_dialog_back_out_lobby_remote_players &&
            dialog_result.selection_index == 0)
        {
            user_interface_leave_sessions(
                _user_interface_session_leave_to_pre_game_lobby,
                _user_interface_session_leaving_backing_out_of_pre_game);
        }
    }
}

void c_leave_lobby_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (get_mode() == _cui_component_mode_running && input_event != NULL)
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface * controller = controller_get(controller_index);
        long dialog_name = k_string_id_invalid;

        if (user_interface_squad_get_machine_count() > 1)
        {
            dialog_name = k_dialog_back_out_lobby_remote_players;
        }
        else if (controller->is_unsigned_in_user())
        {
            dialog_name = k_dialog_back_out_main_menu_no_profile;
        }
        else if (user_interface_squad_get_local_player_count() > 1)
        {
            if (controller->is_signed_in_to_machine())
            {
                dialog_name = k_dialog_back_out_lobby_local_players_with_profile;
            }
            else
            {
                dialog_name = k_dialog_back_out_lobby_local_players_no_profile;
            }
        }
        else
        {
            user_interface_leave_sessions(
                _user_interface_session_leave_to_main_menu,
                _user_interface_session_leaving_backing_out_of_pre_game);
        }

        if (dialog_name != k_string_id_invalid)
        {
            cui_dialog_reference_create(&m_dialog_reference, update_context, controller_index, dialog_name);
        }
    }
}
