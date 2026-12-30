/* ---------- headers */

#include "interfacelib\change_teams_list_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_control.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\main.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_cui_component_type_change_teams_list_data = 0x00100021,
    k_cui_component_category_data = 9,

    k_cui_property_driving_controller_index = 0x000E01F0,
    k_cui_property_team_switch_duration = 0x000E0629,
    k_cui_property_team_count = 0x000E0620,
    k_cui_property_team_string_id = 0x000E0628,
    k_cui_property_team_name = 0x000E0624,
    k_cui_property_team_index = 0x000E0622,
    k_cui_property_team_text_tint_color = 0x000E062A,
    k_cui_property_team_bitmap_tint_color = 0x000E061F,
    k_cui_property_is_player_switching_teams = 0x000E04F3,
    k_cui_property_player_team_index = 0x000E04F5,
    k_cui_property_player_selected_team_index = 0x000E04A3,
    k_cui_property_player_desired_team = 0x000E04A5,

    k_cui_property_flag_none_or_input = 1,
    k_cui_property_flag_read_only = 2,
    k_cui_property_flag_read_write = 3,

    k_string_id_empty_local = -1,
    k_string_id_team_red = 0x000201A4,
    k_string_id_team_blue = 0x000201A5,
    k_string_id_team_green = 0x000201A6,
    k_string_id_team_orange = 0x000201A7,
    k_string_id_team_purple = 0x000201A8,
    k_string_id_team_gold = 0x000201A9,
    k_string_id_team_brown = 0x000201AA,
    k_string_id_team_pink = 0x000201AB,
};

/* ---------- definitions */

/* ---------- prototypes */

c_game_variant const * current_variant_get(void);
e_map_id current_map_id_get(void);

/* ---------- globals */

