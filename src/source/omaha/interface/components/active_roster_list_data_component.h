#ifndef __ACTIVE_ROSTER_LIST_DATA_COMPONENT_H__
#define __ACTIVE_ROSTER_LIST_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "blamlib\player_grades.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_configuration.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_voice.h"
#include "omaha\networking\logic\network_active_roster.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum e_queried_player_hopper_lsp_statistics_flags
{
    _queried_player_hopper_lsp_statistics_valid_bit = 0,
    _queried_player_hopper_lsp_statistics_available_bit = 1,
    _queried_player_hopper_lsp_statistics_day_rating_available_bit = 2,
    _queried_player_hopper_lsp_statistics_tier_available_bit = 3,
    k_queried_player_hopper_lsp_statistics_flags_count = 4
};

/* ---------- definitions */

struct s_queried_player_hopper_lsp_statistics
{
    union
    {
        struct
        {
    c_flags_no_init<e_queried_player_hopper_lsp_statistics_flags, unsigned char, k_queried_player_hopper_lsp_statistics_flags_count> flags; // 0x00
    unsigned char reserved_01[7];
        };
        struct
        {
            unsigned short m_pad_before_hopper;
            unsigned short hopper_identifier; // 0x02
            short day; // 0x04
        };
    };
    long day_rating_progress;                               // 0x08
    union
    {
    unsigned char reserved_0C[4];
        long qual_season;
    };
    long day_rating_progress_max;                           // 0x10
    union
    {
    unsigned char reserved_14[4];
        long req_for_tier;
    };
    short tier;                                             // 0x18
    union
    {
    unsigned char reserved_1A[2];
        short tier_percentile;
    };
    long day_rating;                                        // 0x1C
};

struct s_queried_player_statistics
{
    unsigned char reserved_00[0x1C];
    s_queried_player_hopper_lsp_statistics hopper_lsp_statistics; // 0x1C
};

struct s_online_party_user
{
    unsigned __int64 xuid;
    unsigned char user_data[0x78 - 8];
};

struct s_online_party
{
    long user_count;
    s_static_array<s_online_party_user, 32> users;
};

#include "omaha\networking\logic\network_search.h"

struct s_squad_player_sort_data
{
    s_squad_player_sort_data(bool show_teams);

    s_player_identifier leader_identifier;                  // 0x00
    e_multiplayer_team leader_team;                         // 0x08
    bool show_teams;                                        // 0x0C
};

