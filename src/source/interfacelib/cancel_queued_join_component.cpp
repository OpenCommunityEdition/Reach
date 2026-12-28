/* ---------- headers */

#include "interfacelib\cancel_queued_join_component.h"

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\logic\network_active_roster_join_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_component_type_cancel_queued_join = 0x0010001C,
    k_cui_component_category_cancel_queued_join = 9,
    k_string_id_confirm_queued_join_cancellation = 0x00060062,
};

/* ---------- definitions */

/* ---------- prototypes */

bool outgoing_join_in_progress(void);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_cancel_queued_join_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_cancel_queued_join,
    k_cui_component_category_cancel_queued_join,
    &cui_component_create<c_cancel_queued_join_component>,
    &cui_component_clone<c_cancel_queued_join_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_cancel_queued_join_component::c_cancel_queued_join_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_cancel_queued_join_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance()),
    m_confirmation_dialog()
{
}

c_cancel_queued_join_component::c_cancel_queued_join_component(c_cancel_queued_join_component const & other) :
    c_event_handler_component(other),
    m_confirmation_dialog(other.m_confirmation_dialog)
{
}

/* ---------- private code */

void c_cancel_queued_join_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    s_cui_dialog_result dialog_result;
    if (m_confirmation_dialog.get_result(&dialog_result) && dialog_result.selection_index == 0)
    {
        network_active_roster_outgoing_join_request_cancel();
    }
    else if (!outgoing_join_in_progress())
    {
        m_confirmation_dialog.destroy();
    }
}

void c_cancel_queued_join_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    if (get_mode() == _cui_component_mode_running &&
        outgoing_join_in_progress() &&
        input_event != NULL)
    {
        e_controller_index controller_index = input_event->get_controller_index();
        cui_dialog_reference_create(
            &m_confirmation_dialog,
            update_context,
            controller_index,
            k_string_id_confirm_queued_join_cancellation);
    }
}

bool outgoing_join_in_progress(void)
{
    s_network_active_roster_outgoing_join_session_data session_data;
    e_network_active_roster_outgoing_join_update_type update_type;
    return network_active_roster_outgoing_join_in_progress(&session_data, &update_type);
}
