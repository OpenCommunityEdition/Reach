/* ---------- headers */

#include "interfacelib\delete_saved_game_component.h"

#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_game_files.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_delete_saved_game_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    0x00100039,
    9,
    &cui_component_create<c_delete_saved_game_component>,
    &cui_component_clone<c_delete_saved_game_component>,
    &cui_component_destroy
};

/* ---------- public code */

c_delete_saved_game_component::c_delete_saved_game_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_delete_saved_game_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance())
{
}

c_delete_saved_game_component::c_delete_saved_game_component(c_delete_saved_game_component const & other) :
    c_event_handler_component(other)
{
}

/* ---------- private code */

void c_delete_saved_game_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running &&
        user_interface_squad_get_ui_game_mode() == _gui_game_mode_campaign_lobby &&
        user_interface_squad_get_player_count() == 1)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != 0)
        {
            e_controller_index controller_index = input_event->get_controller_index();
            if (VALID_CONTROLLER(controller_index))
            {
                saved_game_files_delete_campaign_save(controller_index);
                user_interface_set_reload_from_persistent_storage(k_no_controller);
            }
        }
    }
}