class c_active_roster_list_data_component :
    public c_cui_object_component
{
public:
    static long const k_default_team_switch_duration = 1500;
    static unsigned int const k_max_section_header_count = 2;
    static unsigned int const k_max_header_count = 102;
    static unsigned int const k_max_player_count = 117;
    static unsigned int const k_max_separator_count = 101;
    static unsigned int const k_max_item_count = 320;

    enum e_player_status_bitmap_frame
    {
        _player_status_bitmap_frame_none = -1,
        _player_status_bitmap_frame_controller_0 = 0,
        _player_status_bitmap_frame_controller_1 = 1,
        _player_status_bitmap_frame_controller_2 = 2,
        _player_status_bitmap_frame_controller_3 = 3,
        _player_status_bitmap_frame_voice_quiet = 4,
        _player_status_bitmap_frame_voice_speaking = 5,
        _player_status_bitmap_frame_voice_away_in_private_chat = 6,
        _player_status_bitmap_frame_voice_muted = 7,
        _player_status_bitmap_frame_invite_rejected = 8,
        _player_status_bitmap_frame_invite_sent = 9,
        _player_status_bitmap_frame_joinable = 10,
        _player_status_bitmap_frame_online_away = 11,
        _player_status_bitmap_frame_online_busy = 12,
        k_player_status_bitmap_frame_count = 13
    };

    class c_section_header
    {
    public:
        enum e_type
        {
            _type_squad = 0,
            _type_other = 1,
            k_type_count = 2
        };

        c_section_header(e_type type);
        e_type get_type(void) const
        {
            return m_type;
        }

    private:
        c_enum<e_type, char, _type_squad, k_type_count> m_type;
    };

    class c_session_details
    {
    public:
        c_session_details(void);
        c_session_details(long player_count, long max_player_count, e_gui_game_mode activity);
        c_session_details(s_network_session_status_data const & network_squad_status_data);

        void update_from_network_squad_status_data(s_network_session_status_data const * network_squad_satus_data);
        void update_from_lsp_presence_data(s_lsp_presence_player_query_player_response_data const * lsp_presence_data);
        void update_slot_counts_from_lsp_presence_data(s_lsp_presence_player_query_player_response_data const * lsp_presence_data);

        long get_player_count(void) const { return m_player_count; }
        long get_max_player_count(void) const { return m_max_player_count; }
        e_gui_game_mode get_activity(void) const { return m_activity; }
        e_network_game_privacy get_privacy(void) const { return m_privacy; }
        e_map_id get_map_id(void) const { return m_map_id; }
        wchar_t const * get_map_name(void) const { return m_map_name; }
        bool get_has_teams(void) const { return m_has_teams; }
        e_session_game_mode get_session_game_mode(void) const { return m_session_game_mode; }

    private:
        void update_map_name(void);

        long m_player_count;                    // 0x00
        long m_max_player_count;                // 0x04
        e_gui_game_mode m_activity;             // 0x08
        e_network_game_privacy m_privacy;       // 0x0C
        e_map_id m_map_id;                      // 0x10
        c_static_wchar_string<32> m_map_name;   // 0x14
        bool m_has_teams;                       // 0x54
        e_session_game_mode m_session_game_mode;// 0x58
    };

    class c_live_presence
    {
    public:
        c_live_presence(void);
        c_live_presence(unsigned long title_id);
        c_live_presence(s_network_active_roster_player_live_presence const & live_presence);
        wchar_t const * get_presence(void) const { return m_data.presence; }

        s_network_active_roster_player_live_presence m_data;
    };

    class c_player;

    class c_header
    {
    public:
        enum e_type
        {
            _type_local_squad = 0,
            _type_live_friends = 1,
            _type_live_party = 2,
            _type_system_link_squad = 3,
            k_type_count = 4
        };

        enum e_flags
        {
            _flag_in_game_bit = 0,
            _flag_joinable_bit = 1,
            _flag_network_compatible_bit = 2,
            _flag_session_details_valid_bit = 3,
            k_flags_count = 4
        };

        c_header(e_type type, long player_count, long max_player_count, e_gui_game_mode activity);
        c_header(e_type type, s_network_active_roster_player const & network_active_roster_player, bool is_join_target);
        c_header(s_network_session_status_data const & network_squad_status_data, long system_link_available_squad_index);

        void update_from_network_squad_status_data(s_network_session_status_data const * network_squad_status_data);
        void update_from_lsp_presence_data(s_lsp_presence_player_query_player_response_data const * lsp_presence_data);
        void update_slot_counts_from_lsp_presence_data(s_lsp_presence_player_query_player_response_data const * lsp_presence_data);

        e_type get_type(void) const { return m_type; }
        bool is_network_compatible(void) const { return m_flags.test(_flag_network_compatible_bit); }
        bool is_joinable(void) const { return m_flags.test(_flag_joinable_bit); }
        bool get_session_details_valid(void) const { return m_flags.test(_flag_session_details_valid_bit); }
        unsigned long get_title_id(void) const { return m_live_presence.m_data.title_id; }
        wchar_t const * get_presence(void) const
        {
            return reinterpret_cast<wchar_t const *>(
                reinterpret_cast<unsigned char const *>(&m_live_presence) - (-0x0C));
        }
        s_network_active_roster_player_live_presence const * get_live_presence(void) const { return &m_live_presence.m_data; }
        long get_player_count(void) const { return m_session_details.get_player_count(); }
        long get_max_player_count(void) const { return m_session_details.get_max_player_count(); }
        e_network_game_privacy get_privacy(void) const { return m_session_details.get_privacy(); }
        e_gui_game_mode get_activity(void) const { return m_session_details.get_activity(); }
        long get_map_id(void) const { return m_session_details.get_map_id(); }
        wchar_t const * get_map_name(void) const { return m_session_details.get_map_name(); }
        bool get_has_teams(void) const { return m_session_details.get_has_teams(); }
        e_session_game_mode get_session_game_mode(void) const { return m_session_details.get_session_game_mode(); }
        long get_system_link_available_squad_index(void) const
        {
            return (m_type == _type_system_link_squad) ? m_system_link_available_squad_index : NONE;
        }
        long get_network_active_roster_absolute_player_index(void) const
        {
            return (m_type == _type_live_friends || m_type == _type_live_party) ? m_system_link_available_squad_index : NONE;
        }
        c_player const * get_first_player(void) const { return m_first_player; }
        void set_first_player(c_player const * first_player) { m_first_player = first_player; }
        unsigned int get_displayed_player_count(void) const { return m_displayed_player_count; }
        void increment_displayed_player_count(void) { m_displayed_player_count++; }

    private:
        c_enum<e_type, char, _type_local_squad, k_type_count> m_type;   // 0x00
        c_flags<e_flags, unsigned char, k_flags_count> m_flags;         // 0x01
        long m_system_link_available_squad_index;                       // 0x04
        c_live_presence m_live_presence;                                // 0x08
        c_session_details m_session_details;                            // 0xA0
        c_player const * m_first_player;                                // 0xFC
        unsigned int m_displayed_player_count;                          // 0x100
    };

    class c_player
    {
    public:
        enum e_flags
        {
            _flag_joinable_system_link_bit = 3,
            _flag_has_sent_invite_bit = 5,
            _flag_has_rejected_invite_bit = 8,
            _flag_online_away_bit = 11,
            _flag_online_busy_bit = 12,
            _flag_slot_bit = 19,
            _flag_identifier_valid_bit = 20,
            _flag_appearance_valid_bit = 21,
            _flag_configuration_valid_bit = 22,
            _flag_team_valid_bit = 23,
            _flag_has_error_bit = 24,
            _flag_has_warning_bit = 25,
            _flag_join_target_bit = 26,
            _flag_joinable_bit = 27,
            k_flags_count = 28
        };

        enum e_player_configuration_status
        {
            _player_configuration_status_none = 0,
            _player_configuration_status_full = 1,
            _player_configuration_status_querying = 2,
            k_player_configuration_status_count = 3
        };

        c_player(c_header * header, e_controller_index controller_index);
        c_player(c_header * header, s_network_session_status_data_player const & player_data);
        c_player(
            c_header * header,
            e_user_interface_voice_state voice_state,
            s_network_active_roster_player const & network_active_roster_player,
            s_network_session_status_data_player const * squad_status_player);
        c_player(
            c_header * header,
            e_controller_index controller_index,
            e_user_interface_voice_state voice_state,
            s_player_identifier const * identifier,
            s_player_configuration const * configuration,
            e_multiplayer_team desired_team);

        c_header * get_header(void) { return m_header; }
        c_header const * get_header(void) const { return m_header; }
        long get_network_active_roster_absolute_player_index(void) const;
        bool is_slot(void) const { return m_flags.test(_flag_slot_bit); }
        bool is_appearance_valid(void) const { return m_flags.test(_flag_appearance_valid_bit); }
        bool is_configuration_valid(void) const { return m_flags.test(_flag_configuration_valid_bit); }
        bool is_team_valid(void) const { return m_flags.test(_flag_team_valid_bit); }
        void set_team_valid(bool team_valid) { m_flags.set(_flag_team_valid_bit, team_valid); }
        bool get_has_error(void) const { return m_flags.test(_flag_has_error_bit); }
        void set_has_error(bool has_error) { m_flags.set(_flag_has_error_bit, has_error); }
        bool get_has_warning(void) const { return m_flags.test(_flag_has_warning_bit); }
        void set_has_warning(bool has_warning) { m_flags.set(_flag_has_warning_bit, has_warning); }
        bool is_join_target(void) const { return m_flags.test(_flag_join_target_bit); }
        bool is_joinable(void) const;
        bool get_has_sent_invite(void) const { return m_flags.test(_flag_has_sent_invite_bit); }
        bool get_has_rejected_invite(void) const { return m_flags.test(_flag_has_rejected_invite_bit); }
        bool is_online_away(void) const { return m_flags.test(_flag_online_away_bit); }
        bool is_online_busy(void) const { return m_flags.test(_flag_online_busy_bit); }
        e_controller_index get_controller_index(void) const { return m_controller_index; }
        e_user_interface_voice_state get_voice_state(void) const { return m_voice_state; }
        e_player_configuration_status get_player_configuration_status(void) const { return m_player_configuration_status; }
        s_player_identifier const * get_identifier(void) const { return &m_identifier; }
        s_player_configuration const * get_configuration(void) const { return &m_configuration; }
        wchar_t const * get_name(void) const { return m_configuration.host.name; }
        wchar_t const * get_service_tag(void) const { return is_appearance_valid() ? m_configuration.client.appearance.service_tag : NULL; }
        s_emblem_info const * get_emblem_info(void) const { return is_appearance_valid() ? &m_configuration.client.appearance.emblem_info : NULL; }
        e_multiplayer_team get_team(void) const;
        e_multiplayer_team get_desired_team(void) const;
        long get_background_bitmap_frame(void) const;
        void get_base_bitmap_tint_color(argb_color * out_color) const;
        void get_base_text_tint_color(argb_color * out_color) const;
        void get_team_bitmap_tint_color(argb_color * out_color) const;
        void get_team_text_tint_color(argb_color * out_color) const;
        void get_bitmap_tint_color(argb_color * out_color) const;
        void get_text_tint_color(argb_color * out_color) const;

        bool get_model_choice(c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> * out_model_choice) const
        {
            assert_decomp(out_model_choice, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 702);
            return is_appearance_valid() && ((*out_model_choice = m_configuration.client.appearance.player_model_choice), true);
        }
        bool get_grade(c_enum<e_player_grade, char, k_player_grade_none, 21> * out_grade) const
        {
            assert_decomp(out_grade, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 709);
            return is_appearance_valid() && ((*out_grade = m_configuration.client.player_grade), true);
        }
        bool get_sub_grade(c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count> * out_sub_grade) const
        {
            assert_decomp(out_sub_grade, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 716);
            return is_appearance_valid() && ((*out_sub_grade = m_configuration.client.player_sub_grade), true);
        }
        bool is_registered_bungienet_user(bool * out_registered_bungienet_user) const
        {
            assert_decomp(out_registered_bungienet_user, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 723);
            return is_appearance_valid() && ((*out_registered_bungienet_user = m_configuration.client.bungienet_user_flags.test(_bungienet_user_registered_bit)), true);
        }
        bool is_bungie_pro_member(bool * out_bungie_pro_member) const
        {
            assert_decomp(out_bungie_pro_member, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 732);
            return is_appearance_valid() && ((*out_bungie_pro_member = m_configuration.client.bungienet_user_flags.test(_bungienet_user_pro_member_bit)), true);
        }
        bool is_bungie_staff(bool * out_bungie_staff) const
        {
            assert_decomp(out_bungie_staff, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 741);
            return is_appearance_valid() && ((*out_bungie_staff = m_configuration.client.bungienet_user_flags.test(_bungienet_user_staff_bit)), true);
        }
        bool get_bungienet_user_community0(bool * out_bungienet_user_community0) const
        {
            assert_decomp(out_bungienet_user_community0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 749);
            return is_appearance_valid() && ((*out_bungienet_user_community0 = m_configuration.client.bungienet_user_flags.test(_bungienet_user_community0_bit)), true);
        }
        bool get_bungienet_user_community1(bool * out_bungienet_user_community1) const
        {
            assert_decomp(out_bungienet_user_community1, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 758);
            return is_appearance_valid() && ((*out_bungienet_user_community1 = m_configuration.client.bungienet_user_flags.test(_bungienet_user_community1_bit)), true);
        }
        bool get_bungienet_user_community2(bool * out_bungienet_user_community2) const
        {
            assert_decomp(out_bungienet_user_community2, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 767);
            return is_appearance_valid() && ((*out_bungienet_user_community2 = m_configuration.client.bungienet_user_flags.test(_bungienet_user_community2_bit)), true);
        }
        bool is_arena_unavailable(void) const
        {
            bool result = false;
            s_player_configuration const * player_configuration = get_configuration();
            if (player_configuration != NULL &&
                reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_valid_bit) &&
                !is_arena_statistics_available())
            {
                result = true;
            }
            return result;
        }
        bool is_arena_statistics_available(void) const
        {
            bool result = false;
            s_player_configuration const * player_configuration = get_configuration();
            if (player_configuration != NULL &&
                reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_valid_bit) &&
                reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_available_bit))
            {
                result = true;
            }
            return result;
        }
        bool is_arena_tier_available(void) const
        {
            bool result = false;
            if (is_arena_statistics_available())
            {
                s_player_configuration const * player_configuration = get_configuration();
                assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 851);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_valid_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_valid_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 852)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_available_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 853)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                if (reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_tier_available_bit))
                {
                    result = true;
                }
            }
            return result;
        }
        bool is_arena_day_rating_progress_available(void) const
        {
            bool result = false;
            if (is_arena_statistics_available() && !is_arena_day_rating_available())
            {
                result = true;
            }
            return result;
        }
        bool is_arena_day_rating_available(void) const
        {
            bool result = false;
            if (is_arena_statistics_available())
            {
                s_player_configuration const * player_configuration = get_configuration();
                assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 874);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_valid_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_valid_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 875)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_available_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 876)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                if (reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_day_rating_available_bit))
                {
                    result = true;
                }
            }
            return result;
        }
        long get_arena_tier(void) const
        {
            long result = NONE;
            if (is_arena_tier_available())
            {
                s_player_configuration const * player_configuration = get_configuration();
                assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 910);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_valid_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_valid_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 911)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_available_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 912)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_tier_available_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_tier_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 913)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                result = reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->tier;
            }
            return result;
        }
        long get_arena_day_rating_progress(void) const
        {
            long result = NONE;
            if (is_arena_day_rating_progress_available())
            {
                s_player_configuration const * player_configuration = get_configuration();
                assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 930);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_valid_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_valid_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 931)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_available_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 932)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(!reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_day_rating_available_bit)) && !assert_handle("!player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_day_rating_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 933)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                result = reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->day_rating_progress;
            }
            return result;
        }
        long get_arena_day_rating_progress_max(void) const
        {
            long result = NONE;
            if (is_arena_day_rating_progress_available())
            {
                s_player_configuration const * player_configuration = get_configuration();
                assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 950);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_valid_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_valid_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 951)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_available_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 952)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(!reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_day_rating_available_bit)) && !assert_handle("!player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_day_rating_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 953)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                result = reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->day_rating_progress_max;
            }
            return result;
        }
        long get_arena_day_rating(void) const
        {
            long result = NONE;
            if (is_arena_day_rating_available())
            {
                s_player_configuration const * player_configuration = get_configuration();
                assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 970);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_valid_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_valid_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 971)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_available_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 972)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                do { if (!(reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->flags.test(_queried_player_hopper_lsp_statistics_day_rating_available_bit)) && !assert_handle("player_configuration->client.queried_stats.hopper_lsp_statistics.flags.test(_queried_player_hopper_lsp_statistics_day_rating_available_bit)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 973)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                result = reinterpret_cast<s_queried_player_hopper_lsp_statistics const *>(player_configuration->client.m_data + 0x80)->day_rating;
            }
            return result;
        }
        bool get_recent_grade_advancement(void) const
        {
            bool result = false;
            s_player_configuration const * player_configuration = get_configuration();
            if (player_configuration != NULL)
            {
                result = player_configuration->client.flags.test(_player_configuration_from_client_recently_advanced_grades_bit);
            }
            return result;
        }
        bool get_recent_sub_grade_advancement(void) const
        {
            bool result = false;
            s_player_configuration const * player_configuration = get_configuration();
            if (player_configuration != NULL)
            {
                result = player_configuration->client.flags.test(_player_configuration_from_client_recently_advanced_sub_grades_bit);
            }
            return result;
        }

    private:
        c_header * m_header;                                                                            // 0x00
        c_flags<e_flags, unsigned long, k_flags_count> m_flags;                                         // 0x04
        c_enum<e_controller_index, short, k_no_controller, k_any_controller> m_controller_index;        // 0x08
        c_enum<e_user_interface_voice_state, char, _user_interface_voice_state_none, k_user_interface_voice_state_count> m_voice_state; // 0x0A
        c_enum<e_player_configuration_status, char, _player_configuration_status_none, k_player_configuration_status_count> m_player_configuration_status; // 0x0B
        s_player_identifier m_identifier;                                                               // 0x0C
        unsigned long m_identifier_alignment;                                                           // 0x14
        s_player_configuration m_configuration;                                                         // 0x18
        long m_network_active_roster_absolute_player_index;                                             // 0x100
    };

    class c_item
    {
    public:
        enum e_type
        {
            _type_header = 0,
            _type_player = 1,
            _type_separator = 2,
            _type_section_header = 3,
            k_type_count = 4
        };

        c_item(void);
        c_item(c_header const * header);
        c_item(c_player const * player);
        c_item(c_section_header const * section_header);

        e_type get_type(void) const { return m_type; }
        c_header const * get_header(void) const
        {
            c_header const * result = NULL;
            if (m_type == _type_header)
            {
                result = m_header;
            }
            return result;
        }
        c_player const * get_player(void) const { return (m_type == _type_player) ? m_player : NULL; }
        c_section_header const * get_section_header(void) const { return (m_type == _type_section_header) ? m_section_header : NULL; }

    private:
        e_type m_type;
        union
        {
            c_header const * m_header;
            c_player const * m_player;
            c_section_header const * m_section_header;
        };
    };

    c_active_roster_list_data_component(void);
    c_active_roster_list_data_component(c_active_roster_list_data_component const & other);
    virtual ~c_active_roster_list_data_component(void);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const { return m_controller_index; }
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index) { m_controller_index = controller_index; }
    bool get_show_teams(void) const { return m_show_teams; }
    void set_show_teams(bool show_teams) { m_show_teams = show_teams; }
    long get_team_switch_duration(void) const { return m_team_switch_requestor.get_window_milliseconds(); }
    void set_team_switch_duration(long duration) { m_team_switch_requestor.set_window_milliseconds(duration); }
    long get_join_target_item_index(void) const { return m_join_target_item_index; }
    long get_item_count(void) const;
    c_item const * get_item(long item_index) const;
    c_section_header const * get_section_header(long item_index) const;
    c_header const * get_header(long item_index) const;
    c_player const * get_player(long item_index) const;

    c_team_switch_request_manager * get_team_switch_requestor(void) { return &m_team_switch_requestor; }
    bool request_controller_team_switch_prev(e_controller_index controller_index)
    {
        e_multiplayer_team desired_team = get_controller_desired_team(controller_index);
        bool result = false;
        if (desired_team != _multiplayer_team_none)
        {
            result = m_team_switch_requestor.request_team_switch_prev(controller_index, get_milliseconds(), desired_team);
        }
        return result;
    }
    bool request_controller_team_switch_next(e_controller_index controller_index)
    {
        e_multiplayer_team desired_team = get_controller_desired_team(controller_index);
        bool result = false;
        if (desired_team != _multiplayer_team_none)
        {
            result = m_team_switch_requestor.request_team_switch_next(controller_index, get_milliseconds(), desired_team);
        }
        return result;
    }

    bool get_item_type(long item_index, c_enum<c_item::e_type, char, c_item::_type_header, c_item::k_type_count> * out_item_type) const;
    bool get_section_header_type(long item_index, c_enum<c_section_header::e_type, char, c_section_header::_type_squad, c_section_header::k_type_count> * out_section_header_type) const;
    bool get_header_type(long item_index, c_enum<c_header::e_type, char, c_header::_type_local_squad, c_header::k_type_count> * out_header_type) const;
    bool is_header_network_compatible(long item_index, bool * out_network_compatible) const;
    bool is_header_joinable(long item_index, bool * out_joinable) const;
    bool get_header_player_counts_valid(long item_index, bool * out_player_counts_valid) const;
    bool is_header_squad_status_valid(long item_index, bool * out_squad_status_valid) const;
    bool get_header_title_id(long item_index, unsigned long * out_title_id) const;
    wchar_t const * get_header_presence_text(long item_index) const;
    bool get_header_presence_text_id(long item_index, c_cui_string_id * out_presence_text_id) const;
    bool get_header_player_count(long item_index, long * out_player_count) const;
    bool get_header_max_player_count(long item_index, long * out_max_player_count) const;
    bool get_header_network_game_privacy(long item_index, c_enum<e_network_game_privacy, char, _network_game_privacy_open, k_network_game_privacy_count> * out_network_game_privacy) const;
    bool get_header_gui_game_mode(long item_index, c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> * out_gui_game_mode) const;
    bool get_header_map_id(long item_index, long * out_map_id) const;
    wchar_t const * get_header_map_name(long item_index) const;
    bool get_header_has_teams(long item_index, bool * out_has_teams) const;
    bool get_header_session_game_mode(long item_index, c_enum<e_session_game_mode, unsigned char, 0, 5> * out_session_game_mode) const;
    long get_header_system_link_available_squad_index(long item_index) const;

    long get_player_system_link_available_squad_index(long item_index) const;
    long get_player_network_active_roster_absolute_index(long item_index) const;
    bool get_player_type(long item_index, c_enum<c_header::e_type, char, c_header::_type_local_squad, c_header::k_type_count> * out_type) const;
    bool is_player_xbox_live(long item_index) const;
    bool is_player_slot(long item_index, bool * out_slot) const;
    bool is_player_appearance_valid(long item_index, bool * out_appearance_valid) const;
    bool is_player_configuration_valid(long item_index, bool * out_configuration_valid) const;
    bool get_player_configuration_status(long item_index, c_enum<c_player::e_player_configuration_status, char, c_player::_player_configuration_status_none, c_player::k_player_configuration_status_count> * out_player_configuration_status) const;
    bool get_player_warning(long item_index, bool * out_warning) const;
    bool get_player_error(long item_index, bool * out_error) const;
    bool is_player_join_target(long item_index, bool * out_join_target) const;
    bool is_player_joinable(long item_index, bool * out_joinable) const;
    bool get_player_controller_index(long item_index, c_enum<e_controller_index, short, k_no_controller, k_any_controller> * out_controller_index) const;
    bool get_player_voice_state(long item_index, c_enum<e_user_interface_voice_state, char, _user_interface_voice_state_none, k_user_interface_voice_state_count> * out_voice_state) const;
    bool get_player_status_bitmap_frame(long item_index, c_enum<e_player_status_bitmap_frame, char, _player_status_bitmap_frame_none, k_player_status_bitmap_frame_count> * out_bitmap_frame) const;
    wchar_t const * get_player_name(long item_index) const;
    bool is_player_switching_teams(long item_index, bool * out_player_switching_teams) const;
    wchar_t const * get_player_team_name(long item_index) const;
    bool get_player_base_bitmap_tint_color(long item_index, argb_color * out_color) const;
    bool get_player_base_text_tint_color(long item_index, argb_color * out_color) const;
    bool get_player_team_bitmap_tint_color(long item_index, argb_color * out_color) const;
    bool get_player_team_text_tint_color(long item_index, argb_color * out_color) const;
    bool get_player_bitmap_tint_color(long item_index, argb_color * out_color) const;
    bool get_player_text_tint_color(long item_index, argb_color * out_color) const;
    bool get_player_identifier(long item_index, s_player_identifier * out_identifier) const;
    wchar_t const * get_player_service_tag(long item_index) const;
    bool get_player_emblem_info(long item_index, s_emblem_info * out_emblem_info) const;
    bool get_player_model_choice(long item_index, c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> * out_model_choice) const;
    bool get_player_configuration(long item_index, s_player_configuration const ** out_configuration) const;
    bool get_player_grade(long item_index, c_enum<e_player_grade, char, k_player_grade_none, 21> * out_player_grade) const;
    bool get_player_sub_grade(long item_index, c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count> * out_player_sub_grade) const;
    bool is_player_registered_bungienet_user(long item_index, bool * out_registered_bungienet_user) const;
    bool is_player_bungie_pro_member(long item_index, bool * out_bungie_pro_member) const;
    bool is_player_bungie_staff(long item_index, bool * out_bungie_staff) const;
    bool get_player_background_bitmap_frame(long item_index, long * out_background_bitmap_frame) const;
    bool get_player_bungienet_user_community0(long item_index, bool * out_bungienet_user_community0) const;
    bool get_player_bungienet_user_community1(long item_index, bool * out_bungienet_user_community1) const;
    bool get_player_bungienet_user_community2(long item_index, bool * out_bungienet_user_community2) const;
    bool is_player_arena_unavailable(long item_index) const;
    bool is_player_arena_statistics_available(long item_index) const;
    bool is_player_arena_tier_available(long item_index) const;
    bool is_player_arena_day_rating_progress_available(long item_index) const;
    bool is_player_arena_day_rating_available(long item_index) const;
    bool get_player_arena_tier(long item_index, long * out_tier) const;
    bool get_player_arena_day_rating_progress(long item_index, long * out_day_rating_progress) const;
    bool get_player_arena_day_rating_progress_max(long item_index, long * out_day_rating_progress_max) const;
    bool get_player_arena_day_rating(long item_index, long * out_day_rating) const;
    bool get_player_recent_grade_advancement(long item_index, bool * out_recent_grade_advancement) const;
    bool get_player_recent_sub_grade_advancement(long item_index, bool * out_recent_sub_grade_advancement) const;

    void set_item_detail_level(long item_index, e_active_roster_player_detail_level detail_level);
    e_multiplayer_team get_controller_desired_team(e_controller_index controller_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void clear_items(void);
    void initialize_network_search(void);
    void shutdown_network_search(void);
    void update_network_active_roster_mode(e_controller_index controller_index, e_network_active_roster_mode mode);
    void update_items(c_cui_update_context * update_context);
    void insert_squad_join_target_item(c_cui_update_context * update_context, c_header * header);
    void add_squad_items(c_cui_update_context * update_context);
    void add_system_link_game_items(c_cui_update_context * update_context, long available_squad_index, s_network_session_status_data const * status_data);
    void add_system_link_items(c_cui_update_context * update_context);
    void add_network_active_roster_items(c_cui_update_context * update_context, e_network_active_roster_mode mode);
    void finalize_items(c_cui_update_context * update_context);

    static bool compare_squad_players_sort(void const * player_a, void const * player_b, void const * context);
    static bool compare_players_sort(void const * player_a, void const * player_b, void const * context);

    e_gui_game_mode m_last_ui_game_mode;                                // 0x0038
    e_network_session_class m_last_session_class;                       // 0x003C
    e_controller_index m_controller_index;                              // 0x0040
    bool m_show_teams;                                                  // 0x0044
    c_team_switch_request_manager m_team_switch_requestor;              // 0x0048
    c_cui_static_vector<c_section_header, k_max_section_header_count> m_section_headers; // 0x006C
    c_cui_static_vector<c_header, k_max_header_count> m_headers;        // 0x0074
    c_cui_static_vector<c_player, k_max_player_count> m_players;        // 0x6810
    unsigned long m_players_tail_pad;                                   // 0xE0BC
    c_cui_static_vector<c_item, k_max_item_count> m_items;              // 0xE0C0
    long m_join_target_item_index;                                      // 0xEAC4
    c_cui_static_vector<unsigned __int64, 32> m_live_party_xuids;       // 0xEAC8
    unsigned long m_live_party_xuids_tail_pad;                          // 0xEBCC
    c_multiplayer_team_names m_team_names;                              // 0xEBD0
    c_cui_static_vector<unsigned __int64, 16> m_squad_xuids;            // 0xFBF0
    unsigned long m_squad_xuids_tail_pad;                               // 0xFC74
    c_cui_static_vector<s_player_identifier, 16> m_squad_player_identifiers; // 0xFC78
    unsigned long m_squad_player_identifiers_tail_pad;                  // 0xFCFC
};

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, c_active_roster_list_data_component * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_active_roster_list_data_component ** out_value);

