/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include <xtl.h>

#include "interfacelib\roster_party_list_data_component.h"

#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\player_configuration.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\math\color_math.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_roster_party_list_data_component_type_name = 0x00100116,
    k_roster_party_list_data_component_category = 9,

    k_roster_party_property_selected_player_xuid = 0x000E0504,
    k_roster_party_property_player_count = 0x000E032F,
    k_roster_party_property_player_name = 0x000E04CF,
    k_roster_party_property_player_emblem_info = 0x000E04A8,
    k_roster_party_property_player_bitmap_tint_color = 0x000E0495,
    k_roster_party_property_player_text_tint_color = 0x000E04FA,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_roster_party_list_data_component_properties[] =
{
    {
        { k_roster_party_property_selected_player_xuid, _cui_property_type_qword, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_roster_party_list_data_component, unsigned __int64, &c_roster_party_list_data_component::get_selected_player_xuid>,
        cui_set_scalar_property_by_value<c_roster_party_list_data_component, unsigned __int64, &c_roster_party_list_data_component::set_selected_player_xuid>
    },
    {
        { k_roster_party_property_player_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_roster_party_list_data_component, long, &c_roster_party_list_data_component::get_player_count>,
        NULL
    },
    {
        { k_roster_party_property_player_name, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_party_list_data_component, &c_roster_party_list_data_component::get_player_count>,
        cui_get_array_property_element_by_return_value<c_roster_party_list_data_component, wchar_t const *, &c_roster_party_list_data_component::get_player_count, &c_roster_party_list_data_component::get_player_name>,
        NULL
    },
    {
        { k_roster_party_property_player_emblem_info, _cui_property_type_emblem_info, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_party_list_data_component, &c_roster_party_list_data_component::get_player_count>,
        cui_try_get_array_property_element_by_out_pointer<c_roster_party_list_data_component, s_emblem_info, &c_roster_party_list_data_component::get_player_count, &c_roster_party_list_data_component::get_player_emblem_info>,
        NULL
    },
    {
        { k_roster_party_property_player_bitmap_tint_color, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_party_list_data_component, &c_roster_party_list_data_component::get_player_count>,
        cui_try_get_array_property_element_by_out_pointer<c_roster_party_list_data_component, argb_color, &c_roster_party_list_data_component::get_player_count, &c_roster_party_list_data_component::get_player_bitmap_tint_color>,
        NULL
    },
    {
        { k_roster_party_property_player_text_tint_color, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_roster_party_list_data_component, &c_roster_party_list_data_component::get_player_count>,
        cui_try_get_array_property_element_by_out_pointer<c_roster_party_list_data_component, argb_color, &c_roster_party_list_data_component::get_player_count, &c_roster_party_list_data_component::get_player_text_tint_color>,
        NULL
    },
};

s_cui_component_description const c_cui_class_component_description<c_roster_party_list_data_component>::g_instance =
{
    NULL,
    k_roster_party_list_data_component_type_name,
    k_roster_party_list_data_component_category,
    cui_component_create<c_roster_party_list_data_component>,
    cui_component_clone<c_roster_party_list_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_roster_party_list_data_component>::g_instance(
    g_roster_party_list_data_component_properties,
    sizeof(g_roster_party_list_data_component_properties) / sizeof(g_roster_party_list_data_component_properties[0]));

/* ---------- public code */

c_roster_party_list_data_component::c_roster_party_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_roster_party_list_data_component>::get(),
        c_cui_class_property_table<c_roster_party_list_data_component>::get_instance()),
    m_selected_player_xuid(0),
    m_player_count(0)
{
    memset(&m_players, 0, sizeof(m_players));
}

c_roster_party_list_data_component::c_roster_party_list_data_component(
    c_roster_party_list_data_component const & other) :
    c_cui_object_component(other),
    m_selected_player_xuid(other.m_selected_player_xuid),
    m_player_count(other.m_player_count),
    m_players(other.m_players)
{
}

unsigned __int64 c_roster_party_list_data_component::get_selected_player_xuid(void) const
{
    return m_selected_player_xuid;
}

void c_roster_party_list_data_component::set_selected_player_xuid(unsigned __int64 selected_player_xuid)
{
    m_selected_player_xuid = selected_player_xuid;
}

long c_roster_party_list_data_component::get_player_count(void) const
{
    return m_player_count;
}

wchar_t const * c_roster_party_list_data_component::get_player_name(long player_index) const
{
    wchar_t const * result = NULL;
    if (get_mode() == _cui_component_mode_running && player_index >= 0 && player_index < m_player_count)
    {
        result = m_players[player_index].host.name;
    }
    return result;
}

bool c_roster_party_list_data_component::get_player_emblem_info(long player_index, s_emblem_info * out_emblem_info) const
{
    bool result = false;
    if (get_mode() == _cui_component_mode_running && player_index >= 0 && player_index < m_player_count)
    {
        m_players[player_index];
        result = true;
    }
    return result;
}

bool c_roster_party_list_data_component::get_player_bitmap_tint_color(long player_index, argb_color * out_tint_color) const
{
    bool result = false;
    if (get_mode() == _cui_component_mode_running && player_index >= 0 && player_index < m_player_count)
    {
        c_game_variant const * game_variant = user_interface_interactive_session_get_game_variant();
        if (m_players[player_index].host.team_index != _multiplayer_team_none &&
            game_variant != NULL &&
            game_engine_variant_has_teams(game_variant))
        {
            if (!cui_color_preset_get_team_bitmap_tint(game_variant, m_players[player_index].host.team_index, out_tint_color))
            {
                *out_tint_color = *global_real_argb_white;
            }
        }
        else
        {
            if (!cui_color_preset_get_player_bitmap_tint(m_players[player_index].client.change_color_index[0], out_tint_color))
            {
                *out_tint_color = *global_real_argb_white;
            }
        }
        result = true;
    }
    return result;
}

bool c_roster_party_list_data_component::get_player_text_tint_color(long player_index, argb_color * out_tint_color) const
{
    bool result = false;
    if (get_mode() == _cui_component_mode_running && player_index >= 0 && player_index < m_player_count)
    {
        c_game_variant const * game_variant = user_interface_interactive_session_get_game_variant();
        if (m_players[player_index].host.team_index != _multiplayer_team_none &&
            game_variant != NULL &&
            game_engine_variant_has_teams(game_variant))
        {
            if (!cui_color_preset_get_team_text_tint(game_variant, m_players[player_index].host.team_index, out_tint_color))
            {
                *out_tint_color = *global_real_argb_white;
            }
        }
        else
        {
            if (!cui_color_preset_get_player_text_tint(m_players[player_index].client.change_color_index[0], out_tint_color))
            {
                *out_tint_color = *global_real_argb_white;
            }
        }
        result = true;
    }
    return result;
}

/* ---------- private code */

void c_roster_party_list_data_component::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        m_player_count = 0;

        s_user_interface_session_player_index selected_player_index;
        {
            s_user_interface_session_player_index iter_index;
            for (s_user_interface_session_player_index * player_index = user_interface_interactive_get_first_valid_player(&iter_index);
                 player_index != NULL;
                 player_index = user_interface_interactive_get_next_valid_player(&iter_index))
            {
                s_player_configuration const * player_data = user_interface_interactive_session_get_player_data(player_index);
                if (player_data != NULL && player_data->client.player_xuid == m_selected_player_xuid)
                {
                    selected_player_index = *player_index;
                    break;
                }
            }
        }

        if (user_interface_interactive_session_is_player_valid(&selected_player_index))
        {
            s_user_interface_session_player_index party_player_indices[16];
            long party_player_count = 0;
            if (user_interface_interactive_session_get_party_player_indices(
                &selected_player_index,
                _life_cycle_session_type_squad,
                party_player_indices,
                &party_player_count))
            {
                for (long i = 0; i < party_player_count; i++)
                {
                    s_player_configuration const * player_data = user_interface_interactive_session_get_player_data(&party_player_indices[i]);
                    if (player_data != NULL)
                    {
                        m_players[m_player_count++] = *player_data;
                    }
                }
            }

            qsort_elements(m_players.begin(), m_player_count, sizeof(s_player_configuration), compare_players_sort, NULL);
        }
    }
}

bool c_roster_party_list_data_component::compare_players_sort(void const * a, void const * b, void const * context)
{
    s_player_configuration const * player_b;
    {
        long diff;
        {
            s_player_configuration const * player_a = static_cast<s_player_configuration const *>(a);
            player_b = static_cast<s_player_configuration const *>(b);
            diff = static_cast<long>(player_a->host.team_index) - static_cast<long>(player_b->host.team_index);
            if (diff == 0) { diff = ustrnicmp(player_a->host.name, player_b->host.name, 16); }
            return diff > 0;
        }
    }
}
