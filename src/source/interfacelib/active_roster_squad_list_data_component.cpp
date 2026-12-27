/* ---------- headers */

#include "omaha\interface\components\active_roster_squad_list_data_component.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_network_search.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\network_active_roster.h"
#include "omaha\networking\logic\network_search.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_active_roster_squad_list_data_component_type_name = 0x00100004,
    k_active_roster_squad_list_data_component_category = 9
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_active_roster_squad_list_data_component_properties[] =
{
    {
        { 0x000E0006, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, c_active_roster_list_data_component *, &c_active_roster_squad_list_data_component::get_active_roster_list_data>,
        cui_set_scalar_property_by_value<c_active_roster_squad_list_data_component, c_active_roster_list_data_component *, &c_active_roster_squad_list_data_component::set_active_roster_list_data>
    },
    {
        { 0x000E0007, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, long, &c_active_roster_squad_list_data_component::get_active_roster_list_item_index>,
        cui_set_scalar_property_by_value<c_active_roster_squad_list_data_component, long, &c_active_roster_squad_list_data_component::set_active_roster_list_item_index>
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, long, &c_active_roster_squad_list_data_component::get_player_count>,
        NULL
    },
    {
        { 0x000E04CF, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_active_roster_squad_list_data_component, &c_active_roster_squad_list_data_component::get_player_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_squad_list_data_component, wchar_t const *, &c_active_roster_squad_list_data_component::get_player_count, &c_active_roster_squad_list_data_component::get_player_name>,
        NULL
    },
    {
        { 0x000E04A8, _cui_property_type_emblem_info, 2, NULL },
        cui_object_component_get_property_element_count<c_active_roster_squad_list_data_component, &c_active_roster_squad_list_data_component::get_player_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_squad_list_data_component, s_emblem_info, &c_active_roster_squad_list_data_component::get_player_count, &c_active_roster_squad_list_data_component::get_player_emblem_info>,
        NULL
    },
    {
        { 0x000E0495, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_active_roster_squad_list_data_component, &c_active_roster_squad_list_data_component::get_player_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_squad_list_data_component, argb_color, &c_active_roster_squad_list_data_component::get_player_count, &c_active_roster_squad_list_data_component::get_player_bitmap_tint_color>,
        NULL
    },
    {
        { 0x000E04FA, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_active_roster_squad_list_data_component, &c_active_roster_squad_list_data_component::get_player_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_squad_list_data_component, argb_color, &c_active_roster_squad_list_data_component::get_player_count, &c_active_roster_squad_list_data_component::get_player_text_tint_color>,
        NULL
    },
    {
        { 0x000E02A2, _cui_property_type_long, 2, &g_gui_game_mode_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count>, &c_active_roster_squad_list_data_component::get_activity>,
        NULL
    },
    {
        { 0x000E02B6, _cui_property_type_long, 2, &g_session_game_mode_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, c_enum<e_session_game_mode, unsigned char, 0, 5>, &c_active_roster_squad_list_data_component::get_session_game_mode>,
        NULL
    },
    {
        { 0x000E02AC, _cui_property_type_long, 2, &g_network_game_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, c_enum<e_network_game_type, unsigned char, 0, k_network_game_type_count>, &c_active_roster_squad_list_data_component::get_network_game_type>,
        NULL
    },
    {
        { 0x000E02AD, _cui_property_type_long, 2, &g_network_session_quality_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, c_enum<e_network_session_quality, unsigned char, 0, k_network_session_quality_count>, &c_active_roster_squad_list_data_component::get_network_session_quality>,
        NULL
    },
    {
        { 0x000E02B1, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, wchar_t const *, &c_active_roster_squad_list_data_component::get_playlist_name>,
        NULL
    },
    {
        { 0x000E02A0, _cui_property_type_long, 2, &g_game_engine_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, c_enum<e_game_engine_type, unsigned char, 0, k_game_engine_type_count, s_game_engine_type_string_resolver>, &c_active_roster_squad_list_data_component::get_game_engine_type>,
        NULL
    },
    {
        { 0x000E02A1, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, wchar_t const *, &c_active_roster_squad_list_data_component::get_game_variant_name>,
        NULL
    },
    {
        { 0x000E007A, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, long, &c_active_roster_squad_list_data_component::get_campaign_id>,
        NULL
    },
    {
        { 0x000E0071, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count>, &c_active_roster_squad_list_data_component::get_campaign_difficulty_level>,
        NULL
    },
    {
        { 0x000E03CC, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, long, &c_active_roster_squad_list_data_component::get_map_id>,
        NULL
    },
    {
        { 0x000E02A7, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, wchar_t const *, &c_active_roster_squad_list_data_component::get_map_name>,
        NULL
    },
    {
        { 0x000E02A8, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, wchar_t const *, &c_active_roster_squad_list_data_component::get_map_variant_name>,
        NULL
    },
    {
        { 0x000E02B5, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, wchar_t const *, &c_active_roster_squad_list_data_component::get_film_name>,
        NULL
    },
    {
        { 0x000E02A3, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, bool, &c_active_roster_squad_list_data_component::get_has_teams>,
        NULL
    },
    {
        { 0x000E02BC, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, short, &c_active_roster_squad_list_data_component::get_team_count>,
        NULL
    },
    {
        { 0x000E02BB, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, short, &c_active_roster_squad_list_data_component::get_target_score>,
        NULL
    },
    {
        { 0x000E029F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, short, &c_active_roster_squad_list_data_component::get_current_score>,
        NULL
    },
    {
        { 0x000E02C1, _cui_property_type_long, 2, &g_game_engine_timer_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, long, &c_active_roster_squad_list_data_component::get_game_engine_timer_type>,
        NULL
    },
    {
        { 0x000E02BF, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, long, &c_active_roster_squad_list_data_component::get_game_engine_timer_seconds>,
        NULL
    },
    {
        { 0x000E0675, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_squad_list_data_component, bool, &c_active_roster_squad_list_data_component::is_valid>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_active_roster_squad_list_data_component>::g_instance =
{
    NULL,
    k_active_roster_squad_list_data_component_type_name,
    k_active_roster_squad_list_data_component_category,
    cui_component_create<c_active_roster_squad_list_data_component>,
    cui_component_clone<c_active_roster_squad_list_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_active_roster_squad_list_data_component>::g_instance(
    g_active_roster_squad_list_data_component_properties,
    NUMBEROF(g_active_roster_squad_list_data_component_properties));

/* ---------- public code */

c_active_roster_squad_list_data_component::c_active_roster_squad_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_active_roster_squad_list_data_component>::get(),
        c_cui_class_property_table<c_active_roster_squad_list_data_component>::get_instance()),
    m_active_roster_list_data(NULL),
    m_active_roster_list_item_index(NONE),
    m_valid(false),
    m_session_status_data(),
    m_playlist_name(),
    m_map_name()
{
    memset(&m_session_status_data, 0, sizeof(m_session_status_data));
}

c_active_roster_squad_list_data_component::c_active_roster_squad_list_data_component(c_active_roster_squad_list_data_component const & other) :
    c_cui_object_component(other),
    m_active_roster_list_data(other.m_active_roster_list_data),
    m_active_roster_list_item_index(other.m_active_roster_list_item_index),
    m_valid(other.m_valid),
    m_session_status_data(other.m_session_status_data),
    m_playlist_name(other.m_playlist_name),
    m_map_name(other.m_map_name)
{
}

/* ---------- private code */

void c_active_roster_squad_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    m_valid = false;

    if (get_mode() == _cui_component_mode_running &&
        m_active_roster_list_data != NULL &&
        m_active_roster_list_item_index >= 0 &&
        m_active_roster_list_item_index < m_active_roster_list_data->get_item_count())
    {
        long available_squad_index = NONE;
        long absolute_player_index = NONE;
        s_network_session_status_data const * status_data = NULL;

        c_active_roster_list_data_component::c_player const * player = m_active_roster_list_data->get_player(m_active_roster_list_item_index);
        if (player != NULL)
        {
            absolute_player_index = player->get_network_active_roster_absolute_player_index();
        }
        else
        {
            c_active_roster_list_data_component::c_header const * header = m_active_roster_list_data->get_header(m_active_roster_list_item_index);
            if (header != NULL)
            {
                available_squad_index = header->get_system_link_available_squad_index();
                absolute_player_index = header->get_network_active_roster_absolute_player_index();
            }
        }

        if (available_squad_index != NONE)
        {
            s_available_session const * available_session = user_interface_available_squad_get(available_squad_index);
            if (available_session != NULL)
            {
                status_data = &available_session->status_data;
            }
        }
        else if (absolute_player_index != NONE)
        {
            status_data = network_active_roster_get_player_squad_status(absolute_player_index);
        }

        if (status_data != NULL)
        {
            m_valid = true;
            memcpy(&m_session_status_data, status_data, sizeof(m_session_status_data));

            s_network_session_status_data_game_details * game_details = &m_session_status_data.game_details;
            m_map_name.clear();
            if (game_details->game_data.map_id != _map_id_none)
            {
                s_level_datum level_datum;
                if (levels_try_and_get_campaign_map(game_details->game_data.map_id, &level_datum))
                {
                    m_map_name.set(level_datum.name);
                }
                else if (levels_try_and_get_multiplayer_map(game_details->game_data.map_id, &level_datum))
                {
                    m_map_name.set(level_datum.name);
                }
                else if (levels_try_and_get_firefight_map(game_details->game_data.map_id, &level_datum))
                {
                    m_map_name.set(level_datum.name);
                }
            }

            m_playlist_name.set_char(game_details->game_data.playlist_name);

            if (game_details->player_count != 0)
            {
                qsort_elements(
                    game_details->players.get_elements(),
                    game_details->player_count,
                    sizeof(s_network_session_status_data_player),
                    compare_players_sort,
                    game_details);
            }
        }
    }
}

bool c_active_roster_squad_list_data_component::compare_players_sort(void const * player_a_pointer, void const * player_b_pointer, void const * context)
{
    s_network_session_status_data_player const * player_info_a = static_cast<s_network_session_status_data_player const *>(player_a_pointer);
    s_network_session_status_data_player const * player_info_b = static_cast<s_network_session_status_data_player const *>(player_b_pointer);
    s_network_session_status_data_game_details const * game_details = static_cast<s_network_session_status_data_game_details const *>(context);

    long compare_result = 0;
    if (game_details->game_data.has_teams)
    {
        compare_result = (*reinterpret_cast<s_player_configuration const *>(player_info_a->m_pad_09 + (0x10 - 0x09))).host.team_index - (*reinterpret_cast<s_player_configuration const *>(player_info_b->m_pad_09 + (0x10 - 0x09))).host.team_index;
    }

    if (compare_result == 0)
    {
        compare_result = ustrnicmp((*reinterpret_cast<s_player_configuration const *>(player_info_a->m_pad_09 + (0x10 - 0x09))).host.name, (*reinterpret_cast<s_player_configuration const *>(player_info_b->m_pad_09 + (0x10 - 0x09))).host.name, 16);
    }

    return compare_result > 0;
}