/* ---------- globals */

/* ---------- public code */

// Remaining inline property accessors (emitted for property table entries)
inline bool c_active_roster_list_data_component::get_item_type(long item_index, c_enum<c_item::e_type, char, c_item::_type_header, c_item::k_type_count> * out_item_type) const
{
    assert_decomp(out_item_type, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1068);
    c_item const * item = get_item(item_index);
    return (item != NULL) && ((*out_item_type = item->get_type()), true);
}

inline bool c_active_roster_list_data_component::get_section_header_type(long item_index, c_enum<c_section_header::e_type, char, c_section_header::_type_squad, c_section_header::k_type_count> * out_section_header_type) const
{
    assert_decomp(out_section_header_type, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1077);
    c_section_header const * section_header = get_section_header(item_index);
    return (section_header != NULL) && ((*out_section_header_type = section_header->get_type()), true);
}

inline bool c_active_roster_list_data_component::get_header_type(long item_index, c_enum<c_header::e_type, char, c_header::_type_local_squad, c_header::k_type_count> * out_header_type) const
{
    assert_decomp(out_header_type, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1086);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_header_type = header->get_type()), true);
}

inline bool c_active_roster_list_data_component::is_header_network_compatible(long item_index, bool * out_network_compatible) const
{
    assert_decomp(out_network_compatible, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1095);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_network_compatible = header->is_network_compatible()), true);
}

