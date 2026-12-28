/* ---------- headers */

#include "interfacelib\interrupt_game_start_countdown_component.h"

#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_interrupt_game_start_countdown_component_type_name = 0x0010009C,
    k_interrupt_game_start_countdown_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_interrupt_game_start_countdown_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_interrupt_game_start_countdown_component_type_name,
    k_interrupt_game_start_countdown_component_category,
    &cui_component_create<c_interrupt_game_start_countdown_component>,
    &cui_component_clone<c_interrupt_game_start_countdown_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_interrupt_game_start_countdown_component::c_interrupt_game_start_countdown_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_interrupt_game_start_countdown_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance())
{
}

c_interrupt_game_start_countdown_component::c_interrupt_game_start_countdown_component(
    c_interrupt_game_start_countdown_component const & other) :
    c_event_handler_component(other)
{
}

/* ---------- private code */

void c_interrupt_game_start_countdown_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    if (input_event != NULL && user_interface_squad_in_or_after_countdown())
    {
        user_interface_squad_stop_countdown_timer(input_event->get_controller_index(), -1);
    }
}
