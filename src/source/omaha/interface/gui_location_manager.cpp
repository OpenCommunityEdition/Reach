/* ---------- headers */

#include "omaha\interface\gui_location_manager.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_load.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\main\main.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\online\online_files.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\tag_files\string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\gui_location_manager.cpp"

/* ---------- constants */

long const k_location_change_throttle_threshold = 30;

enum
{
    k_string_id_bottom_most = 0x0002000D,
    k_string_id_main_menu = 0x0002008F,
    k_string_id_pregame_lobby_campaign = 0x000200B8,
    k_string_id_pregame_lobby_matchmaking = 0x000200B9,
    k_string_id_pregame_lobby_custom = 0x000200BA,
    k_string_id_pregame_lobby_multiplayer = 0x000200BB,
    k_string_id_pregame_lobby_forge = 0x000200BC,
    k_string_id_pregame_lobby_theater = 0x000200BD,
    k_string_id_pregame_lobby_firefight = 0x000200BE,
    k_string_id_postgame_lobby = 0x000200C1,
    k_string_id_matchmaking_searching = 0x000200D3,
    k_string_id_matchmaking_match_found = 0x000200D4,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

static c_gui_location_manager g_gui_location_manager;

/* ---------- public code */

c_gui_location_manager * location_manager_get(void)
{
    return &g_gui_location_manager;
}

void location_manager_start(void)
{
    location_manager_get()->set_running(true);
}

void location_manager_stop(void)
{
    location_manager_get()->set_running(false);
}

c_gui_location_manager::c_gui_location_manager(void) :
    m_running(true),
    m_squad_state(_location_mode_unset),
    m_show_postgame_stats_upon_lobby_entrance(false),
    m_last_update_milliseconds(0xFFFFFFFFUL),
    m_frames_since_location_change(k_location_change_throttle_threshold)
{
}

void c_gui_location_manager::update(void)
{
    if (m_running)
    {
        e_gui_location current_networking_location = user_interface_networking_get_current_location();

        update_change_location();

        if (current_networking_location != _gui_location_none && !user_interface_networking_get_start_game_when_ready())
        {
            e_gui_location current_ui_location = get_current_ui_location();
            c_cui_screen_widget * location_cui_screen = get_location_cui_screen();

            if (m_squad_state == _location_mode_unset || current_networking_location != _gui_location_main_menu)
            {
                m_squad_state = user_interface_squad_exists() ? _location_mode_normal : _location_mode_editor_or_game_start;
            }

            c_network_session * session = 0;
            bool in_session = false;
            if (network_life_cycle_in_interactive_session(&session) != k_life_cycle_session_type_none)
            {
                in_session = true;
            }

            if (game_in_progress() &&
                game_is_ui_shell() &&
                current_networking_location == _gui_location_in_game &&
                !network_life_cycle_map_load_pending() &&
                !network_life_cycle_game_ending() &&
                (!in_session || session->is_host()))
            {
                generate_event(_event_warning, "ui:location_manager: Resetting network location.  If you got here and didn't just issue a console command, this is a bug.");
                network_life_cycle_end();
            }
            else if (current_ui_location != current_networking_location)
            {
                bool suppress_location_change = false;
                if (current_networking_location == _gui_location_main_menu &&
                    current_ui_location == _gui_location_in_game &&
                    m_squad_state == _location_mode_editor_or_game_start)
                {
                    suppress_location_change = true;
                }
                else if (user_interface_squad_in_matchmaking())
                {
                    s_life_cycle_matchmaking_progress matchmaking_progress;
                    user_interface_matchmaking_get_matchmaking_progress(&matchmaking_progress);
                    suppress_location_change = matchmaking_progress.progress_type == _life_cycle_matchmaking_progress_none;
                }

                if (!suppress_location_change)
                {
                    if (!game_is_ui_shell() && (current_ui_location == _gui_location_in_game || current_networking_location == _gui_location_pregame_lobby))
                    {
                        main_menu_launch();
                        m_show_postgame_stats_upon_lobby_entrance = true;
                    }
                    else
                    {
                        begin_enter_location(current_ui_location, current_networking_location);
                        change_location(current_networking_location, get_location_screen_name(current_networking_location));
                    }
                }
            }
            else if (current_ui_location == _gui_location_pregame_lobby)
            {
                e_gui_game_mode game_mode = user_interface_squad_get_ui_game_mode();
                if (game_mode != k_gui_game_mode_none)
                {
                    assert_tag_debug_untracked_jul_11_2011(167, location_cui_screen && location_cui_screen->get_gui_location() == _gui_location_pregame_lobby);

                    if (location_cui_screen != 0 && get_pregame_lobby_gui_game_mode(location_cui_screen->get_screen_name()) != game_mode)
                    {
                        change_location(current_ui_location, get_pregame_lobby_name(game_mode));
                    }
                }
            }
        }
    }
}

void c_gui_location_manager::set_running(bool running)
{
    m_running = running;
}

e_gui_location c_gui_location_manager::get_current_ui_location(void)
{
    e_gui_location location = _gui_location_none;
    if (game_in_progress() && !game_is_ui_shell())
    {
        location = _gui_location_in_game;
    }
    else
    {
        c_cui_screen_widget * screen_widget = get_location_cui_screen();
        if (screen_widget != 0)
        {
            location = screen_widget->get_gui_location();
        }
    }
    return location;
}

long c_gui_location_manager::get_location_screen_name(e_gui_location new_location)
{
    long location_name = k_string_id_invalid;
    switch (new_location)
    {
    case _gui_location_main_menu:
        location_name = k_string_id_main_menu;
        break;

    case _gui_location_pregame_lobby:
        location_name = get_pregame_lobby_name(user_interface_squad_get_ui_game_mode());
        break;

    case _gui_location_in_game:
        break;

    case _gui_location_matchmaking_searching:
        location_name = k_string_id_matchmaking_searching;
        break;

    case _gui_location_matchmaking_configuring_match:
        location_name = k_string_id_matchmaking_match_found;
        break;

    case _gui_location_postgame_lobby:
        location_name = k_string_id_postgame_lobby;
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(251, "unreachable");
        break;
    }
    return location_name;
}

long c_gui_location_manager::get_pregame_lobby_name(e_gui_game_mode game_mode)
{
    long lobby_name = k_string_id_invalid;
    switch (game_mode)
    {
    case _gui_game_mode_campaign:
        lobby_name = k_string_id_pregame_lobby_campaign;
        break;

    case _gui_game_mode_matchmaking:
        lobby_name = k_string_id_pregame_lobby_matchmaking;
        break;

    case _gui_game_mode_custom_game_6:
        lobby_name = k_string_id_pregame_lobby_custom;
        break;

    case _gui_game_mode_forge:
        lobby_name = k_string_id_pregame_lobby_forge;
        break;

    case _gui_game_mode_multiplayer:
        lobby_name = k_string_id_pregame_lobby_multiplayer;
        break;

    case _gui_game_mode_theater:
        lobby_name = k_string_id_pregame_lobby_theater;
        break;

    case _gui_game_mode_firefight:
        lobby_name = k_string_id_pregame_lobby_firefight;
        break;

    case k_gui_game_mode_none:
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(273, "unreachable");
        break;
    }
    return lobby_name;
}

e_gui_game_mode c_gui_location_manager::get_pregame_lobby_gui_game_mode(long screen_name)
{
    e_gui_game_mode game_mode = k_gui_game_mode_none;
    switch (screen_name)
    {
    case k_string_id_pregame_lobby_campaign:
        game_mode = _gui_game_mode_campaign;
        break;

    case k_string_id_pregame_lobby_matchmaking:
        game_mode = _gui_game_mode_matchmaking;
        break;

    case k_string_id_pregame_lobby_custom:
        game_mode = _gui_game_mode_custom_game_6;
        break;

    case k_string_id_pregame_lobby_forge:
        game_mode = _gui_game_mode_forge;
        break;

    case k_string_id_pregame_lobby_multiplayer:
        game_mode = _gui_game_mode_multiplayer;
        break;

    case k_string_id_pregame_lobby_theater:
        game_mode = _gui_game_mode_theater;
        break;

    case k_string_id_pregame_lobby_firefight:
        game_mode = _gui_game_mode_firefight;
        break;
    }
    return game_mode;
}

void c_gui_location_manager::change_location(e_gui_location new_location, long new_screen_name)
{
    if (can_change_location())
    {
        e_screen_transition_type screen_transition_type = _screen_transition_type_normal;
        m_frames_since_location_change = 0;

        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        c_cui_screen_widget * screen = screen_manager->get_topmost(_console_window);
        while (screen != 0)
        {
            if (screen->get_gui_location() != _gui_location_none || screen->get_close_on_location_change())
            {
                screen->close();
            }
            screen = cui_static_cast<c_cui_screen_widget *>(screen->get_prev_sibling());
        }

        if (new_screen_name != k_string_id_invalid)
        {
            c_cui_screen_manager * screen_manager = cui_screen_manager_get();
            long resolution_name = cui_get_window_resolution_name(_console_window);
            c_cui_screen_widget * screen = cui_load_screen_by_name(new_screen_name, resolution_name, k_cui_default_theme);
            if (screen != 0)
            {
                if (!screen_manager->insert(_console_window, 0, screen))
                {
                    cui_component_description_destroy_component(screen);
                    generate_event(_event_error, "ui:location_manager: too many cui screens; could not add screen %s", string_id_get_string_const(new_screen_name));
                }
                else
                {
                    c_cui_update_context update_context(screen_manager->get_milliseconds(), screen_manager, screen);
                    screen->set_controller_index_input(k_any_controller, true);
                    screen->set_gui_location(new_location);
                    screen->pre_update(&update_context);
                    screen->update(&update_context);
                    screen->initialize(&update_context);
                    screen->transition_in();
                }
            }
            else
            {
                c_load_screen_message * load_screen_message = new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 358, _ui_allocation_marker) c_load_screen_message(
                    new_screen_name,
                    k_any_controller,
                    _console_window,
                    k_string_id_bottom_most);
                if (load_screen_message != 0)
                {
                    user_interface_messaging_post(load_screen_message);
                    load_screen_message->set_transition_type(screen_transition_type);
                }
            }
        }
    }
}

