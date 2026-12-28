/* ---------- headers */

#include "interfacelib\enter_lobby_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\game_preferences.h"
#include "omaha\main\main.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_enter_lobby_component_type_name = 0x00100048,
    k_enter_lobby_component_category = 9,
    k_enter_lobby_lobby_name_property_id = 0x000E03C0,
    k_enter_lobby_leave_party_dialog_name = 0x00060069,

    k_lobby_name_main_menu = 0x00020081,
    k_lobby_name_campaign = 0x00020083,
    k_lobby_name_survival = 0x00020084,
    k_lobby_name_map_editor = 0x00020087,
    k_lobby_name_custom_games = 0x00000329,
    k_lobby_name_matchmaking = 0x00020082,
    k_lobby_name_theater = 0x00020088,

    k_title_menu_item_main_menu = 1,
    k_main_menu_item_campaign = 0,
    k_main_menu_item_matchmaking = 1,
    k_main_menu_item_survival = 2,
    k_main_menu_item_custom_games = 3,
    k_main_menu_item_map_editor = 4,
    k_main_menu_item_theater = 5,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_string_id_property_enum_table::s_entry const g_lobby_name_enum_entries[] =
{
    { k_lobby_name_main_menu },
    { k_lobby_name_campaign },
    { k_lobby_name_survival },
    { k_lobby_name_map_editor },
    { k_lobby_name_custom_games },
    { k_lobby_name_matchmaking },
    { k_lobby_name_theater },
};

static c_cui_string_id_property_enum_table g_lobby_name_enum_table(
    g_lobby_name_enum_entries,
    sizeof(g_lobby_name_enum_entries) / sizeof(g_lobby_name_enum_entries[0]));

static s_cui_object_property_table_entry g_enter_lobby_component_properties[] =
{
    {
        {
            k_enter_lobby_lobby_name_property_id,
            _cui_property_type_string_id,
            3,
            &g_lobby_name_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_enter_lobby_component,
            c_cui_string_id,
            &c_enter_lobby_component::get_lobby_name>,
        cui_set_scalar_property_by_value<
            c_enter_lobby_component,
            c_cui_string_id,
            &c_enter_lobby_component::set_lobby_name>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_enter_lobby_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_enter_lobby_component_type_name,
    k_enter_lobby_component_category,
    &cui_component_create<c_enter_lobby_component>,
    &cui_component_clone<c_enter_lobby_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_enter_lobby_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_enter_lobby_component_properties,
    sizeof(g_enter_lobby_component_properties) / sizeof(g_enter_lobby_component_properties[0]));

/* ---------- public code */

c_enter_lobby_component::c_enter_lobby_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_enter_lobby_component>::get(),
        c_cui_class_property_table<c_enter_lobby_component>::get_instance()),
    m_dialog_reference()
{
}

c_enter_lobby_component::c_enter_lobby_component(c_enter_lobby_component const & other) :
    c_event_handler_component(other),
    m_lobby_name(other.m_lobby_name),
    m_dialog_reference(other.m_dialog_reference)
{
}

c_cui_string_id c_enter_lobby_component::get_lobby_name(void) const
{
    return c_cui_string_id(m_lobby_name);
}

void c_enter_lobby_component::set_lobby_name(c_cui_string_id lobby_name)
{
    m_lobby_name = lobby_name;
}

/* ---------- private code */

void c_enter_lobby_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    s_cui_dialog_result dialog_result;
    if (m_dialog_reference.get_result(&dialog_result))
    {
        if (dialog_result.selection_index == 0)
        {
            enter_lobby();
        }
        else
        {
            user_interface_leave_sessions(
                _user_interface_session_leave_to_pre_game_lobby,
                _user_interface_session_leaving_backing_out_of_pre_game);
        }
    }
}

void c_enter_lobby_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        if (user_interface_squad_get_machine_count() > 1 &&
            user_interface_squad_get_ui_game_mode() != _gui_game_mode_campaign)
        {
            c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
            if (input_event != 0)
            {
                cui_dialog_reference_create(
                    &m_dialog_reference,
                    update_context,
                    input_event->get_controller_index(),
                    k_enter_lobby_leave_party_dialog_name);
            }
            else
            {
                generate_event(_event_error, "cui:enter_lobby_component: invalid input event");
            }
        }
        else
        {
            enter_lobby();
        }
    }
}

void c_enter_lobby_component::enter_lobby(void)
{
    e_gui_game_mode gui_game_mode = k_gui_game_mode_none;
    long title_item = -1;
    long main_item = -1;

    switch (m_lobby_name)
    {
    case k_lobby_name_main_menu:
        gui_game_mode = _gui_game_mode_campaign;
        title_item = k_title_menu_item_main_menu;
        break;
    case k_lobby_name_campaign:
        gui_game_mode = _gui_game_mode_campaign_lobby;
        main_item = k_main_menu_item_campaign;
        break;
    case k_lobby_name_survival:
        gui_game_mode = _gui_game_mode_survival_lobby;
        main_item = k_main_menu_item_survival;
        break;
    case k_lobby_name_map_editor:
        gui_game_mode = _gui_game_mode_map_editor_lobby;
        main_item = k_main_menu_item_map_editor;
        break;
    case k_lobby_name_custom_games:
        gui_game_mode = _gui_game_mode_custom_games_lobby;
        main_item = k_main_menu_item_custom_games;
        break;
    case k_lobby_name_matchmaking:
        gui_game_mode = _gui_game_mode_matchmaking_lobby;
        main_item = k_main_menu_item_matchmaking;
        break;
    case k_lobby_name_theater:
        gui_game_mode = _gui_game_mode_theater_lobby;
        main_item = k_main_menu_item_theater;
        break;
    }

    if (gui_game_mode != k_gui_game_mode_none)
    {
        user_interface_networking_enter_pregame_location(gui_game_mode);
        if (gui_game_mode != _gui_game_mode_campaign)
        {
            global_preferences_set_last_main_menu_item(main_item);
        }
        else
        {
            global_preferences_set_last_title_menu_item(title_item);
        }
    }
    else
    {
        generate_event(_event_error, "cui:enter_lobby_component: invalid lobby name \"%s\"", string_id_get_string_const(m_lobby_name));
    }
}
