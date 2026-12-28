/* ---------- headers */

#include "interfacelib\start_menu_leave_game_event_component.h"

#include "interfacelib\game_variant_component.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\game_preferences.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

enum
{
    k_start_menu_leave_game_event_component_type_name = 0x00100146,
    k_start_menu_leave_game_event_component_category = 13,

    k_property_dialog_name = 0x000E01DF,

    k_string_id_leave_game_dialog = 0x00060014,
    k_string_id_leave_forge_dialog = 0x00060020,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_start_menu_leave_game_event_component_properties[] =
{
    {
        { k_property_dialog_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dialog_event_handler_component, c_cui_string_id, &c_dialog_event_handler_component::get_dialog_name>,
        cui_set_scalar_property_by_value<c_dialog_event_handler_component, c_cui_string_id, &c_dialog_event_handler_component::set_dialog_name>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_start_menu_leave_game_event_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_start_menu_leave_game_event_component_type_name,
    k_start_menu_leave_game_event_component_category,
    &cui_component_create<c_start_menu_leave_game_event_component>,
    &cui_component_clone<c_start_menu_leave_game_event_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_start_menu_leave_game_event_component>::g_instance(
    c_cui_class_property_table<c_dialog_event_handler_component>::get_instance(),
    g_start_menu_leave_game_event_component_properties,
    sizeof(g_start_menu_leave_game_event_component_properties) / sizeof(g_start_menu_leave_game_event_component_properties[0]));

/* ---------- public code */

c_start_menu_leave_game_event_component::c_start_menu_leave_game_event_component(void) :
    c_dialog_event_handler_component(
        k_string_id_leave_game_dialog,
        c_cui_class_component_description<c_start_menu_leave_game_event_component>::get(),
        c_cui_class_property_table<c_start_menu_leave_game_event_component>::get_instance())
{
    bool is_sandbox = (game_engine_get_type() == _game_engine_type_sandbox);
    if (is_sandbox)
    {
        set_dialog_name(k_string_id_leave_forge_dialog);
    }
}

c_start_menu_leave_game_event_component::c_start_menu_leave_game_event_component(
    c_start_menu_leave_game_event_component const & other) :
    c_dialog_event_handler_component(other)
{
}

/* ---------- private code */

void c_start_menu_leave_game_event_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
    if (get_mode() == _cui_component_mode_running && dialog_result->selection_index == 0)
    {
        if (user_interface_squad_get_ui_game_mode() == _gui_game_mode_map_editor_lobby)
        {
            global_preferences_set_mapeditor_map_variant(
                game_engine_get_runtime_map_variant(),
                s_owned_content_item());
        }

        if (user_interface_squad_get_local_player_count() == 0)
        {
            main_menu_launch();
        }
        else
        {
            user_interface_leave_game();
        }
    }
}