static s_cui_object_property_table_entry g_change_teams_list_data_component_property_entries[] =
{
    {
        { k_cui_property_driving_controller_index, _cui_property_type_long, k_cui_property_flag_none_or_input, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_teams_list_data_component, t_controller_index_enum, &c_change_teams_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_change_teams_list_data_component, t_controller_index_enum, &c_change_teams_list_data_component::set_driving_controller_index>,
    },
    {
        { k_cui_property_team_switch_duration, _cui_property_type_long, k_cui_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_teams_list_data_component, long, &c_change_teams_list_data_component::get_team_switch_duration>,
        cui_set_scalar_property_by_value<c_change_teams_list_data_component, long, &c_change_teams_list_data_component::set_team_switch_duration>,
    },
    {
        { k_cui_property_team_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_teams_list_data_component, long, &c_change_teams_list_data_component::get_team_count>,
        NULL,
    },
    {
        { k_cui_property_team_string_id, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_change_teams_list_data_component, &c_change_teams_list_data_component::get_team_count>,
        cui_get_array_property_element_by_return_value<c_change_teams_list_data_component, c_cui_string_id, &c_change_teams_list_data_component::get_team_count, &c_change_teams_list_data_component::get_team_string_id>,
        NULL,
    },
    {
        { k_cui_property_team_name, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_change_teams_list_data_component, &c_change_teams_list_data_component::get_team_count>,
        cui_get_array_property_element_by_return_value<c_change_teams_list_data_component, wchar_t const *, &c_change_teams_list_data_component::get_team_count, &c_change_teams_list_data_component::get_team_name>,
        NULL,
    },
    {
        { k_cui_property_team_index, _cui_property_type_long, k_cui_property_flag_read_only, &g_team_index_multiplayer_enum_table },
        cui_object_component_get_property_element_count<c_change_teams_list_data_component, &c_change_teams_list_data_component::get_team_count>,
        cui_get_array_property_element_by_return_value<c_change_teams_list_data_component, t_multiplayer_team_enum, &c_change_teams_list_data_component::get_team_count, &c_change_teams_list_data_component::get_team_index>,
        NULL,
    },
    {
        { k_cui_property_team_text_tint_color, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_change_teams_list_data_component, &c_change_teams_list_data_component::get_team_count>,
        cui_get_array_property_element_by_out_pointer<c_change_teams_list_data_component, argb_color, &c_change_teams_list_data_component::get_team_count, &c_change_teams_list_data_component::get_team_text_tint_color>,
        NULL,
    },
    {
        { k_cui_property_team_bitmap_tint_color, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_change_teams_list_data_component, &c_change_teams_list_data_component::get_team_count>,
        cui_get_array_property_element_by_out_pointer<c_change_teams_list_data_component, argb_color, &c_change_teams_list_data_component::get_team_count, &c_change_teams_list_data_component::get_team_bitmap_tint_color>,
        NULL,
    },
    {
        { k_cui_property_is_player_switching_teams, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_teams_list_data_component, bool, &c_change_teams_list_data_component::is_player_switching_teams>,
        NULL,
    },
    {
        { k_cui_property_player_team_index, _cui_property_type_long, k_cui_property_flag_read_only, &g_team_index_multiplayer_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_teams_list_data_component, t_multiplayer_team_enum, &c_change_teams_list_data_component::get_player_team_index>,
        NULL,
    },
    {
        { k_cui_property_player_selected_team_index, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_teams_list_data_component, long, &c_change_teams_list_data_component::get_player_selected_team_index>,
        NULL,
    },
    {
        { k_cui_property_player_desired_team, _cui_property_type_long, k_cui_property_flag_read_write, &g_team_index_multiplayer_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_change_teams_list_data_component, t_multiplayer_team_enum, &c_change_teams_list_data_component::get_player_desired_team>,
        cui_set_scalar_property_by_value<c_change_teams_list_data_component, t_multiplayer_team_enum, &c_change_teams_list_data_component::set_player_desired_team>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_change_teams_list_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_change_teams_list_data,
    k_cui_component_category_data,
    cui_component_create<c_change_teams_list_data_component>,
    cui_component_clone<c_change_teams_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_change_teams_list_data_component>::g_instance(
    g_change_teams_list_data_component_property_entries,
    NUMBEROF(g_change_teams_list_data_component_property_entries));

/* ---------- public code */

c_game_variant const * current_variant_get(void)
{
    c_game_variant const * game_variant = NULL;
    if (user_interface_squad_get_ui_game_mode() == _gui_game_mode_custom_games_lobby
        || user_interface_squad_get_ui_game_mode() == _gui_game_mode_map_editor_lobby
        || user_interface_squad_get_ui_game_mode() == _gui_game_mode_theater_lobby)
    {
        game_variant = user_interface_squad_get_game_variant();
    }
    return game_variant;
}

e_map_id current_map_id_get(void)
{
    e_map_id map_id;
    {
        e_gui_game_mode ui_game_mode = user_interface_squad_get_ui_game_mode();
        map_id = _map_id_none;
    if (ui_game_mode == _gui_game_mode_custom_games_lobby
        || ui_game_mode == _gui_game_mode_map_editor_lobby
        || ui_game_mode == _gui_game_mode_campaign_lobby
        || ui_game_mode == _gui_game_mode_survival_lobby
        || ui_game_mode == _gui_game_mode_theater_lobby)
    {
        e_campaign_id campaign_id;
        e_map_id squad_map_id;
        if (user_interface_squad_get_map(&campaign_id, &squad_map_id))
        {
            map_id = squad_map_id;
        }
    }
    }
    return map_id;
}

c_change_teams_list_data_component::c_change_teams_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_change_teams_list_data_component>::get(),
        c_cui_class_property_table<c_change_teams_list_data_component>::get_instance()),
    m_driving_controller_index(k_no_controller),
    m_player_selected_team_index(-1),
    m_team_switch_request_manager(k_default_team_switch_duration),
    m_team_count(0)
{
    memset(m_teams, 0, sizeof(m_teams));
    m_player_team_index = _multiplayer_team_none;
}

void c_change_teams_list_data_component::set_player_desired_team(t_multiplayer_team_enum team)
{
    if (get_mode() == _cui_component_mode_running)
    {
        if (!VALID_CONTROLLER(m_driving_controller_index))
        {
            generate_event(_event_warning, "UI:change teams: no driving controller bound, can't change team");
        }
        if (VALID_CONTROLLER(m_driving_controller_index) && (team != get_player_desired_team()))
        {
            m_team_switch_request_manager.request_team_switch(
                m_driving_controller_index,
                get_milliseconds(),
                team);
        }
    }
}

/* ---------- private code */

void c_change_teams_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
        m_team_switch_request_manager.update();
    }
}

void c_change_teams_list_data_component::update_items(c_cui_update_context * update_context)
{
    if (!VALID_CONTROLLER(m_driving_controller_index))
    {
        static long x_event_count = 0;
        if (x_event_count++ < 1)
        {
            generate_event(_event_warning, "UI:change teams: no driving controller bound, can't change team");
        }
    }

    m_player_team_index = _multiplayer_team_none;
    m_player_selected_team_index = -1;

    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        m_player_team_index = user_interface_controller_get_team_index(m_driving_controller_index);
        m_team_switch_request_manager.update_request(
            m_driving_controller_index,
            update_context->get_milliseconds(),
            m_player_team_index);
    }

    clear_items();

    if (user_interface_squad_exists())
    {
        e_multiplayer_team team;
        {
            c_game_variant const * game_variant = current_variant_get();
            for (long team_index = 0; team_index < k_multiplayer_team_game_team_count; team_index++)
            {
                team = static_cast<e_multiplayer_team>(team_index);
                if (game_engine_variant_team_available(game_variant, team))
                {
                    add_item(team);
                }
            }
        }
    }
}

void c_change_teams_list_data_component::clear_items(void)
{
    m_team_count = 0;
}

void c_change_teams_list_data_component::add_item(e_multiplayer_team team)
{
    if (m_team_count < static_cast<unsigned long>(k_maximum_team_count))
    {
        long string_id = k_string_id_empty_local;
        switch (team)
        {
        case 0: string_id = k_string_id_team_red; break;
        case 1: string_id = k_string_id_team_blue; break;
        case 2: string_id = k_string_id_team_green; break;
        case 3: string_id = k_string_id_team_orange; break;
        case 4: string_id = k_string_id_team_purple; break;
        case 5: string_id = k_string_id_team_gold; break;
        case 6: string_id = k_string_id_team_brown; break;
        case 7: string_id = k_string_id_team_pink; break;
        }

        m_teams[m_team_count].team_index = team;
        m_teams[m_team_count].string_id = string_id;
        game_engine_get_team_name(team, &m_teams[m_team_count].name);

        if (game_options_valid())
        {
            c_game_variant const * game_variant = current_game_variant();
            cui_color_preset_get_team_text_tint(game_variant, team, &m_teams[m_team_count].text_tint_color);
            cui_color_preset_get_team_bitmap_tint(game_variant, team, &m_teams[m_team_count].bitmap_tint_color);
        }

        if (m_player_team_index == team)
        {
            m_player_selected_team_index = m_team_count;
        }

        m_team_count++;
    }
}