inline bool c_active_roster_list_data_component::is_header_joinable(long item_index, bool * out_joinable) const
{
    assert_decomp(out_joinable, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1104);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_joinable = header->is_joinable()), true);
}

inline bool c_active_roster_list_data_component::get_header_player_counts_valid(long item_index, bool * out_player_counts_valid) const
{
    assert_decomp(out_player_counts_valid, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1113);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_player_counts_valid = (header->get_max_player_count() != NONE)), true);
}

inline bool c_active_roster_list_data_component::is_header_squad_status_valid(long item_index, bool * out_squad_status_valid) const
{
    assert_decomp(out_squad_status_valid, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1122);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_squad_status_valid = header->get_session_details_valid()), true);
}

inline bool c_active_roster_list_data_component::get_header_title_id(long item_index, unsigned long * out_title_id) const
{
    assert_decomp(out_title_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1131);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_title_id = header->get_title_id()), true);
}

inline wchar_t const * c_active_roster_list_data_component::get_header_presence_text(long item_index) const
{
    c_header const * header = get_header(item_index);
    return (header != NULL) ? header->get_presence() : NULL;
}

inline bool c_active_roster_list_data_component::get_header_player_count(long item_index, long * out_player_count) const
{
    assert_decomp(out_player_count, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1147);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_player_count = header->get_player_count()), true);
}

