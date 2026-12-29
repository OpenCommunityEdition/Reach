/* ---------- headers */

#include "omaha\interface\components\scoreboard_list_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\campaign_metagame.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_control.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_cui_component_type_scoreboard_list_data = 0x00100129,
    k_cui_component_category_data = 9,

    k_cui_property_flag_read_only = 2,
    k_cui_property_flag_read_write = 3,
};

/* ---------- definitions */

typedef c_enum<c_scoreboard_list_data_component::e_scoreboard_mode, unsigned char, 0, c_scoreboard_list_data_component::k_scoreboard_mode_count> t_scoreboard_mode_enum;
typedef c_enum<c_scoreboard_list_data_component::e_player_row_type, unsigned char, 0, c_scoreboard_list_data_component::k_player_row_type_count> t_player_row_type_enum;
typedef c_enum<e_synchronous_halt_type, unsigned char, 0, k_synchronous_halt_type_count> t_synchronous_halt_type_enum;
typedef c_enum<e_user_interface_show_busy_state, unsigned char, 0, 8> t_show_busy_state_enum;
typedef c_enum<e_controller_index, short, k_no_controller, 255> t_controller_index_enum;
typedef c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> t_multiplayer_team_enum;
typedef c_enum<e_user_interface_voice_state, char, 0, k_user_interface_voice_state_count> t_voice_state_enum;

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_scoreboard_mode_enum_entries[] =
{
    { 0, NONE },
    { 1, NONE },
    { 2, NONE },
    { 3, NONE },
    { 4, NONE },
};

