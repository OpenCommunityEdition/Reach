#ifndef __PLAYER_CONFIGURATION_H__
#define __PLAYER_CONFIGURATION_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_banhammer.h"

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

/* ---------- definitions */

class c_bitstream;

struct s_player_configuration_from_client
{
    union
    {
        unsigned char m_data[0xB8];
        struct
        {
            unsigned char m_pad_00[0x20];
            unsigned __int64 player_xuid;
            unsigned char m_pad_28[0x50 - 0x28];
            c_flags_no_init<e_player_configuration_from_client_flags, unsigned short, k_player_configuration_from_client_flag_count> flags;
        };
    };
};

struct s_player_voice_settings
{
    unsigned char m_data[0x10];
};

struct s_player_configuration_from_host
{
    unsigned char m_pad_00[0x20];
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> team_index;
    unsigned char m_data[0x30 - 0x21];
};

struct s_player_configuration
{
    s_player_configuration(void);

    union
    {
        unsigned char m_client_data[0xB8];
        s_player_configuration_from_client client;
        struct
        {
            unsigned char m_pad_00[0x5E];
            c_flags_no_init<e_network_banhammer_ban_flags, unsigned short, 16> ban_flags;
            unsigned char m_pad_60[0xB8 - 0x60];
        };
    };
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