inline bool c_active_roster_list_data_component::get_header_max_player_count(long item_index, long * out_max_player_count) const
{
    assert_decomp(out_max_player_count, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1156);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_max_player_count = header->get_max_player_count()), true);
}

inline bool c_active_roster_list_data_component::get_header_network_game_privacy(long item_index, c_enum<e_network_game_privacy, char, _network_game_privacy_open, k_network_game_privacy_count> * out_network_game_privacy) const
{
    assert_decomp(out_network_game_privacy, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1172);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_network_game_privacy = header->get_privacy()), true);
}

inline bool c_active_roster_list_data_component::get_header_gui_game_mode(long item_index, c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> * out_gui_game_mode) const
{
    assert_decomp(out_gui_game_mode, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1181);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_gui_game_mode = header->get_activity()), true);
}

inline bool c_active_roster_list_data_component::get_header_map_id(long item_index, long * out_map_id) const
{
    assert_decomp(out_map_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1190);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_map_id = header->get_map_id()), true);
}

inline wchar_t const * c_active_roster_list_data_component::get_header_map_name(long item_index) const
{
    c_header const * header = get_header(item_index);
    return (header != NULL) ? header->get_map_name() : NULL;
}

inline bool c_active_roster_list_data_component::get_header_has_teams(long item_index, bool * out_has_teams) const
{
    assert_decomp(out_has_teams, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1206);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_has_teams = header->get_has_teams()), true);
}