static c_cui_long_property_enum_table g_scoreboard_mode_enum_table(
    g_scoreboard_mode_enum_entries,
    NUMBEROF(g_scoreboard_mode_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_synchronous_halt_type_enum_entries[] =
{
    { 0, NONE },
    { 1, NONE },
};

static c_cui_long_property_enum_table g_synchronous_halt_type_enum_table(
    g_synchronous_halt_type_enum_entries,
    NUMBEROF(g_synchronous_halt_type_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_user_interface_show_busy_state_enum_entries[] =
{
    { 0, NONE },
    { 1, NONE },
    { 2, NONE },
    { 3, NONE },
    { 4, NONE },
    { 5, NONE },
    { 6, NONE },
    { 7, NONE },
};

static c_cui_long_property_enum_table g_user_interface_show_busy_state_enum_table(
    g_user_interface_show_busy_state_enum_entries,
    NUMBEROF(g_user_interface_show_busy_state_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_player_row_type_enum_entries[] =
{
    { 0, NONE },
    { 1, NONE },
};

static c_cui_long_property_enum_table g_player_row_type_enum_table(
    g_player_row_type_enum_entries,
    NUMBEROF(g_player_row_type_enum_entries));

static s_cui_object_property_table_entry g_scoreboard_list_data_component_property_entries[] =
{
    {
        { 0x000E0564, _cui_property_type_long, k_cui_property_flag_read_write, &g_scoreboard_mode_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_scoreboard_list_data_component, t_scoreboard_mode_enum, &c_scoreboard_list_data_component::get_scoreboard_mode>,
        cui_set_scalar_property_by_value<c_scoreboard_list_data_component, t_scoreboard_mode_enum, &c_scoreboard_list_data_component::set_scoreboard_mode>,
    },
    {
        { 0x000E032F, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_scoreboard_list_data_component, long, &c_scoreboard_list_data_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E0617, _cui_property_type_long, k_cui_property_flag_read_only, &g_synchronous_halt_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_scoreboard_list_data_component, t_synchronous_halt_type_enum, &c_scoreboard_list_data_component::get_synchronous_game_halt_type>,
        NULL,
    },
    {
        { 0x000E0616, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_scoreboard_list_data_component, long, &c_scoreboard_list_data_component::get_synchronous_halt_seconds_til_give_up>,
        NULL,
    },
    {
        { 0x000E0062, _cui_property_type_long, k_cui_property_flag_read_only, &g_user_interface_show_busy_state_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_scoreboard_list_data_component, t_show_busy_state_enum, &c_scoreboard_list_data_component::get_busy_state>,
        NULL,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, s_player_configuration const *, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_configuration>,
        NULL,
    },
    {
        { 0x000E01FC, _cui_property_type_emblem_info, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_scoreboard_list_data_component, s_emblem_info, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_emblem_info>,
        NULL,
    },
    {
        { 0x000E04B4, _cui_property_type_player_identifier, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_scoreboard_list_data_component, s_player_identifier, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_identifier>,
        NULL,
    },
    {
        { 0x000E017E, _cui_property_type_long, k_cui_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_scoreboard_list_data_component, t_controller_index_enum, &c_scoreboard_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_scoreboard_list_data_component, t_controller_index_enum, &c_scoreboard_list_data_component::set_driving_controller_index>,
    },
    {
        { 0x000E0182, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_scoreboard_list_data_component, long, &c_scoreboard_list_data_component::get_controller_rating>,
        NULL,
    },
    {
        { 0x000E01DD, _cui_property_type_long, k_cui_property_flag_read_write, &g_team_index_multiplayer_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_scoreboard_list_data_component, t_multiplayer_team_enum, &c_scoreboard_list_data_component::get_desired_team_index>,
        cui_set_scalar_property_by_value<c_scoreboard_list_data_component, t_multiplayer_team_enum, &c_scoreboard_list_data_component::set_desired_team_index>,
    },
    {
        { 0x000E04DF, _cui_property_type_long, k_cui_property_flag_read_only, &g_player_row_type_enum_table },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, t_player_row_type_enum, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_row_type>,
        NULL,
    },
    {
        { 0x000E04CF, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, wchar_t const *, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_name>,
        NULL,
    },
    {
        { 0x000E04E4, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, wchar_t const *, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_service_tag>,
        NULL,
    },
    {
        { 0x000E04F5, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, t_multiplayer_team_enum, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_team>,
        NULL,
    },
    {
        { 0x000E0493, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_scoreboard_list_data_component, argb_color, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_base_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04F6, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_scoreboard_list_data_component, argb_color, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_team_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E0495, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_scoreboard_list_data_component, argb_color, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04E6, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, bool, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_show_team>,
        NULL,
    },
    {
        { 0x000E04A1, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, t_controller_index_enum, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_controller_index>,
        NULL,
    },
    {
        { 0x000E0501, _cui_property_type_long, k_cui_property_flag_read_only, &g_user_interface_voice_state_enum_table },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, t_voice_state_enum, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_voice_state>,
        NULL,
    },
    {
        { 0x000E054A, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, long, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_ringspeak_bitmap_frame>,
        NULL,
    },
    {
        { 0x000E04A0, _cui_property_type_real, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, float, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_connectivity_rating>,
        NULL,
    },
    {
        { 0x000E04E5, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, bool, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_show_score>,
        NULL,
    },
    {
        { 0x000E04D1, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, long, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_place>,
        NULL,
    },
    {
        { 0x000E04E0, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, long, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_score>,
        NULL,
    },
    {
        { 0x000E04DE, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, long, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_round_score>,
        NULL,
    },
    {
        { 0x000E04DA, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, long, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_rating>,
        NULL,
    },
    {
        { 0x000E04B7, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, bool, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_is_dead>,
        NULL,
    },
    {
        { 0x000E04BD, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, bool, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_left_game>,
        NULL,
    },
    {
        { 0x000E04B2, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_scoreboard_list_data_component, &c_scoreboard_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_scoreboard_list_data_component, bool, &c_scoreboard_list_data_component::get_item_count, &c_scoreboard_list_data_component::get_player_halting_synchronous_game>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_scoreboard_list_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_list_item_selectable_list_data_base>::get()),
    k_cui_component_type_scoreboard_list_data,
    k_cui_component_category_data,
    cui_component_create<c_scoreboard_list_data_component>,
    cui_component_clone<c_scoreboard_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_scoreboard_list_data_component>::g_instance(
    g_scoreboard_list_data_component_property_entries,
    NUMBEROF(g_scoreboard_list_data_component_property_entries));

/* ---------- public code */

c_scoreboard_list_data_component::c_scoreboard_list_data_component(void) :
    c_list_item_selectable_list_data_base(
        c_cui_class_component_description<c_scoreboard_list_data_component>::get(),
        c_cui_class_property_table<c_scoreboard_list_data_component>::get_instance()),
    m_item_count(0),
    m_scoreboard_mode(_scoreboard_mode_none),
    m_driving_controller_index(_controller_0),
    m_controller_rating(NONE)
{
    memset(&m_player_rows, 0, sizeof(m_player_rows));
    m_desired_team_index = _multiplayer_team_none;
    m_synchronous_game_halt_type = _synchronous_halt_type_none;
    m_synchronous_halt_seconds_til_give_up = 0;
    m_busy_state = _user_interface_show_busy_state_none;

    if (game_in_progress())
    {
        if (game_is_multiplayer())
        {
            set_scoreboard_mode(game_is_playback() ? _scoreboard_mode_game_playback : _scoreboard_mode_game);
        }
        else
        {
            set_scoreboard_mode(_scoreboard_mode_session);
        }
    }
}

void c_scoreboard_list_data_component::set_scoreboard_mode(t_scoreboard_mode_enum mode)
{
    m_scoreboard_mode = mode;
}

t_scoreboard_mode_enum c_scoreboard_list_data_component::get_scoreboard_mode(void) const
{
    return m_scoreboard_mode;
}

long c_scoreboard_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

t_synchronous_halt_type_enum c_scoreboard_list_data_component::get_synchronous_game_halt_type(void) const
{
    return m_synchronous_game_halt_type;
}

long c_scoreboard_list_data_component::get_synchronous_halt_seconds_til_give_up(void) const
{
    return m_synchronous_halt_seconds_til_give_up;
}

t_show_busy_state_enum c_scoreboard_list_data_component::get_busy_state(void) const
{
    return m_busy_state;
}

t_controller_index_enum c_scoreboard_list_data_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_scoreboard_list_data_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

long c_scoreboard_list_data_component::get_controller_rating(void) const
{
    return m_controller_rating;
}

t_multiplayer_team_enum c_scoreboard_list_data_component::get_desired_team_index(void) const
{
    return m_desired_team_index;
}

void c_scoreboard_list_data_component::set_desired_team_index(t_multiplayer_team_enum team)
{
    m_desired_team_index = team;
}

long c_scoreboard_list_data_component::get_element_selectable(long index) const
{
    return get_player_row_type(index) == _player_row_type_player;
}

t_player_row_type_enum c_scoreboard_list_data_component::get_player_row_type(long index) const
{
    return m_player_rows[index].player_row_type;
}

long c_scoreboard_list_data_component::get_player_ringspeak_bitmap_frame(long index) const
{
    s_player_row const & row = m_player_rows[index];
    return user_interface_get_ringspeak_bitmap_frame(row.controller_index, row.voice_state);
}

s_player_configuration const * c_scoreboard_list_data_component::get_player_configuration(long index) const
{
    if (index < 0 || index >= m_item_count)
    {
        return NULL;
    }
    return &m_player_rows[index].configuration;
}

bool c_scoreboard_list_data_component::get_emblem_info(long index, s_emblem_info * out_emblem_info) const
{
    if (index < 0 || index >= m_item_count)
    {
        return false;
    }
    memcpy(out_emblem_info, &m_player_rows[index].configuration.client.appearance.emblem_info, sizeof(s_emblem_info));
    return true;
}

bool c_scoreboard_list_data_component::get_player_identifier(long index, s_player_identifier * out_identifier) const
{
    if (index < 0 || index >= m_item_count)
    {
        return false;
    }
    memcpy(out_identifier, &m_player_rows[index].identifier, sizeof(s_player_identifier));
    return true;
}

wchar_t const * c_scoreboard_list_data_component::get_player_name(long index) const
{
    wchar_t const * result;
    if (m_player_rows[index].player_row_type == _player_row_type_player)
    {
        result = m_player_rows[index].name;
    }
    else
    {
        result = m_team_names.get(m_player_rows[index].team);
    }
    return result;
}

wchar_t const * c_scoreboard_list_data_component::get_player_service_tag(long index) const
{
    return m_player_rows[index].service_tag;
}

t_multiplayer_team_enum c_scoreboard_list_data_component::get_player_team(long index) const
{
    return m_player_rows[index].team;
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\scoreboard_list_data_component.cpp"

void c_scoreboard_list_data_component::get_player_base_bitmap_tint_color(long index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1319, out_tint_color);
    *out_tint_color = m_player_rows[index].base_bitmap_tint_color;
}

void c_scoreboard_list_data_component::get_player_team_bitmap_tint_color(long index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(1328, out_tint_color);
    *out_tint_color = m_player_rows[index].team_bitmap_tint_color;
}

void c_scoreboard_list_data_component::get_player_bitmap_tint_color(long index, argb_color * out_tint_color) const
{
    if (m_player_rows[index].show_team)
    {
        get_player_team_bitmap_tint_color(index, out_tint_color);
    }
    else
    {
        get_player_base_bitmap_tint_color(index, out_tint_color);
    }
}

bool c_scoreboard_list_data_component::get_player_show_team(long index) const
{
    return m_player_rows[index].show_team;
}

t_controller_index_enum c_scoreboard_list_data_component::get_player_controller_index(long index) const
{
    return m_player_rows[index].controller_index;
}

t_voice_state_enum c_scoreboard_list_data_component::get_player_voice_state(long index) const
{
    return m_player_rows[index].voice_state;
}

float c_scoreboard_list_data_component::get_player_connectivity_rating(long index) const
{
    return m_player_rows[index].connectivity_rating;
}

bool c_scoreboard_list_data_component::get_player_show_score(long index) const
{
    return m_player_rows[index].show_score;
}

long c_scoreboard_list_data_component::get_player_place(long index) const
{
    return m_player_rows[index].place;
}

long c_scoreboard_list_data_component::get_player_score(long index) const
{
    return m_player_rows[index].score;
}

long c_scoreboard_list_data_component::get_player_round_score(long index) const
{
    return m_player_rows[index].round_score;
}

long c_scoreboard_list_data_component::get_player_rating(long index) const
{
    return m_player_rows[index].rating;
}

bool c_scoreboard_list_data_component::get_player_is_dead(long index) const
{
    return m_player_rows[index].is_dead;
}

bool c_scoreboard_list_data_component::get_player_left_game(long index) const
{
    return m_player_rows[index].left_game;
}

bool c_scoreboard_list_data_component::get_player_halting_synchronous_game(long index) const
{
    return m_player_rows[index].halting_synchronous_game;
}

/* ---------- private code */

void c_scoreboard_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_scoreboard(update_context);
    }
}

bool c_scoreboard_list_data_component::add_player_internal(
    c_cui_update_context * update_context,
    e_player_row_type row_type,
    long player_index,
    long session_order,
    s_player_configuration const * configuration,
    s_player_identifier const * identifier,
    wchar_t const * name,
    wchar_t const * service_tag,
    long player_color_index,
    e_multiplayer_team team,
    bool show_team,
    e_controller_index controller_index,
    e_user_interface_voice_state voice_state,
    float connectivity_rating,
    bool show_score,
    long place,
    long score,
    long round_score,
    long rating,
    bool is_dead,
    bool left_game,
    bool halting_synchronous_game)
{
    bool added = m_item_count < m_player_rows.get_count();
    if (added)
    {
        int row_index = m_item_count;
        m_player_rows[row_index].player_row_type = row_type;
        m_player_rows[row_index].player_index = player_index;
        m_player_rows[row_index].session_order = session_order;
        memcpy(&m_player_rows[row_index].configuration, configuration, sizeof(s_player_configuration));
        memcpy(&m_player_rows[row_index].identifier, identifier, sizeof(s_player_identifier));
        if (name != NULL)
        {
            m_player_rows[row_index].name.set(name);
        }
        else
        {
            m_player_rows[row_index].name.clear();
        }
        m_player_rows[row_index].service_tag.set(service_tag);
        cui_color_preset_get_player_bitmap_tint(player_color_index, &m_player_rows[row_index].base_bitmap_tint_color);
        if (team >= _multiplayer_team_first && team < k_multiplayer_team_count)
        {
            cui_color_preset_get_team_bitmap_tint(current_game_variant(), team, &m_player_rows[row_index].team_bitmap_tint_color);
        }
        else
        {
            m_player_rows[row_index].team_bitmap_tint_color = m_player_rows[row_index].base_bitmap_tint_color;
        }
        m_player_rows[row_index].team = team;
        m_player_rows[row_index].show_team = show_team;
        m_player_rows[row_index].controller_index = controller_index;
        m_player_rows[row_index].voice_state = voice_state;
        m_player_rows[row_index].connectivity_rating = connectivity_rating;
        m_player_rows[row_index].show_score = show_score;
        m_player_rows[row_index].place = place + 1;
        m_player_rows[row_index].score = score;
        m_player_rows[row_index].round_score = round_score;
        m_player_rows[row_index].rating = rating;
        m_player_rows[row_index].is_dead = is_dead;
        m_player_rows[row_index].left_game = left_game;
        m_player_rows[row_index].halting_synchronous_game = halting_synchronous_game;
        m_item_count++;
    }
    return added;
}

void c_scoreboard_list_data_component::update_scoreboard(c_cui_update_context * update_context)
{
    m_team_names.update(user_interface_squad_get_game_variant());

    s_simulation_synchronous_halt_screen_status halt_status;
    simulation_get_synchronous_halt_screen_status(&halt_status);
    m_synchronous_game_halt_type = halt_status.halt_type;
    m_synchronous_halt_seconds_til_give_up = halt_status.seconds_til_give_up;

    {
        e_user_interface_show_busy_state busy_state = _user_interface_show_busy_state_none;
        user_interface_should_show_console_scoreboard(&busy_state);
        m_busy_state = busy_state;
    }

    m_controller_rating = NONE;

    switch (m_scoreboard_mode)
    {
    case _scoreboard_mode_game:
    case _scoreboard_mode_game_playback:
        update_scoreboard_game(update_context);
        break;
    case _scoreboard_mode_session:
    case _scoreboard_mode_post_game:
        update_scoreboard_session(update_context);
        break;
    }
}

void c_scoreboard_list_data_component::update_scoreboard_game(c_cui_update_context * update_context)
{
    bool display_score = game_in_progress() && (game_is_multiplayer() || game_is_campaign_or_survival());
    bool has_teams = display_score && game_engine_has_teams();
    bool show_metagame_score = display_score;
    if (show_metagame_score && game_is_campaign_or_survival() && game_options_valid())
    {
        s_game_options const * options = game_options_get();
        show_metagame_score = options->metagame_enabled;
    }

    unsigned long active_team_flags = 0;
    long place = 0;
    long score = 0;
    long round_score = 0;
    long rating = NONE;
    c_game_results const * game_results = game_results_get_current_results();

    m_item_count = 0;
    memset(&m_player_rows, 0, sizeof(m_player_rows));

    c_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next())
    {
        player_datum * player = iterator.get_datum();
        s_player_configuration * config = &player->current_configuration;
        s_player_identifier * id = &player->player_identifier;
        bool show_player = true;
        if (has_teams && m_desired_team_index != _multiplayer_team_none)
        {
            show_player = (config->host.team_index == m_desired_team_index);
        }
        if (show_player && config->host.team_index != _multiplayer_team_none)
        {
            bool player_is_dead = !player->flags.test(_player_flag_3)
                && (player->unit_index == NONE)
                && game_in_progress()
                && !game_is_finished()
                && !simulation_starting_up()
                && game_engine_in_round();

            if (display_score)
            {
                place = 0;
                score = 0;
                round_score = 0;
                rating = NONE;
                if (game_is_campaign_or_survival())
                {
                    score = campaign_metagame_get_player_score(iterator.get_index());
                }
                else
                {
                    if (has_teams)
                    {
                        place = game_engine_get_finalized_team_place(config->host.team_index);
                    }
                    else
                    {
                        place = game_engine_get_finalized_player_place(iterator.get_index());
                    }
                    score = game_engine_get_player_score_for_display(iterator.get_index(), true);
                    round_score = game_engine_get_player_score_for_display(iterator.get_index(), false);
                    if (game_results != NULL && reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_active_variant()->scoreboard_should_show_player_rating())
                    {
                        rating = game_engine_get_player_rating(iterator.get_index(), game_results, true);
                    }
                }
            }

            if (has_teams)
            {
                true
                    ? (active_team_flags |= (1UL << config->host.team_index))
                    : (active_team_flags &= ~(1UL << config->host.team_index));
            }

            s_user_interface_session_player_index session_player_index;
            if (user_interface_interactive_session_get_player_index(&player->player_identifier, &session_player_index))
            {
                float connectivity_rating = user_interface_interactive_session_get_player_netdebug_rating(&session_player_index);
                long machine_index = user_interface_interactive_session_get_machine_index(&session_player_index);
                s_simulation_synchronous_halt_screen_status halt_info;
                bool halting_synchronous_game = false;
                simulation_get_synchronous_halt_screen_status(&halt_info);
                halting_synchronous_game = (machine_index != NONE) ? halt_info.halting_machine_flags.test(machine_index) : false;
                e_controller_index controller_index = user_interface_interactive_session_is_local_player(&session_player_index)
                    ? user_interface_interactive_session_get_controller_index(&session_player_index)
                    : k_no_controller;

                add_player_internal(
                    update_context,
                    _player_row_type_player,
                    iterator.get_index(),
                    session_player_index.absolute_player_index,
                    config,
                    id,
                    config->host.name,
                    config->client.appearance.service_tag,
                    config->client.change_color_index[0],
                    config->host.team_index,
                    game_engine_has_teams(),
                    controller_index,
                    user_interface_voice_get_player_state(m_driving_controller_index, &session_player_index),
                    connectivity_rating,
                    show_metagame_score,
                    place,
                    score,
                    round_score,
                    rating,
                    player_is_dead,
                    false,
                    halting_synchronous_game);

                if (controller_index == m_driving_controller_index)
                {
                    m_controller_rating = rating;
                }
            }
            else
            {
                add_player_internal(
                    update_context,
                    _player_row_type_player,
                    iterator.get_index(),
                    NONE,
                    config,
                    id,
                    config->host.name,
                    config->client.appearance.service_tag,
                    config->client.change_color_index[0],
                    config->host.team_index,
                    game_engine_has_teams(),
                    k_no_controller,
                    _user_interface_voice_state_none,
                    -1.0f,
                    show_metagame_score,
                    place,
                    score,
                    round_score,
                    rating,
                    (player_is_dead && !player->flags.test(_player_left_game_bit)) ? true : false,
                    player->flags.test(_player_left_game_bit),
                    false);
            }
        }
    }

    if (has_teams)
    {
        s_player_configuration team_configuration;
        c_static_wchar_string<256> service_tag_string;
        s_player_identifier team_identifier;
        memset(&team_configuration, 0, sizeof(team_configuration));
        memset(&team_identifier, 0, sizeof(team_identifier));

        for (e_multiplayer_team team = _multiplayer_team_first; team < k_multiplayer_team_count; team++)
        {
            bool include_team = true;
            if (has_teams && m_desired_team_index != _multiplayer_team_none)
            {
                include_team = (team == m_desired_team_index);
            }
            if ((include_team && game_engine_is_team_ever_active(team)) || ((active_team_flags & (1UL << team)) != 0))
            {
                if (display_score)
                {
                    place = 0;
                    score = 0;
                    round_score = 0;
                    if (game_is_campaign_or_survival())
                    {
                        score = campaign_metagame_get_team_score(team);
                    }
                    else if (game_engine_is_team_ever_active(team))
                    {
                        place = game_engine_get_team_place(team);
                        score = game_engine_get_team_score_for_display(team, true);
                        round_score = game_engine_get_team_score_for_display(team, false);
                    }
                }

                add_player_internal(
                    update_context,
                    _player_row_type_team_bar,
                    NONE,
                    NONE,
                    &team_configuration,
                    &team_identifier,
                    NULL,
                    L" ",
                    NONE,
                    team,
                    true,
                    k_no_controller,
                    _user_interface_voice_state_none,
                    -1.0f,
                    show_metagame_score,
                    place,
                    score,
                    round_score,
                    rating,
                    false,
                    ((active_team_flags & (1UL << team)) == 0),
                    false);
            }
        }
    }

    m_player_rows.sort_range(m_item_count, scoreboard_sort_proc_for_multiplayer, NULL);
}

void c_scoreboard_list_data_component::update_scoreboard_session(c_cui_update_context * update_context)
{
    s_user_interface_session_player_index session_player_index;
    for (s_user_interface_session_player_index * player = user_interface_interactive_get_first_valid_player(&session_player_index);
         player != NULL;
         player = user_interface_interactive_get_next_valid_player(&session_player_index))
    {
        s_player_configuration const * data = user_interface_interactive_session_get_player_data(player);
        s_player_identifier const * identifier = user_interface_interactive_session_get_player_identifier(player);
        s_simulation_synchronous_halt_screen_status halt_status;
        simulation_get_synchronous_halt_screen_status(&halt_status);

        if (data->host.team_index != _multiplayer_team_none)
        {
            float connectivity_rating = user_interface_interactive_session_get_player_netdebug_rating(player);
            long machine_index = user_interface_interactive_session_get_machine_index(player);

            add_player_internal(
                update_context,
                _player_row_type_player,
                NONE,
                player->absolute_player_index,
                data,
                identifier,
                data->host.name,
                data->client.appearance.service_tag,
                data->client.change_color_index[0],
                _multiplayer_team_none,
                false,
                (user_interface_interactive_session_is_local_player(player) ? user_interface_interactive_session_get_controller_index(player) : k_no_controller),
                user_interface_voice_get_player_state(m_driving_controller_index, player),
                connectivity_rating,
                false,
                NONE,
                NONE,
                NONE,
                NONE,
                false,
                false,
                (machine_index != NONE ? halt_status.halting_machine_flags.test(machine_index) : false));
        }
    }

    m_player_rows.sort_range(m_item_count, scoreboard_sort_proc_for_session, NULL);
}

bool c_scoreboard_list_data_component::get_player_appearance(long index, s_player_appearance * appearance)
{
    assert_tag_debug_untracked_jul_11_2011(1147, appearance!=NULL);
    bool result = false;
    if (index >= 0 && index < m_item_count)
    {
        s_player_row & row = m_player_rows[index];
        if (row.player_row_type == _player_row_type_player)
        {
            memcpy(appearance, &row.configuration.client.appearance, sizeof(s_player_appearance));
            result = true;
        }
    }
    return result;
}

bool c_scoreboard_list_data_component::scoreboard_sort_proc_for_multiplayer(void const * a, void const * b, void const * context)
{
    assert_tag_debug_untracked_jul_11_2011(1170, a != NULL && b != NULL);
    long result = 0;
    s_player_row const * player_a = static_cast<s_player_row const *>(a);
    s_player_row const * player_b = static_cast<s_player_row const *>(b);
    assert_tag_debug_untracked_jul_11_2011(1177, player_a->player_row_type == _player_row_type_player || player_a->player_row_type == _player_row_type_team_bar);
    assert_tag_debug_untracked_jul_11_2011(1178, player_b->player_row_type == _player_row_type_player || player_b->player_row_type == _player_row_type_team_bar);

    bool has_teams = game_engine_has_teams();
    bool team_a_valid = (has_teams && player_a->team >= _multiplayer_team_first && player_a->team < k_multiplayer_team_count) ? true : false;
    bool team_b_valid = (has_teams && player_b->team >= _multiplayer_team_first && player_b->team < k_multiplayer_team_count) ? true : false;

    if (player_a->player_row_type == _player_row_type_team_bar && player_b->player_row_type == _player_row_type_team_bar)
    {
        if (team_a_valid && team_b_valid)
        {
            result = game_engine_compare_teams(player_a->team, player_b->team, true);
        }
        if (result == 0)
        {
            result = player_a->team - player_b->team;
        }
    }
    else if (player_a->player_row_type == _player_row_type_team_bar && player_b->player_row_type == _player_row_type_player)
    {
        if (player_a->team == player_b->team)
        {
            result = -1;
        }
        else
        {
            if (team_a_valid && team_b_valid)
            {
                result = game_engine_compare_teams(player_a->team, player_b->team, true);
            }
            if (result == 0)
            {
                result = player_a->team - player_b->team;
            }
        }
    }
    else if (player_a->player_row_type == _player_row_type_player && player_b->player_row_type == _player_row_type_team_bar)
    {
        if (player_a->team == player_b->team)
        {
            result = 1;
        }
        else
        {
            if (team_a_valid && team_b_valid)
            {
                result = game_engine_compare_teams(player_a->team, player_b->team, true);
            }
            if (result == 0)
            {
                result = player_a->team - player_b->team;
            }
        }
    }
    else if (has_teams && static_cast<e_multiplayer_team>(player_a->team) != static_cast<e_multiplayer_team>(player_b->team))
    {
        if (team_a_valid && team_b_valid)
        {
            result = game_engine_compare_teams(player_a->team, player_b->team, true);
        }
        if (result == 0)
        {
            result = player_a->team - player_b->team;
        }
    }
    else
    {
        if (player_a->player_index == NONE && player_b->player_index == NONE)
        {
            result = player_b->session_order - player_a->session_order;
        }
        else if (player_a->player_index == NONE && player_b->player_index != NONE)
        {
            result = 1;
        }
        else if (player_a->player_index != NONE && player_b->player_index == NONE)
        {
            result = -1;
        }
        else if (game_is_survival() && player_a->score != player_b->score)
        {
            result = player_b->score - player_a->score;
        }
        else
        {
            result = game_engine_compare_players(player_a->player_index, player_b->player_index, true);
            if (result == 0)
            {
                if (static_cast<e_multiplayer_team>(player_a->team) != static_cast<e_multiplayer_team>(player_b->team))
                {
                    result = player_a->team - player_b->team;
                }
                else
                {
                    if (player_a->player_index != player_b->player_index)
                    {
                        result = player_a->player_index - player_b->player_index;
                    }
                }
            }
        }
    }

    return result > 0;
}

bool c_scoreboard_list_data_component::scoreboard_sort_proc_for_session(void const * a, void const * b, void const * context)
{
    assert_tag_debug_untracked_jul_11_2011(1297, a != NULL && b != NULL);
    s_player_row const * player_a = static_cast<s_player_row const *>(a);
    s_player_row const * player_b = static_cast<s_player_row const *>(b);
    assert_tag_debug_untracked_jul_11_2011(1302, player_a->player_row_type == _player_row_type_player && player_a->player_row_type == _player_row_type_player);

    return ustrcmp(player_a->name, player_b->name) > 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
