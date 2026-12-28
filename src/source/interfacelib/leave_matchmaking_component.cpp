/* ---------- headers */

#include "interfacelib\leave_matchmaking_component.h"

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_component_type_leave_matchmaking = 0x001000A0,
    k_cui_component_category_leave_matchmaking = 9,
    k_string_id_leave_matchmaking_leader_dialog = 0x00060025,
    k_string_id_leave_matchmaking_member_dialog = 0x00060026,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_leave_matchmaking_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_leave_matchmaking,
    k_cui_component_category_leave_matchmaking,
    &cui_component_create<c_leave_matchmaking_component>,
    &cui_component_clone<c_leave_matchmaking_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_leave_matchmaking_component::c_leave_matchmaking_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_leave_matchmaking_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance()),
    m_confirmation_dialog()
{
}

c_leave_matchmaking_component::c_leave_matchmaking_component(c_leave_matchmaking_component const & other) :
    c_event_handler_component(other),
    m_confirmation_dialog(other.m_confirmation_dialog)
{
}

/* ---------- private code */

void c_leave_matchmaking_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    s_cui_dialog_result dialog_result;
    if (m_confirmation_dialog.get_result(&dialog_result))
    {
        if (dialog_result.dialog_name == k_string_id_leave_matchmaking_leader_dialog &&
            dialog_result.selection_index == 0)
        {
            user_interface_matchmaking_abort();
        }
        else if (dialog_result.dialog_name == k_string_id_leave_matchmaking_member_dialog &&
            dialog_result.selection_index == 0)
        {
            user_interface_leave_sessions(
                _user_interface_session_leave_to_pre_game_lobby,
                _user_interface_session_leaving_backing_out_of_searching);
        }
    }
}

void c_leave_matchmaking_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    if (get_mode() == _cui_component_mode_running && input_event != NULL)
    {
        s_life_cycle_matchmaking_progress progress;
        user_interface_matchmaking_get_matchmaking_progress(&progress);
        if (progress.progress_type == _life_cycle_matchmaking_progress_searching_for_match ||
            progress.progress_type == _life_cycle_matchmaking_progress_assembling_match)
        {
            long dialog_name = user_interface_squad_local_peer_is_leader()
                ? k_string_id_leave_matchmaking_leader_dialog
                : k_string_id_leave_matchmaking_member_dialog;
            cui_dialog_reference_create(
                &m_confirmation_dialog,
                update_context,
                input_event->get_controller_index(),
                dialog_name);
        }
    }
}
