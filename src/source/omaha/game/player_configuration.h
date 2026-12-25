#ifndef __PLAYER_CONFIGURATION_H__
#define __PLAYER_CONFIGURATION_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\network_game_definitions.h"

/* ---------- constants */

enum e_multiplayer_team
{
    _multiplayer_team_none = -1,
    _multiplayer_team_first = 0,
    _multiplayer_team_red = 0,
    k_multiplayer_team_count = 8,
    k_network_multiplayer_team_maximum = 16
};

enum e_player_configuration_from_client_flags
{
    _player_configuration_from_client_flag_2 = 2,
    _player_configuration_from_client_flag_3 = 3,
    _player_configuration_from_client_flag_4 = 4,
    k_player_configuration_from_client_flag_count = 9
};

enum e_player_configuration_from_client_update_bit
{
    k_player_configuration_from_client_update_bit_count = 17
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
            unsigned char m_pad_00[0x20];
            unsigned __int64 player_xuid;
            unsigned char m_pad_28[0x29 - 0x28];
            c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> change_color_index[2];
            unsigned char m_pad_2B[0x50 - 0x2B];
            c_flags_no_init<e_player_configuration_from_client_flags, unsigned short, k_player_configuration_from_client_flag_count> flags;
            unsigned char m_pad_52[0x08];
            c_flags_no_init<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> bungienet_user_flags; // 0x5A
            unsigned char m_pad_5C[2];
            c_flags_no_init<e_network_banhammer_ban_flags, unsigned short, 16> ban_flags;
            unsigned char m_pad_60[0x58];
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
    unsigned char m_data[0x30 - 0x21];
};

struct s_player_configuration
{
    s_player_configuration_from_client client;
    s_player_configuration_from_host host;
};

/* ---------- prototypes */

extern void player_configuration_client_encode_simple(c_bitstream * packet, s_player_configuration_from_client const * configuration, e_player_configuration_encoding_type encoding_type);
extern bool player_configuration_client_decode_simple(c_bitstream * packet, s_player_configuration_from_client * configuration, e_player_configuration_encoding_type encoding_type);
extern void player_configuration_host_encode_simple(c_bitstream * packet, s_player_configuration_from_host const * configuration, e_player_configuration_encoding_type encoding_type);
extern bool player_configuration_host_decode_simple(c_bitstream * packet, s_player_configuration_from_host * configuration, e_player_configuration_encoding_type encoding_type);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_CONFIGURATION_H__