inline bool c_active_roster_list_data_component::get_header_session_game_mode(long item_index, c_enum<e_session_game_mode, unsigned char, 0, 5> * out_session_game_mode) const
{
    assert_decomp(out_session_game_mode, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1215);
    c_header const * header = get_header(item_index);
    return (header != NULL) && ((*out_session_game_mode = header->get_session_game_mode()), true);
}

inline long c_active_roster_list_data_component::get_header_system_link_available_squad_index(long item_index) const
{
    c_header const * header = get_header(item_index);
    return (header != NULL) ? header->get_system_link_available_squad_index() : NONE;
}

inline long c_active_roster_list_data_component::get_player_system_link_available_squad_index(long item_index) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) ? player->get_header()->get_system_link_available_squad_index() : NONE;
}

inline long c_active_roster_list_data_component::get_player_network_active_roster_absolute_index(long item_index) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) ? player->get_network_active_roster_absolute_player_index() : NONE;
}

inline bool c_active_roster_list_data_component::get_player_type(long item_index, c_enum<c_header::e_type, char, c_header::_type_local_squad, c_header::k_type_count> * out_type) const
{
    assert_decomp(out_type, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1224);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_type = player->get_header()->get_type()), true);
}

inline bool c_active_roster_list_data_component::is_player_xbox_live(long item_index) const
{
    c_player const * player = get_player(item_index);
    bool result = false;
    if (player != NULL)
    {
        c_header const * header = player->get_header();
        c_header::e_type type = header->get_type();
        result = (type == c_header::_type_live_friends || type == c_header::_type_live_party);
    }
    return result;
}

inline bool c_active_roster_list_data_component::is_player_slot(long item_index, bool * out_slot) const
{
    assert_decomp(out_slot, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1250);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_slot = player->is_slot()), true);
}

inline bool c_active_roster_list_data_component::is_player_appearance_valid(long item_index, bool * out_appearance_valid) const
{
    assert_decomp(out_appearance_valid, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1277);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_appearance_valid = player->is_appearance_valid()), true);
}