void c_gui_location_manager::update_change_location(void)
{
    unsigned long current_ui_time = user_interface_milliseconds();
    if (m_last_update_milliseconds != current_ui_time)
    {
        if (m_frames_since_location_change < k_location_change_throttle_threshold)
        {
            m_frames_since_location_change++;
        }
    }
    m_last_update_milliseconds = current_ui_time;
}

bool c_gui_location_manager::can_change_location(void) const
{
    bool change = false;
    if (m_frames_since_location_change >= k_location_change_throttle_threshold)
    {
        change = true;
    }
    return change;
}

void c_gui_location_manager::begin_enter_location(e_gui_location old_location, e_gui_location new_location)
{
    switch (new_location)
    {
    case _gui_location_main_menu:
    case _gui_location_pregame_lobby:
        online_files_start();
        break;

    case _gui_location_matchmaking_searching:
    case _gui_location_matchmaking_configuring_match:
    case _gui_location_in_game:
    case _gui_location_postgame_lobby:
        online_files_stop();
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(423, "unreachable");
        break;
    }
}

c_cui_screen_widget * c_gui_location_manager::get_location_cui_screen(void)
{
    c_cui_screen_manager * screen_manager = cui_screen_manager_get();
    c_cui_screen_widget * screen = screen_manager->get_topmost(_console_window);
    while (screen != 0 && (screen->is_closing() || screen->get_gui_location() == _gui_location_none))
    {
        screen = cui_static_cast<c_cui_screen_widget *>(screen->get_prev_sibling());
    }
    return screen;
}

/* ---------- private code */
