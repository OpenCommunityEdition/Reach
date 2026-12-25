#pragma once
#ifndef __NETWORK_MESSAGES_SIMULATION_H__
#define __NETWORK_MESSAGES_SIMULATION_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\player_control.h"
#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\simulation_view.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
class c_network_message_type_collection;

struct s_network_message_view_establishment
{
    union
    {
        e_simulation_view_establishment_mode establishment_mode;
        long mode;
    };
    union
    {
        long establishment_identifier;
        long identifier;
    };
    union
    {
        bool signature_exists;
        bool has_remote;
    };
    union
    {
        long signature_size_bytes;
        long remote_identifier;
    };
    union
    {
        unsigned char signature_data[60];
        unsigned char m_data_10[60];
    };
    union
    {
        bool game_options_checksum_exists;
        bool m_unknown_4C;
    };
    union
    {
        unsigned long game_options_checksum;
        unsigned long m_unknown_50;
    };
};

struct s_network_message_player_acknowledge
{
    union
    {
        c_flags_no_init<long, unsigned long, 16> player_valid_mask;
        c_flags_no_init<long, unsigned long, 16> m_unknown_00;
    };
    union
    {
        c_flags_no_init<long, unsigned long, 16> player_in_game_mask;
        c_flags_no_init<long, unsigned long, 16> m_unknown_04;
    };
    union
    {
        s_player_identifier player_identifiers[16];
        s_player_identifier m_identifier;
    };
};

struct s_network_message_update_queue_element
{
    long element_type;
};

class c_network_message_view_establishment
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_player_acknowledge
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_update_queue_element
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

/* ---------- prototypes */

extern void network_message_types_register_simulation(c_network_message_type_collection * message_collection);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MESSAGES_SIMULATION_H__
