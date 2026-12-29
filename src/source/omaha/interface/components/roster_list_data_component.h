#ifndef __ROSTER_LIST_DATA_COMPONENT_H__
#define __ROSTER_LIST_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_voice.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/roster_list_data_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_roster_list_data_component :
    public c_cui_object_component
{
public:
    enum e_item_type
    {
        _item_type_player = 0,
        _item_type_searching_for_player = 1,
        _item_type_player_found = 2,
        _item_type_locally_joinable = 3,
        _item_type_anonymous_opponent = 4,
        k_item_type_count = 5
    };

    enum e_status
    {
        _status_normal = 0,
        _status_error = 1,
        k_status_count = 2
    };

    struct s_item
    {
        e_item_type type; // 0x00
        long sort_order_pad; // 0x04
        struct
        {
            e_status status; // 0x08
            s_player_identifier identifier; // 0x0C
            bool identifier_valid; // 0x14
            s_player_configuration configuration; // 0x18
            bool configuration_valid; // 0x100
            argb_color base_text_tint_color; // 0x104
            argb_color base_bitmap_tint_color; // 0x114
            argb_color team_text_tint_color; // 0x124
            argb_color team_bitmap_tint_color; // 0x134
            long skill; // 0x144
            long experience; // 0x148
            long machine_index; // 0x14C
            long join_sequence_number; // 0x150
            unsigned __int64 party_nonce; // 0x158
            e_multiplayer_team host_team; // 0x160
            e_controller_index controller_index; // 0x164
            e_user_interface_voice_state voice_state; // 0x168
            bool is_party_leader; // 0x16C
            long sort_grouping_skill; // 0x170
            long sort_grouping_experience; // 0x174
        } player;
    };

    c_roster_list_data_component(void);
    c_roster_list_data_component(c_roster_list_data_component const & other);

    c_team_switch_request_manager * get_team_switch_requestor(void)
    {
        return &m_team_switch_requestor;
    }
    e_multiplayer_team get_controller_desired_team(e_controller_index controller_index) const;
    bool request_controller_team_switch_prev(e_controller_index controller_index)
    {
        return m_team_switch_requestor.request_team_switch_prev(
            controller_index,
            get_milliseconds(),
            get_controller_desired_team(controller_index));
    }
    bool request_controller_team_switch_next(e_controller_index controller_index)
    {
        return m_team_switch_requestor.request_team_switch_next(
            controller_index,
            get_milliseconds(),
            get_controller_desired_team(controller_index));
    }

    long get_team_switch_duration(void) const
    {
        return m_team_switch_requestor.get_window_milliseconds();
    }
    void set_team_switch_duration(long duration)
    {
        m_team_switch_requestor.set_window_milliseconds(duration);
    }
    bool get_show_skill(void) const
    {
        return m_show_skill;
    }
    void set_show_skill(bool show_skill)
    {
        m_show_skill = show_skill;
    }
    long get_player_count(void) const
    {
        return m_player_count;
    }
    long get_item_count(void) const
    {
        return m_item_count;
    }
    c_enum<e_item_type, unsigned char, _item_type_player, k_item_type_count> get_item_type(long item_index) const
    {
        return c_enum<e_item_type, unsigned char, _item_type_player, k_item_type_count>(m_items[item_index].type);
    }
    c_cui_string_id get_item_type_string(long item_index) const;
    s_player_configuration const * get_player_configuration(long item_index) const;
    bool get_emblem_info(long item_index, s_emblem_info * out_emblem_info) const;
    bool get_player_identifier(long item_index, s_player_identifier * out_player_identifier) const;
    bool is_player_item(long item_index) const
    {
        return m_items[item_index].type == _item_type_player;
    }
    bool is_searching_for_player_item(long item_index) const
    {
        return m_items[item_index].type == _item_type_player_found;
    }
    bool is_player_found_item(long item_index) const
    {
        return m_items[item_index].type == _item_type_searching_for_player;
    }
    bool is_locally_joinable_item(long item_index) const
    {
        return m_items[item_index].type == _item_type_locally_joinable;
    }
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> get_player_team(long item_index) const
    {
        return m_items[item_index].player.configuration.host.team_index;
    }
    bool is_player_switching_teams(long item_index) const;
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> get_player_desired_team(long item_index) const;
    void get_player_base_text_tint_color(long item_index, argb_color * out_tint_color) const
    {
        assert_tag_debug_untracked_jul_11_2011(293, out_tint_color);
        *out_tint_color = m_items[item_index].player.base_text_tint_color;
    }
    void get_player_base_bitmap_tint_color(long item_index, argb_color * out_tint_color) const
    {
        assert_tag_debug_untracked_jul_11_2011(302, out_tint_color);
        *out_tint_color = m_items[item_index].player.base_bitmap_tint_color;
    }
    void get_player_team_text_tint_color(long item_index, argb_color * out_tint_color) const
    {
        assert_tag_debug_untracked_jul_11_2011(311, out_tint_color);
        *out_tint_color = m_items[item_index].player.team_text_tint_color;
    }
    void get_player_team_bitmap_tint_color(long item_index, argb_color * out_tint_color) const
    {
        assert_tag_debug_untracked_jul_11_2011(320, out_tint_color);
        *out_tint_color = m_items[item_index].player.team_bitmap_tint_color;
    }
    void get_player_text_tint_color(long item_index, argb_color * out_tint_color) const
    {
        if (m_show_team_tint_colors)
        {
            get_player_team_text_tint_color(item_index, out_tint_color);
        }
        else
        {
            get_player_base_text_tint_color(item_index, out_tint_color);
        }
    }
    void get_player_bitmap_tint_color(long item_index, argb_color * out_tint_color) const
    {
        if (m_show_team_tint_colors)
        {
            get_player_team_bitmap_tint_color(item_index, out_tint_color);
        }
        else
        {
            get_player_base_bitmap_tint_color(item_index, out_tint_color);
        }
    }
    c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> get_player_emblem_flags(long item_index) const
    {
        return m_items[item_index].player.configuration.client.appearance.emblem_info.emblem_info_flags;
    }
    long get_player_foreground_emblem_index(long item_index) const
    {
        return m_items[item_index].player.configuration.client.appearance.emblem_info.foreground_emblem_index;
    }
    long get_player_background_emblem_index(long item_index) const
    {
        return m_items[item_index].player.configuration.client.appearance.emblem_info.background_emblem_index;
    }
    void get_player_primary_emblem_color(long item_index, argb_color * out_color) const;
    void get_player_secondary_emblem_color(long item_index, argb_color * out_color) const;
    void get_player_background_emblem_color(long item_index, argb_color * out_color) const;
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_player_controller_index(long item_index) const
    {
        return c_enum<e_controller_index, short, k_no_controller, k_any_controller>(m_items[item_index].player.controller_index);
    }
    c_enum<e_user_interface_voice_state, char, _user_interface_voice_state_none, k_user_interface_voice_state_count> get_player_voice_state(long item_index) const
    {
        return c_enum<e_user_interface_voice_state, char, _user_interface_voice_state_none, k_user_interface_voice_state_count>(m_items[item_index].player.voice_state);
    }
    bool get_player_voice_present(long item_index) const
    {
        return m_items[item_index].player.voice_state != _user_interface_voice_state_none;
    }
    bool get_player_voice_absent(long item_index) const
    {
        return m_items[item_index].player.voice_state == _user_interface_voice_state_none;
    }
    bool is_player_voice_quiet(long item_index) const
    {
        return m_items[item_index].player.voice_state == _user_interface_voice_state_quiet;
    }
    bool is_player_voice_speaking(long item_index) const
    {
        return m_items[item_index].player.voice_state == _user_interface_voice_state_speaking;
    }
    bool is_player_voice_in_private_chat(long item_index) const
    {
        return m_items[item_index].player.voice_state == _user_interface_voice_state_away_in_private_chat;
    }
    c_enum<e_status, unsigned char, _status_normal, k_status_count> get_player_status(long item_index) const
    {
        return c_enum<e_status, unsigned char, _status_normal, k_status_count>(m_items[item_index].player.status);
    }
    bool is_player_status_error(long item_index) const
    {
        return m_items[item_index].player.status == _status_error;
    }
    long get_player_experience(long item_index) const;
    long get_player_skill(long item_index) const;
    bool is_player_registered_bungienet_user(long item_index) const;
    bool is_player_bungie_pro_member(long item_index) const;
    bool is_player_bungie_staff(long item_index) const;
    long get_player_background_bitmap_frame(long item_index) const;
    bool get_player_bungienet_user_community0(long item_index) const;
    bool get_player_bungienet_user_community1(long item_index) const;
    bool get_player_bungienet_user_community2(long item_index) const;
    c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> get_player_model_choice(long item_index) const
    {
        return m_items[item_index].player.configuration.client.appearance.player_model_choice;
    }
    c_cui_string_id get_player_model_choice_string(long item_index) const;
    wchar_t const * get_player_name(long item_index) const
    {
        return m_items[item_index].player.configuration.host.name;
    }
    wchar_t const * get_player_service_tag(long item_index) const
    {
        return m_items[item_index].player.configuration.client.appearance.service_tag;
    }
    unsigned __int64 get_player_xuid(long item_index) const
    {
        return m_items[item_index].player.configuration.client.player_xuid;
    }
    long get_player_ringspeak_bitmap_frame(long item_index) const;
    bool get_player_ringspeak_bitmap_visible(long item_index) const
    {
        return get_player_ringspeak_bitmap_frame(item_index) != NONE;
    }
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const
    {
        return c_enum<e_controller_index, short, k_no_controller, k_any_controller>(m_controller_index);
    }
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
    {
        m_controller_index = controller_index;
    }
    bool is_player_arena_unavailable(long item_index) const;
    bool is_player_arena_statistics_available(long item_index) const;
    bool is_player_arena_tier_available(long item_index) const;
    bool is_player_arena_day_rating_progress_available(long item_index) const;
    bool is_player_arena_day_rating_available(long item_index) const;
    long get_player_arena_tier(long item_index) const;
    long get_player_arena_day_rating_progress(long item_index) const;
    long get_player_arena_day_rating_progress_max(long item_index) const;
    long get_player_arena_day_rating(long item_index) const;
    c_enum<e_player_grade, char, -1, 21> get_player_grade(long item_index) const
    {
        return m_items[item_index].player.configuration.client.player_grade;
    }
    c_enum<e_player_sub_grade, char, -1, 5> get_player_sub_grade(long item_index) const
    {
        return m_items[item_index].player.configuration.client.player_sub_grade;
    }
    bool get_recent_grade_advancement(long item_index) const
    {
        return m_items[item_index].player.configuration.client.flags.test(_player_configuration_from_client_recently_advanced_grades_bit);
    }
    bool get_recent_sub_grade_advancement(long item_index) const
    {
        return m_items[item_index].player.configuration.client.flags.test(_player_configuration_from_client_recently_advanced_sub_grades_bit);
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items_for_configuring_match_anonymous_opponents(c_cui_update_context * update_context);
    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    static bool squad_item_compare_sort(void const * first, void const * second, void const * context);
    static bool group_item_compare_sort(void const * first, void const * second, void const * context);
    s_item * add_item(
        c_cui_update_context * update_context,
        e_item_type item_type,
        s_player_identifier const * player_identifier,
        s_player_configuration const * player_configuration,
        e_controller_index controller_index,
        e_user_interface_voice_state voice_state,
        e_status status);
    void update_item_with_interactive_session_state(s_item * item);
    void update_item_with_group_session_state(s_item * item);
    void update_locally_joinable_items(void);
    void update_matchmaking_items(void);
    void update_sort_grouping(void);
    bool players_in_same_party_and_team(s_item const * first, s_item const * second) const
    {
        assert_tag_debug_untracked_jul_11_2011(602, first);
        assert_tag_debug_untracked_jul_11_2011(603, first->type == _item_type_player);
        assert_tag_debug_untracked_jul_11_2011(604, second);
        assert_tag_debug_untracked_jul_11_2011(605, second->type == _item_type_player);
        bool result = first->player.party_nonce == second->player.party_nonce;
        if (m_sort_by_team)
        {
            result &= first->player.configuration.host.team_index == second->player.configuration.host.team_index;
        }
        return result;
    }

    bool m_sort_by_team; // 0x38
    bool m_show_team_tint_colors; // 0x39
    bool m_show_skill; // 0x3A
    unsigned char m_pad_3B[5];
    s_static_array<s_item, 16> m_items; // 0x40
    long m_item_count; // 0x17C0
    long m_player_count; // 0x17C4
    long m_matchmaking_found_count; // 0x17C8
    long m_matchmaking_searching_count; // 0x17CC
    c_team_switch_request_manager m_team_switch_requestor; // 0x17D0
    e_controller_index m_controller_index; // 0x17F4
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_roster_list_data_component ** out_roster_list_data)
{
    assert_tag_debug_untracked_jul_11_2011(624, property_value);
    assert_tag_debug_untracked_jul_11_2011(625, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(626, out_roster_list_data);
    *out_roster_list_data = cui_dynamic_cast<c_roster_list_data_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_roster_list_data_component * value)
{
    assert_tag_debug_untracked_jul_11_2011(636, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ROSTER_LIST_DATA_COMPONENT_H__