inline bool c_active_roster_list_data_component::is_player_configuration_valid(long item_index, bool * out_configuration_valid) const
{
    assert_decomp(out_configuration_valid, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1286);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_configuration_valid = player->is_configuration_valid()), true);
}

inline bool c_active_roster_list_data_component::get_player_configuration_status(long item_index, c_enum<c_player::e_player_configuration_status, char, c_player::_player_configuration_status_none, c_player::k_player_configuration_status_count> * out_player_configuration_status) const
{
    assert_decomp(out_player_configuration_status, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1295);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_player_configuration_status = player->get_player_configuration_status()), true);
}

inline bool c_active_roster_list_data_component::get_player_warning(long item_index, bool * out_warning) const
{
    assert_decomp(out_warning, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1304);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_warning = player->get_has_warning()), true);
}

inline bool c_active_roster_list_data_component::get_player_error(long item_index, bool * out_error) const
{
    assert_decomp(out_error, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1313);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_error = player->get_has_error()), true);
}

inline bool c_active_roster_list_data_component::is_player_join_target(long item_index, bool * out_join_target) const
{
    assert_decomp(out_join_target, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1322);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_join_target = player->is_join_target()), true);
}

inline bool c_active_roster_list_data_component::is_player_joinable(long item_index, bool * out_joinable) const
{
    assert_decomp(out_joinable, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1259);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_joinable = player->is_joinable()), true);
}

inline bool c_active_roster_list_data_component::get_player_controller_index(long item_index, c_enum<e_controller_index, short, k_no_controller, k_any_controller> * out_controller_index) const
{
    assert_decomp(out_controller_index, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1331);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_controller_index = player->get_controller_index()), true);
}

inline bool c_active_roster_list_data_component::get_player_voice_state(long item_index, c_enum<e_user_interface_voice_state, char, _user_interface_voice_state_none, k_user_interface_voice_state_count> * out_voice_state) const
{
    assert_decomp(out_voice_state, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1340);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_voice_state = player->get_voice_state()), true);
}

inline wchar_t const * c_active_roster_list_data_component::get_player_name(long item_index) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) ? player->get_name() : NULL;
}

inline bool c_active_roster_list_data_component::get_player_base_bitmap_tint_color(long item_index, argb_color * out_color) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) && (player->get_base_bitmap_tint_color(out_color), true);
}

inline bool c_active_roster_list_data_component::get_player_base_text_tint_color(long item_index, argb_color * out_color) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) && (player->get_base_text_tint_color(out_color), true);
}

inline bool c_active_roster_list_data_component::get_player_team_bitmap_tint_color(long item_index, argb_color * out_color) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) && (player->get_team_bitmap_tint_color(out_color), true);
}

inline bool c_active_roster_list_data_component::get_player_team_text_tint_color(long item_index, argb_color * out_color) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) && (player->get_team_text_tint_color(out_color), true);
}

inline bool c_active_roster_list_data_component::get_player_bitmap_tint_color(long item_index, argb_color * out_color) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) && (player->get_bitmap_tint_color(out_color), true);
}

inline bool c_active_roster_list_data_component::get_player_text_tint_color(long item_index, argb_color * out_color) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) && (player->get_text_tint_color(out_color), true);
}

inline bool c_active_roster_list_data_component::get_player_identifier(long item_index, s_player_identifier * out_identifier) const
{
    assert_decomp(out_identifier, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1418);
    c_player const * player = get_player(item_index);
    s_player_identifier const * identifier = (player != NULL) ? player->get_identifier() : NULL;
    return (identifier != NULL) && ((*out_identifier = *identifier), true);
}

inline wchar_t const * c_active_roster_list_data_component::get_player_service_tag(long item_index) const
{
    c_player const * player = get_player(item_index);
    return (player != NULL) ? player->get_service_tag() : NULL;
}

inline bool c_active_roster_list_data_component::get_player_emblem_info(long item_index, s_emblem_info * out_emblem_info) const
{
    assert_decomp(out_emblem_info, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1435);
    c_player const * player = get_player(item_index);
    s_emblem_info const * emblem_info = (player != NULL) ? player->get_emblem_info() : NULL;
    return (emblem_info != NULL) && ((*out_emblem_info = *emblem_info), true);
}

inline bool c_active_roster_list_data_component::get_player_model_choice(long item_index, c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> * out_model_choice) const
{
    assert_decomp(out_model_choice, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1445);
    c_player const * player = get_player(item_index);
    return (player != NULL) && player->get_model_choice(out_model_choice);
}

inline bool c_active_roster_list_data_component::get_player_configuration(long item_index, s_player_configuration const ** out_configuration) const
{
    assert_decomp(out_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1454);
    c_player const * player = get_player(item_index);
    s_player_configuration const * configuration = (player != NULL) ? player->get_configuration() : NULL;
    return (configuration != NULL) && ((*out_configuration = configuration), true);
}

inline bool c_active_roster_list_data_component::get_player_grade(long item_index, c_enum<e_player_grade, char, k_player_grade_none, 21> * out_player_grade) const
{
    assert_decomp(out_player_grade, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1464);
    c_player const * player = get_player(item_index);
    return (player != NULL) && player->get_grade(out_player_grade);
}

inline bool c_active_roster_list_data_component::get_player_sub_grade(long item_index, c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count> * out_player_sub_grade) const
{
    assert_decomp(out_player_sub_grade, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1473);
    c_player const * player = get_player(item_index);
    return (player != NULL) && player->get_sub_grade(out_player_sub_grade);
}

inline bool c_active_roster_list_data_component::is_player_registered_bungienet_user(long item_index, bool * out_registered_bungienet_user) const
{
    assert_decomp(out_registered_bungienet_user, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1482);
    c_player const * player = get_player(item_index);
    return (player != NULL) && player->is_registered_bungienet_user(out_registered_bungienet_user);
}

inline bool c_active_roster_list_data_component::is_player_bungie_pro_member(long item_index, bool * out_bungie_pro_member) const
{
    assert_decomp(out_bungie_pro_member, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1491);
    c_player const * player = get_player(item_index);
    return (player != NULL) && player->is_bungie_pro_member(out_bungie_pro_member);
}

inline bool c_active_roster_list_data_component::is_player_bungie_staff(long item_index, bool * out_bungie_staff) const
{
    assert_decomp(out_bungie_staff, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1500);
    c_player const * player = get_player(item_index);
    return (player != NULL) && player->is_bungie_staff(out_bungie_staff);
}

