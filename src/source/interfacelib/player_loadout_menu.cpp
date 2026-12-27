/* ---------- headers */

#include "interfacelib\player_loadout_menu.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_loadout_utilities.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_string_id_elite_theme = 0x2004F,
    k_string_id_loadout_screen = 0x20647,
    k_string_id_loadout_screen_splitscreen = 0x20648,
};

/* ---------- definitions */

/* ---------- prototypes */

long get_theme_name(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

bool c_player_loadout_menu::is_showing_loadout_menu(e_controller_index controller_index)
{
    bool result = false;
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        e_window_index window_index = user_interface_get_window_for_controller(controller_index);
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        result = screen_manager->category_active(window_index, static_cast<e_cui_screen_category>(6)) ||
            screen_manager->category_closing(window_index, static_cast<e_cui_screen_category>(6));
    }
    return result;
}

bool c_player_loadout_menu::show_loadout_menu(e_controller_index controller_index)
{
    c_cui_screen_manager * screen_manager = cui_screen_manager_get();
    bool result = false;
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        e_window_index window_index = user_interface_get_window_for_controller(controller_index);
        c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> current_categories =
            screen_manager->get_active_category_flags(window_index);
        c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> global_categories =
            screen_manager->get_active_category_flags(static_cast<e_window_index>(4));
        c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> ignored_categories;
        ignored_categories.clear();
        ignored_categories.set(static_cast<e_cui_screen_category>(14), true);
        ignored_categories.set(static_cast<e_cui_screen_category>(8), true);
        ignored_categories.set(static_cast<e_cui_screen_category>(4), true);
        if ((current_categories & ~ignored_categories).count_set() == 0 && global_categories.count_set() == 0)
        {
            c_cui_screen_widget * screen_widget;
            long screen_name = user_interface_get_local_user_window_count() > 1
                ? k_string_id_loadout_screen_splitscreen
                : k_string_id_loadout_screen;
            long theme_name = get_theme_name(controller_index);
            screen_widget = screen_manager->load_and_insert_by_name(window_index, screen_name, theme_name, 1);
            if (screen_widget != NULL)
            {
                long player_index = player_mapping_get_player_by_input_controller(controller_index);
                if (player_index != NONE)
                {
                    player_datum * player = player_get(player_index);
                    player->last_loadout_palette_type = player->loadout_palette_type;
                }
                c_cui_update_context update_context(screen_manager->get_milliseconds(), screen_manager, screen_widget);
                screen_widget->set_controller_index_input(controller_index, true);
                screen_widget->pre_update(&update_context);
                screen_widget->update(&update_context);
                screen_widget->initialize(&update_context);
                screen_widget->transition_in();
                result = true;
            }
            else
            {
                generate_event(_event_error, "player_loadout_menu: failed to load screen %s", string_id_get_string_const(screen_name));
            }
        }
    }
    return result;
}

void c_player_loadout_menu::hide_loadout_menu(e_controller_index controller_index)
{
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        e_window_index window_index = user_interface_get_window_for_controller(controller_index);
        cui_screen_manager_get()->close_in_category(window_index, static_cast<e_cui_screen_category>(6));
    }
}

bool c_player_loadout_menu::handle_controller_input(c_controller_input_message const * message)
{
    s_game_input_state * input_state;
    bool handled = false;
    if (game_in_progress() && !game_is_playback() && game_engine_in_round())
    {
        input_abstraction_get_input_state(message->get_controller(), &input_state);
        e_gamepad_button button = reinterpret_cast<e_gamepad_button const *>(input_state->m_data_100)[_button_action_35];
        if (message->button_pressed(button))
        {
            long player_index = player_mapping_get_player_by_input_controller(message->get_controller());
            if (player_index != NONE)
            {
                player_datum * player = player_get(player_index);
                bool is_dead = (player->unit_index == NONE);
                bool loadouts_enabled = game_engine_get_loadouts_enabled_for_player(player_index);
                e_window_index window_index = user_interface_get_window_for_controller(message->get_controller());
                bool loadout_menu_active = cui_screen_manager_get()->category_active(window_index, static_cast<e_cui_screen_category>(6));
                if (is_dead && loadouts_enabled && !loadout_menu_active)
                {
                    handled = show_loadout_menu(message->get_controller());
                }
            }
        }
    }
    return handled;
}

long get_theme_name(e_controller_index controller_index)
{
    long theme_name = k_cui_default_theme;
    long player_index = player_mapping_get_player_by_input_controller(controller_index);
    if (player_index != NONE)
    {
        e_player_character_type character_type = player_get_character_type(player_index);
        if (player_character_type_is_elite(character_type))
        {
            theme_name = k_string_id_elite_theme;
        }
    }
    return theme_name;
}

/* ---------- private code */
