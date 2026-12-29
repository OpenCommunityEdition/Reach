#ifndef __PARTY_DETAILS_COMPONENTS_H__
#define __PARTY_DETAILS_COMPONENTS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_party_details.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

struct s_network_session_status_data_optional_game_details
{
    c_static_wchar_string<16> film_name;                                                                // 0x0000
    bool film_name_truncated;                                                                           // 0x0020
    short player_count;                                                                                 // 0x0022
    s_static_array<s_network_session_status_data_player, k_network_maximum_players_per_session> players; // 0x0028
    s_network_session_status_game_data game_data;                                                       // 0x0FA8
};

class c_party_details_pipe_component :
    public c_screen_pipe_component
{
public:
    c_party_details_pipe_component(void);

    c_cui_party_details_pipe * get_pipe(void) const;

protected:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

class c_party_details_pipe_client_component :
    public c_screen_pipe_client_component
{
public:
    c_cui_party_details_pipe * get_pipe(void) const;

protected:
    c_party_details_pipe_client_component(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);
};

class c_party_details_pipe_writer_component :
    public c_party_details_pipe_client_component
{
public:
    c_party_details_pipe_writer_component(void);

    unsigned __int64 get_xuid(void) const
    {
        return m_xuid;
    }

    void set_xuid(unsigned __int64 xuid)
    {
        m_xuid = xuid;
    }

    s_player_identifier const & get_player_identifier(void) const
    {
        return m_player_identifier;
    }

    void set_player_identifier(s_player_identifier const & player_identifier)
    {
        m_player_identifier = player_identifier;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    unsigned __int64 m_xuid;
    s_player_identifier m_player_identifier;
};

class c_party_details_data_component :
    public c_party_details_pipe_client_component
{
public:
    c_party_details_data_component(void);

    bool is_valid(void) const
    {
        return m_parameters.is_valid();
    }

    long get_player_count(void) const
    {
        return m_parameters.is_valid() ? get_optional_game_details().player_count : 0;
    }

    wchar_t const * get_player_name(long player_index) const
    {
        return (*reinterpret_cast<s_player_configuration const *>(get_player(player_index).m_pad_09 + (0x10 - 0x09))).host.name;
    }

    s_emblem_info const & get_player_emblem_info(long player_index) const
    {
        return (*reinterpret_cast<s_player_configuration const *>(get_player(player_index).m_pad_09 + (0x10 - 0x09))).client.appearance.emblem_info;
    }

    argb_color get_player_bitmap_tint_color(long player_index) const;
    argb_color get_player_text_tint_color(long player_index) const;

    wchar_t const * get_game_variant_name(void) const
    {
        return m_game_variant_name.get_string();
    }

    wchar_t const * get_map_variant_name(void) const
    {
        return m_map_variant_name.get_string();
    }

    wchar_t const * get_film_name(void) const
    {
        return m_film_name.get_string();
    }

    wchar_t const * get_playlist_name(void) const
    {
        return m_playlist_name.get_string();
    }

    wchar_t const * get_map_name(void) const
    {
        return m_map_name.get_string();
    }

    c_enum<e_network_game_privacy, unsigned char, 0, k_network_game_privacy_count> get_network_game_privacy(void) const
    {
        return get_game_details().privacy_mode.get_game_privacy();
    }

    c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> get_activity(void) const
    {
        return *reinterpret_cast<c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> const *>(&get_game_details().m_pad_07[0]);
    }

    c_enum<e_session_game_mode, unsigned char, 0, 5> get_session_game_mode(void) const
    {
        return *reinterpret_cast<c_enum<e_session_game_mode, unsigned char, 0, 5> const *>(&get_game_details().m_pad_07[2]);
    }

    c_enum<e_network_game_type, unsigned char, 0, k_network_game_type_count> get_network_game_type(void) const
    {
        return *reinterpret_cast<c_enum<e_network_game_type, unsigned char, 0, k_network_game_type_count> const *>(&get_game_details().m_pad_07[1]);
    }

    c_enum<e_game_engine_type, unsigned char, 0, k_game_engine_type_count, s_game_engine_type_string_resolver> get_game_engine_type(void) const
    {
        return get_game_data().game_engine_type;
    }

    long get_campaign_id(void) const
    {
        return get_game_data().campaign_id;
    }

    c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> get_campaign_difficulty_level(void) const
    {
        return get_game_data().campaign_difficulty_level;
    }

    long get_map_id(void) const
    {
        return get_game_data().map_id;
    }

    bool get_has_teams(void) const
    {
        return get_game_data().has_teams;
    }

    short get_target_score(void) const
    {
        return get_game_data().target_score;
    }

    short get_current_score(void) const
    {
        return get_game_data().current_score;
    }

    long get_game_engine_timer_type(void) const
    {
        return get_game_data().game_engine_timer_type;
    }

    long get_game_engine_timer_seconds(void) const
    {
        return get_game_data().game_engine_timer_seconds;
    }

    template<typename t_value, t_value (c_party_details_data_component::*t_getter)(void) const>
    bool try_get_by_out_pointer(t_value * out_pointer) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/party_details_components.h"
        assert_decomp(out_pointer, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 171);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        bool result = false;
        if (m_parameters.is_valid())
        {
            *out_pointer = (this->*t_getter)();
            result = true;
        }
        return result;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    s_network_session_status_data_player const & get_player(long player_index) const
    {
        return get_optional_game_details().players[player_index];
    }

    s_network_session_status_data_optional_game_details const & get_optional_game_details(void) const
    {
        return *reinterpret_cast<s_network_session_status_data_optional_game_details const *>(get_game_details().m_optional_game_details);
    }

    s_network_session_status_data_optional_game_details & get_optional_game_details(void)
    {
        return *reinterpret_cast<s_network_session_status_data_optional_game_details *>(get_game_details().m_optional_game_details);
    }

    s_network_session_status_data_game_details const & get_game_details(void) const
    {
        return m_parameters.get_network_session_status_data().game_details;
    }

    s_network_session_status_data_game_details & get_game_details(void)
    {
        return m_parameters.get_network_session_status_data().game_details;
    }

    s_network_session_status_game_data const & get_game_data(void) const
    {
        return get_optional_game_details().game_data;
    }

    c_cui_party_details_parameters m_parameters;        // 0x0040
    c_static_wchar_string<32> m_map_name;               // 0x12C8
    c_static_wchar_string<19> m_playlist_name;          // 0x1308
    c_static_wchar_string<19> m_game_variant_name;      // 0x132E
    c_static_wchar_string<19> m_map_variant_name;       // 0x1354
    c_static_wchar_string<19> m_film_name;              // 0x137A
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_cui_party_details_pipe * c_party_details_pipe_component::get_pipe(void) const
{
    return static_cast<c_cui_party_details_pipe *>(c_screen_pipe_component::get_pipe());
}

inline c_cui_party_details_pipe * c_party_details_pipe_client_component::get_pipe(void) const
{
    c_party_details_pipe_component const * pipe_component =
        cui_dynamic_cast<c_party_details_pipe_component const *>(get_pipe_component());
    return (pipe_component != NULL) ? pipe_component->get_pipe() : NULL;
}

#endif // __PARTY_DETAILS_COMPONENTS_H__