inline bool c_active_roster_list_data_component::get_player_background_bitmap_frame(long item_index, long * out_background_bitmap_frame) const
{
    assert_decomp(out_background_bitmap_frame, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1536);
    c_player const * player = get_player(item_index);
    return (player != NULL) && ((*out_background_bitmap_frame = player->get_background_bitmap_frame()), true);
}

inline bool c_active_roster_list_data_component::get_player_bungienet_user_community0(long item_index, bool * out_bungienet_user_community0) const
{
    assert_decomp(out_bungienet_user_community0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1509);
    c_player const * player = get_player(item_index);
    return (player != NULL) && player->get_bungienet_user_community0(out_bungienet_user_community0);
}

inline bool c_active_roster_list_data_component::get_player_bungienet_user_community1(long item_index, bool * out_bungienet_user_community1) const
{
    assert_decomp(out_bungienet_user_community1, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1518);
    c_player const * player = get_player(item_index);
    return (player != NULL) && player->get_bungienet_user_community1(out_bungienet_user_community1);
}

inline bool c_active_roster_list_data_component::get_player_bungienet_user_community2(long item_index, bool * out_bungienet_user_community2) const
{
    assert_decomp(out_bungienet_user_community2, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1527);
    c_player const * player = get_player(item_index);
    return (player != NULL) && player->get_bungienet_user_community2(out_bungienet_user_community2);
}

inline bool c_active_roster_list_data_component::is_player_arena_unavailable(long item_index) const
{
    s_player_configuration const * configuration = NULL;
    bool result = false;
    get_player_configuration(item_index, &configuration);
    if (configuration != NULL)
    {
        c_player const * player = get_player(item_index);
        assert_decomp(player, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1552);
        result = player->is_arena_unavailable();
    }
    return result;
}

inline bool c_active_roster_list_data_component::is_player_arena_statistics_available(long item_index) const
{
    s_player_configuration const * configuration = NULL;
    bool result = false;
    get_player_configuration(item_index, &configuration);
    if (configuration != NULL)
    {
        c_player const * player = get_player(item_index);
        assert_decomp(player, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1571);
        result = player->is_arena_statistics_available();
    }
    return result;
}

inline bool c_active_roster_list_data_component::is_player_arena_tier_available(long item_index) const
{
    s_player_configuration const * configuration = NULL;
    bool result = false;
    get_player_configuration(item_index, &configuration);
    if (configuration != NULL)
    {
        c_player const * player = get_player(item_index);
        assert_decomp(player, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1590);
        result = player->is_arena_tier_available();
    }
    return result;
}

inline bool c_active_roster_list_data_component::is_player_arena_day_rating_progress_available(long item_index) const
{
    s_player_configuration const * configuration = NULL;
    bool result = false;
    get_player_configuration(item_index, &configuration);
    if (configuration != NULL)
    {
        c_player const * player = get_player(item_index);
        assert_decomp(player, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1609);
        result = player->is_arena_day_rating_progress_available();
    }
    return result;
}

inline bool c_active_roster_list_data_component::is_player_arena_day_rating_available(long item_index) const
{
    s_player_configuration const * configuration = NULL;
    bool result = false;
    get_player_configuration(item_index, &configuration);
    if (configuration != NULL)
    {
        c_player const * player = get_player(item_index);
        assert_decomp(player, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1628);
        result = player->is_arena_day_rating_available();
    }
    return result;
}

inline bool c_active_roster_list_data_component::get_player_arena_tier(long item_index, long * out_tier) const
{
    bool result = false;
    if (is_player_arena_tier_available(item_index))
    {
        s_player_configuration const * player_configuration = NULL;
        get_player_configuration(item_index, &player_configuration);
        assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1647);
        c_player const * player = get_player(item_index);
        assert_decomp(player, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1650);
        *out_tier = player->get_arena_tier();
        result = true;
    }
    return result;
}

inline bool c_active_roster_list_data_component::get_player_arena_day_rating_progress(long item_index, long * out_day_rating_progress) const
{
    bool result = false;
    if (is_player_arena_day_rating_progress_available(item_index))
    {
        s_player_configuration const * player_configuration = NULL;
        get_player_configuration(item_index, &player_configuration);
        assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1670);
        c_player const * player = get_player(item_index);
        assert_decomp(player, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1673);
        *out_day_rating_progress = player->get_arena_day_rating_progress();
        result = true;
    }
    return result;
}

inline bool c_active_roster_list_data_component::get_player_arena_day_rating_progress_max(long item_index, long * out_day_rating_progress_max) const
{
    bool result = false;
    if (is_player_arena_day_rating_progress_available(item_index))
    {
        s_player_configuration const * player_configuration = NULL;
        get_player_configuration(item_index, &player_configuration);
        assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1693);
        c_player const * player = get_player(item_index);
        assert_decomp(player, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1696);
        *out_day_rating_progress_max = player->get_arena_day_rating_progress_max();
        result = true;
    }
    return result;
}

inline bool c_active_roster_list_data_component::get_player_arena_day_rating(long item_index, long * out_day_rating) const
{
    bool result = false;
    if (is_player_arena_day_rating_available(item_index))
    {
        s_player_configuration const * player_configuration = NULL;
        get_player_configuration(item_index, &player_configuration);
        assert_decomp(player_configuration, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1716);
        c_player const * player = get_player(item_index);
        assert_decomp(player, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1719);
        *out_day_rating = player->get_arena_day_rating();
        result = true;
    }
    return result;
}

inline bool c_active_roster_list_data_component::get_player_recent_grade_advancement(long item_index, bool * out_recent_grade_advancement) const
{
    assert_decomp(out_recent_grade_advancement, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1732);
    c_player const * player = get_player(item_index);
    if (player != NULL)
    {
        *out_recent_grade_advancement = player->get_recent_grade_advancement();
    }
    return player != NULL;
}

inline bool c_active_roster_list_data_component::get_player_recent_sub_grade_advancement(long item_index, bool * out_recent_sub_grade_advancement) const
{
    assert_decomp(out_recent_sub_grade_advancement, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_roster_list_data_component.h", 1747);
    c_player const * player = get_player(item_index);
    if (player != NULL)
    {
        *out_recent_sub_grade_advancement = player->get_recent_sub_grade_advancement();
    }
    return player != NULL;
}


#endif // __ACTIVE_ROSTER_LIST_DATA_COMPONENT_H__
