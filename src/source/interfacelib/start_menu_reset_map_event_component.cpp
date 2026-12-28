/* ---------- headers */

#include "interfacelib\start_menu_reset_map_event_component.h"

#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\scenario\scenario_map_variant_action.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_start_menu_reset_map_dialog_name = 0x00060037,
    k_start_menu_reset_map_event_component_type_name = 0x0010014A,
    k_start_menu_reset_map_event_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_start_menu_reset_map_event_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_start_menu_reset_map_event_component_type_name,
    k_start_menu_reset_map_event_component_category,
    &cui_component_create<c_start_menu_reset_map_event_component>,
    &cui_component_clone<c_start_menu_reset_map_event_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_start_menu_reset_map_event_component::c_start_menu_reset_map_event_component(void) :
    c_dialog_event_handler_component(
        k_start_menu_reset_map_dialog_name,
        c_cui_class_component_description<c_start_menu_reset_map_event_component>::get(),
        c_cui_class_property_table<c_dialog_event_handler_component>::get_instance())
{
}

c_start_menu_reset_map_event_component::c_start_menu_reset_map_event_component(
    c_start_menu_reset_map_event_component const & other) :
    c_dialog_event_handler_component(other)
{
}

/* ---------- private code */

void c_start_menu_reset_map_event_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
    if (get_mode() == _cui_component_mode_running && dialog_result->selection_index == 0)
    {
        c_controller_interface * controller = controller_get(dialog_result->selection_event.get_controller_index());
        if (controller != 0)
        {
            long player_index = player_mapping_get_player_by_output_user(controller->get_output_user_index());
            if (player_index != NONE)
            {
                c_sandbox_action action;
                action.construct_start_new_round(player_index);
                action.execute();
            }
        }
    }
}
