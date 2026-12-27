#ifndef __ACTIVE_ROSTER_SQUAD_LIST_DATA_COMPONENT_H__
#define __ACTIVE_ROSTER_SQUAD_LIST_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\active_roster_list_data_component.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_active_roster_squad_list_data_component :
    public c_cui_object_component
{
public:
    c_active_roster_squad_list_data_component(void);
    c_active_roster_squad_list_data_component(c_active_roster_squad_list_data_component const & other);

    c_active_roster_list_data_component * get_active_roster_list_data(void) const
    {
        return m_active_roster_list_data;
    }

    void set_active_roster_list_data(c_active_roster_list_data_component * active_roster_list_data)
    {
        m_active_roster_list_data = active_roster_list_data;
    }

    long get_active_roster_list_item_index(void) const
    {
        return m_active_roster_list_item_index;
    }

    void set_active_roster_list_item_index(long active_roster_list_item_index)
    {
        m_active_roster_list_item_index = active_roster_list_item_index;
    }

    long get_player_count(void) const
    {
        return m_session_status_data.game_details.player_count;
    }

    wchar_t const * get_player_name(long player_index) const
    {
        s_network_session_status_data_player const * player_information = get_player_information(player_index);
        return player_information != NULL ? (*reinterpret_cast<s_player_configuration const *>(player_information->m_pad_09 + (0x10 - 0x09))).host.name : NULL;
    }

    bool get_player_emblem_info(long player_index, s_emblem_info * out_emblem_info) const;
    bool get_player_bitmap_tint_color(long player_index, argb_color * out_tint_color) const;
    bool get_player_text_tint_color(long player_index, argb_color * out_tint_color) const;

    c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> get_activity(void) const
    {
        return *reinterpret_cast<c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> const *>(&m_session_status_data.game_details.m_pad_07[0]);
    }

    c_enum<e_session_game_mode, unsigned char, 0, 5> get_session_game_mode(void) const
    {
        return *reinterpret_cast<c_enum<e_session_game_mode, unsigned char, 0, 5> const *>(&m_session_status_data.game_details.m_pad_07[2]);
    }

    c_enum<e_network_game_type, unsigned char, 0, k_network_game_type_count> get_network_game_type(void) const
    {
        return *reinterpret_cast<c_enum<e_network_game_type, unsigned char, 0, k_network_game_type_count> const *>(&m_session_status_data.game_details.m_pad_07[1]);
    }

    c_enum<e_network_session_quality, unsigned char, 0, k_network_session_quality_count> get_network_session_quality(void) const
    {
        return _network_session_quality_unknown;
    }

    wchar_t const * get_playlist_name(void) const
    {
        return m_playlist_name.get_string();
    }

    c_enum<e_game_engine_type, unsigned char, 0, k_game_engine_type_count, s_game_engine_type_string_resolver> get_game_engine_type(void) const
    {
        return m_session_status_data.game_details.game_data.game_engine_type;
    }

    wchar_t const * get_game_variant_name(void) const
    {
        return m_session_status_data.game_details.game_data.game_variant_name;
    }

    long get_campaign_id(void) const
    {
        return m_session_status_data.game_details.game_data.campaign_id;
    }

    c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> get_campaign_difficulty_level(void) const
    {
        return m_session_status_data.game_details.game_data.campaign_difficulty_level;
    }

    long get_map_id(void) const
    {
        return m_session_status_data.game_details.game_data.map_id;
    }

    wchar_t const * get_map_name(void) const
    {
        return m_map_name.get_string();
    }

    wchar_t const * get_map_variant_name(void) const
    {
        return m_session_status_data.game_details.game_data.map_variant_name;
    }

    wchar_t const * get_film_name(void) const
    {
        return m_session_status_data.game_details.film_name;
    }

    bool get_has_teams(void) const
    {
        return m_session_status_data.game_details.game_data.has_teams;
    }

    short get_team_count(void) const
    {
        return 2;
    }

    short get_target_score(void) const
    {
        return m_session_status_data.game_details.game_data.target_score;
    }

    short get_current_score(void) const
    {
        return m_session_status_data.game_details.game_data.current_score;
    }

    long get_game_engine_timer_type(void) const
    {
        return m_session_status_data.game_details.game_data.game_engine_timer_type;
    }

    long get_game_engine_timer_seconds(void) const
    {
        return m_session_status_data.game_details.game_data.game_engine_timer_seconds;
    }

    bool is_valid(void) const
    {
        return m_valid;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    static bool compare_players_sort(void const * player_a_pointer, void const * player_b_pointer, void const * context);

    s_network_session_status_data_player const * get_player_information(long player_index) const
    {
        return (player_index >= 0 && player_index < get_player_count()) ?
            &m_session_status_data.game_details.players[player_index] :
            NULL;
    }

    c_active_roster_list_data_component * m_active_roster_list_data;    // 0x0038
    long m_active_roster_list_item_index;                               // 0x003C
    bool m_valid;                                                       // 0x0040
    s_network_session_status_data m_session_status_data;                // 0x0048
    c_static_wchar_string<16> m_playlist_name;                          // 0x12B8
    c_static_wchar_string<32> m_map_name;                               // 0x12D8
};
typedef char c_active_roster_squad_list_data_component_size_check[sizeof(c_active_roster_squad_list_data_component) == 0x1318 ? 1 : -1];

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_squad_list_data_component.h"

inline bool c_active_roster_squad_list_data_component::get_player_emblem_info(long player_index, s_emblem_info * out_emblem_info) const
{
    assert_tag_debug_untracked_jul_11_2011(102, out_emblem_info);
    s_network_session_status_data_player const * player_information = get_player_information(player_index);
    return player_information != NULL && (*out_emblem_info = (*reinterpret_cast<s_player_configuration const *>(player_information->m_pad_09 + (0x10 - 0x09))).client.appearance.emblem_info, true);
}

inline bool c_active_roster_squad_list_data_component::get_player_bitmap_tint_color(long player_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(113, out_tint_color);
    s_network_session_status_data_player const * player_information = get_player_information(player_index);
    bool result = false;
    if (player_information != NULL)
    {
        if (m_session_status_data.game_details.game_data.has_teams &&
            (*reinterpret_cast<s_player_configuration const *>(player_information->m_pad_09 + (0x10 - 0x09))).host.team_index != _multiplayer_team_none)
        {
            cui_color_preset_get_team_bitmap_tint(NULL, (*reinterpret_cast<s_player_configuration const *>(player_information->m_pad_09 + (0x10 - 0x09))).host.team_index, out_tint_color);
        }
        else
        {
            s_player_appearance const * appearance = &(*reinterpret_cast<s_player_configuration const *>(player_information->m_pad_09 + (0x10 - 0x09))).client.appearance;
            cui_color_preset_get_player_bitmap_tint(appearance->change_color_index[0], out_tint_color);
        }
        result = true;
    }
    return result;
}

inline bool c_active_roster_squad_list_data_component::get_player_text_tint_color(long player_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(144, out_tint_color);
    s_network_session_status_data_player const * player_information = get_player_information(player_index);
    bool result = false;
    if (player_information != NULL)
    {
        if (m_session_status_data.game_details.game_data.has_teams &&
            (*reinterpret_cast<s_player_configuration const *>(player_information->m_pad_09 + (0x10 - 0x09))).host.team_index != _multiplayer_team_none)
        {
            cui_color_preset_get_team_text_tint(NULL, (*reinterpret_cast<s_player_configuration const *>(player_information->m_pad_09 + (0x10 - 0x09))).host.team_index, out_tint_color);
        }
        else
        {
            s_player_appearance const * appearance = &(*reinterpret_cast<s_player_configuration const *>(player_information->m_pad_09 + (0x10 - 0x09))).client.appearance;
            cui_color_preset_get_player_text_tint(appearance->change_color_index[0], out_tint_color);
        }
        result = true;
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ACTIVE_ROSTER_SQUAD_LIST_DATA_COMPONENT_H__

