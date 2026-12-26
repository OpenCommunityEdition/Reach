#ifndef __PLAYER_CONFIGURATION_H__
#define __PLAYER_CONFIGURATION_H__
#pragma once

/* ---------- headers */

#include "omaha\game\player_appearance.h"

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\network_game_definitions.h"

/* ---------- constants */

enum e_multiplayer_team
{
    _multiplayer_team_none = -1,
    k_multiplayer_team_none = -1,
    _multiplayer_team_first = 0,
    _multiplayer_team_red = 0,
    _multiplayer_team_last = 7,
    k_multiplayer_team_count = 8,
    k_multiplayer_team_game_team_count = 8,
    k_network_multiplayer_team_maximum = 16
};

enum e_player_configuration_from_client_flags
{
    _player_configuration_from_client_flag_2 = 2,
    _player_configuration_from_client_flag_3 = 3,
    _player_configuration_from_client_flag_4 = 4,
    _is_silver_or_gold_live_bit = 0,
    _is_free_live_gold_account_bit = 1,
    _is_user_created_content_allowed_bit = 2,
    _is_friend_created_content_allowed_bit = 3,
    _is_online_enabled_bit = 4,
    _player_configuration_from_client_controller_attached_bit = 5,
    _player_configuration_from_client_is_griefer_bit = 6,
    _player_configuration_from_client_recently_advanced_grades_bit = 7,
    _player_configuration_from_client_recently_advanced_sub_grades_bit = 8,
    k_player_configuration_from_client_flag_count = 9
};

enum e_player_configuration_from_client_update_bit
{
    k_player_configuration_from_client_update_bit_count = 17
};

enum e_player_configuration_from_host_update_bit
{
    k_player_configuration_from_host_update_bit_count = 4
};

enum e_player_configuration_encoding_type
{
    _player_configuration_encoding_simple = 0,
    k_player_configuration_encoding_type_count
};

enum e_player_color_index
{
    k_player_color_index_none = -1,
    k_player_color_index_count = 32
};

enum e_voice_player_flag
{
    _voice_player_flag_has_guest_sponsor = 6,
    k_voice_player_flag_count = 7
};

enum e_campaign_progress
{
    _campaign_progress_none = 0,
    _campaign_progress_partial_easy = 1,
    _campaign_progress_partial_normal = 2,
    _campaign_progress_partial_hard = 3,
    _campaign_progress_partial_impossible = 4,
    _campaign_progress_complete_easy = 5,
    _campaign_progress_complete_normal = 6,
    _campaign_progress_complete_hard = 7,
    _campaign_progress_complete_impossible = 8,
    k_campaign_progress_count = 9
};

enum e_player_grade;
enum e_player_sub_grade;

/* ---------- definitions */

class c_bitstream;

struct s_player_configuration_from_client
{
    s_player_configuration_from_client(void);
    union
    {
        unsigned char m_data[0xB8];
        struct
        {
            wchar_t desired_name[16];
            unsigned __int64 player_xuid;
            union
            {
                s_player_appearance appearance; // 0x28
                struct
                {
                    unsigned char m_pad_28[0x29 - 0x28];
                    c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> change_color_index[2];
                    unsigned char m_pad_2B[0x50 - 0x2B];
                };
            };
            c_flags_no_init<e_player_configuration_from_client_flags, unsigned short, k_player_configuration_from_client_flag_count> flags;
            c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> user_selected_team_index; // 0x52
            union
            {
            unsigned char m_pad_53[0x07];
                struct
                {
                    unsigned char hopper_access_flags; // 0x53
                    c_enum<e_campaign_progress, char, 0, 9> campaign_difficulty_completed; // 0x54
                    unsigned char purchasable_items_percentage_owned; // 0x55
                    unsigned char commendation_percent_completed; // 0x56
                    c_enum<e_player_grade, char, -1, 21> player_grade; // 0x57
                    c_enum<e_player_sub_grade, char, -1, 5> player_sub_grade; // 0x58
                };
            };
            c_flags_no_init<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> bungienet_user_flags; // 0x5A
            union
            {
            unsigned char m_pad_5C[2];
                struct
                {
                    c_flags<e_network_banhammer_cheat_flags, unsigned char, k_network_banhammer_cheat_flag_count> cheat_flags; // 0x5C
                };
            };
            c_flags_no_init<e_network_banhammer_ban_flags, unsigned short, 16> ban_flags;
            long repeated_play_coefficient; // 0x60
            union
            {
            unsigned char m_pad_64[0xB8 - 0x64];
                struct
                {
                    unsigned char m_data_64[0xA0 - 0x64];
                    unsigned char challenge_state[0x14]; // 0xA0
                };
            };
        };
    };
};

struct s_player_voice_settings
{
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    c_flags<long, unsigned long, 16> mute_mask; // 0x0
    c_flags<long, unsigned long, 16> voluntary_mute_mask; // 0x4
    c_flags<e_voice_player_flag, unsigned char, k_voice_player_flag_count> voice_player_flags; // 0x8
    long guest_sponsor_player_index; // 0xC
};

struct s_player_configuration_from_host
{
    s_player_configuration_from_host(void);
    wchar_t name[16];
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> team_index;
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> assigned_team_index; // 0x21
    unsigned char m_data[0x28 - 0x22];
    long skill_level; // 0x28
    unsigned char m_pad_2C[4];
};

struct s_player_configuration
{
    s_player_configuration_from_client client;
    s_player_configuration_from_host host;
};

/* ---------- prototypes */

extern void player_configuration_initialize(s_player_configuration * configuration);
extern void player_configuration_client_validate(s_player_configuration_from_client const * configuration);
extern c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> player_configuration_client_build_update_flags(
    s_player_configuration_from_client const * configuration,
    s_player_configuration_from_client const * baseline_configuration);

extern void player_configuration_client_encode_simple(c_bitstream * packet, s_player_configuration_from_client const * configuration, e_player_configuration_encoding_type encoding_type);
extern bool player_configuration_client_decode_simple(c_bitstream * packet, s_player_configuration_from_client * configuration, e_player_configuration_encoding_type encoding_type);
extern void player_configuration_host_encode_simple(c_bitstream * packet, s_player_configuration_from_host const * configuration, e_player_configuration_encoding_type encoding_type);
extern bool player_configuration_host_decode_simple(c_bitstream * packet, s_player_configuration_from_host * configuration, e_player_configuration_encoding_type encoding_type);
extern void player_configuration_client_encode(
    c_bitstream * packet,
    s_player_configuration_from_client const * configuration,
    e_player_configuration_encoding_type encoding_type,
    c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> update_flags);
extern bool player_configuration_client_decode(
    c_bitstream * packet,
    s_player_configuration_from_client * configuration,
    e_player_configuration_encoding_type encoding_type,
    c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> * update_flags);
extern void player_configuration_client_clear_for_comparison(
    s_player_configuration_from_client * configuration,
    e_player_configuration_encoding_type encoding_type,
    c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> update_flags);
extern e_multiplayer_team & operator++(e_multiplayer_team & team_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_CONFIGURATION_H__
