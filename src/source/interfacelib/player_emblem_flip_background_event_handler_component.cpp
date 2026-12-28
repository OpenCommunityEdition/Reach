/* ---------- headers */

#include "interfacelib\player_emblem_flip_background_event_handler_component.h"

#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_component_type_player_emblem_flip_background_event_handler = 0x001000F2,
    k_cui_component_category_event_handler = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

void player_emblem_toggle_flip_emblem_background(e_controller_index controller_index);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_player_emblem_flip_background_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_player_emblem_flip_background_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_player_emblem_flip_background_event_handler_component>,
    &cui_component_clone<c_player_emblem_flip_background_event_handler_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_player_emblem_flip_background_event_handler_component::c_player_emblem_flip_background_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_player_emblem_flip_background_event_handler_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance())
{
}

c_player_emblem_flip_background_event_handler_component::c_player_emblem_flip_background_event_handler_component(
    c_player_emblem_flip_background_event_handler_component const & other) :
    c_event_handler_component(other)
{
}

/* ---------- private code */

void c_player_emblem_flip_background_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        c_controller_interface * controller = input_event != 0 ? controller_get(input_event->get_controller_index()) : 0;
        if (controller != 0)
        {
            player_emblem_toggle_flip_emblem_background(controller->get_controller_index());
        }
    }
}

void player_emblem_toggle_flip_emblem_background(e_controller_index controller_index)
{
}
