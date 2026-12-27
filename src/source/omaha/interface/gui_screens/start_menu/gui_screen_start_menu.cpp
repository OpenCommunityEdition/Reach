/* ---------- headers */

#include "omaha\interface\gui_screens\start_menu\gui_screen_start_menu.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\players.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\simulation\simulation.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    _string_id_gui_start_menu = 0x00020090,
};

#ifndef STRING_ID
#define STRING_ID(group, name) _string_id_##group##_##name
#endif

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_start_menu_screen_widget::handle_global_start_button_press(c_controller_input_message const * message)
{
    bool handled = false;
    if (message->get_event_type() == _event_type_button_press && message->get_component() == _controller_component_button_start)
    {
        c_controller_interface const * controller = controller_get(message->get_controller());
        if (simulation_starting_up())
        {
            generate_event(_event_status, "ui:start_menu: Can't show start menu -- simulation starting up.");
        }
        else if (!controller->in_use() || controller->get_output_user_index() == NONE)
        {
            generate_event(_event_error, "ui:start_menu: controller not in use.");
        }
        else
        {
            c_controller_interface const * controller = controller_get(message->get_controller());
            s_player_identifier target_player_id;
            controller->get_player_identifier(&target_player_id);
            unsigned __int64 target_player_xuid = controller->get_player_xuid();
            handled = load_start_menu(message->get_controller(), &target_player_id, &target_player_xuid, NULL, NULL, 0);
        }
    }
    return handled;
}

bool c_start_menu_screen_widget::load_start_menu(
    e_controller_index controller_index,
    s_player_identifier const * target_player_identifier,
    unsigned __int64 const * target_player_xuid,
    s_service_record const * service_record,
    s_start_menu_breadcrumb const * initial_breadcrumbs,
    long initial_breadcrumb_count)
{
    return load_start_menu_internal(
        controller_index,
        target_player_identifier,
        target_player_xuid,
        service_record,
        initial_breadcrumbs,
        initial_breadcrumb_count,
        false,
        true);
}

void c_start_menu_screen_widget::close_start_menu(void)
{
    c_cui_screen_manager * screen_manager = cui_screen_manager_get();
    screen_manager->close_all_in_category(_cui_screen_category_start_menu);
}

/* ---------- private code */

bool c_start_menu_screen_widget::load_start_menu_internal(
    e_controller_index controller_index,
    s_player_identifier const * target_player_identifier,
    unsigned __int64 const * target_player_xuid,
    s_service_record const * service_record,
    s_start_menu_breadcrumb const * initial_breadcrumbs,
    long initial_breadcrumb_count,
    bool load_even_if_already_present,
    bool show_transition)
{
    bool handled = false;
    if (!get_alpha_is_locked_down())
    {
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        c_cui_screen_widget * start_menu_screen = screen_manager->get_active_in_category(_console_window, _cui_screen_category_start_menu);
        bool current_users_start_menu_already_active = start_menu_screen != NULL && start_menu_screen->get_controller_index() == controller_index;
        if (!current_users_start_menu_already_active || load_even_if_already_present)
        {
            if (start_menu_screen != NULL)
            {
                start_menu_screen->close();
                start_menu_screen = NULL;
            }
            start_menu_screen = screen_manager->load_and_add_by_name(_console_window, STRING_ID(gui, start_menu), k_cui_default_theme);
            if (start_menu_screen != NULL)
            {
                c_cui_update_context update_context(screen_manager->get_milliseconds(), screen_manager, start_menu_screen);
                screen_manager->close_all_in_category(_cui_screen_category_pause_overlay);
                start_menu_screen->set_controller_index_input(controller_index, true);
                start_menu_screen->pre_update(&update_context);
                start_menu_screen->update(&update_context);
                start_menu_screen->initialize(&update_context);
                start_menu_screen->transition_in();
            }
            handled = true;
        }
    }
    return handled;
}
