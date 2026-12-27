/* ---------- headers */

#include "interfacelib\film_control_pad_eject_event_handler_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

enum
{
    k_cui_component_type_film_control_pad_eject_event_handler = 0x0010006B,
    k_cui_component_category_event_handler = 13,
    k_string_id_film_control_pad_eject_dialog_name = 0x0006001B,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_film_control_pad_eject_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_cui_component_type_film_control_pad_eject_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_film_control_pad_eject_event_handler_component>,
    &cui_component_clone<c_film_control_pad_eject_event_handler_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_film_control_pad_eject_event_handler_component::c_film_control_pad_eject_event_handler_component(void) :
    c_dialog_event_handler_component(
        k_string_id_film_control_pad_eject_dialog_name,
        c_cui_class_component_description<c_film_control_pad_eject_event_handler_component>::get(),
        c_cui_class_property_table<c_dialog_event_handler_component>::get_instance())
{
}

c_film_control_pad_eject_event_handler_component::c_film_control_pad_eject_event_handler_component(
    c_film_control_pad_eject_event_handler_component const & other) :
    c_dialog_event_handler_component(other)
{
}

/* ---------- private code */

void c_film_control_pad_eject_event_handler_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
    if (dialog_result->selection_index == 0)
    {
        saved_film_manager_request_end_film();
    }
}
