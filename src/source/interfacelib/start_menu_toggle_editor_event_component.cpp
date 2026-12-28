/* ---------- headers */

#include "interfacelib\start_menu_toggle_editor_event_component.h"

#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\player_mapping.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario_map_variant_action.h"

/* ---------- constants */

enum
{
    k_start_menu_toggle_editor_event_component_type_name = 0x0010014E,
    k_start_menu_toggle_editor_event_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_start_menu_toggle_editor_event_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_start_menu_toggle_editor_event_component_type_name,
    k_start_menu_toggle_editor_event_component_category,
    &cui_component_create<c_start_menu_toggle_editor_event_component>,
    &cui_component_clone<c_start_menu_toggle_editor_event_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_start_menu_toggle_editor_event_component::c_start_menu_toggle_editor_event_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_start_menu_toggle_editor_event_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance())
{
}

c_start_menu_toggle_editor_event_component::c_start_menu_toggle_editor_event_component(
    c_start_menu_toggle_editor_event_component const & other) :
    c_event_handler_component(other)
{
}

/* ---------- private code */

void c_start_menu_toggle_editor_event_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    if (input_event != NULL && VALID_CONTROLLER(input_event->get_controller_index()))
    {
        c_sandbox_action sandbox_action;
        long player_index = player_mapping_get_player_by_input_controller(input_event->get_controller_index());
        if (player_index != NONE)
        {
            bool in_edit_mode = game_engine_sandbox_is_player_in_edit_mode(player_index);
            sandbox_action.construct_switch_player_mode(player_index, !in_edit_mode);
            sandbox_action.execute();
        }
    }
}
