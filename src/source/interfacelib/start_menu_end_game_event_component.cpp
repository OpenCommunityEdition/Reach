/* ---------- headers */

#include "interfacelib\start_menu_end_game_event_component.h"

#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\main\game_preferences.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

enum
{
    k_start_menu_end_game_event_component_type_name = 0x00100144,
    k_start_menu_end_game_event_component_category = 13,
    k_start_menu_end_game_dialog_name = 0x00060018,
    k_start_menu_end_sandbox_dialog_name = 0x00060021,
    k_start_menu_campaign_quit_screen_name = 0x000200B7,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_start_menu_end_game_event_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_start_menu_end_game_event_component_type_name,
    k_start_menu_end_game_event_component_category,
    &cui_component_create<c_start_menu_end_game_event_component>,
    &cui_component_clone<c_start_menu_end_game_event_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_start_menu_end_game_event_component::c_start_menu_end_game_event_component(void) :
    c_dialog_event_handler_component(
        k_start_menu_end_game_dialog_name,
        c_cui_class_component_description<c_start_menu_end_game_event_component>::get(),
        c_cui_class_property_table<c_dialog_event_handler_component>::get_instance())
{
    bool is_sandbox = (game_engine_get_type() == _game_engine_type_sandbox);
    if (is_sandbox)
    {
        set_dialog_name(k_start_menu_end_sandbox_dialog_name);
    }
}

c_start_menu_end_game_event_component::c_start_menu_end_game_event_component(c_start_menu_end_game_event_component const & other) :
    c_dialog_event_handler_component(other)
{
}

/* ---------- private code */

void c_start_menu_end_game_event_component::do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result)
{
    if (get_mode() == _cui_component_mode_running && dialog_result->selection_index == 0)
    {
        if (game_is_campaign() && !game_is_or_was_cooperative())
        {
            c_cui_screen_manager * screen_manager = cui_screen_manager_get();
            c_cui_screen_widget * screen = screen_manager->load_and_add_by_name(
                _window_overlay,
                k_start_menu_campaign_quit_screen_name,
                k_cui_default_theme);
            if (screen != NULL)
            {
                c_cui_update_context context(screen_manager->get_milliseconds(), screen_manager, screen);
                screen->set_controller_index_input(k_any_controller, true);
                screen->pre_update(&context);
                screen->update(&context);
                screen->initialize(&context);
                screen->transition_in();
            }
            window_manager_get()->set_fade_out_and_quit_campaign(true);
        }
        else
        {
            if (user_interface_squad_get_ui_game_mode() == _gui_game_setup_mode_mapeditor)
            {
                s_owned_content_item owned_content_item;
                global_preferences_get_multiplayer_map_variant_owned_content_item(&owned_content_item);
                global_preferences_set_mapeditor_map_variant(game_engine_get_runtime_map_variant(), owned_content_item);
            }
            user_interface_squad_end_game();
        }
    }
}
