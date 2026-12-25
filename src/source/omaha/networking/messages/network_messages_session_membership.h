#pragma once
#ifndef __NETWORK_MESSAGES_SESSION_MEMBERSHIP_H__
#define __NETWORK_MESSAGES_SESSION_MEMBERSHIP_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_state.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_peer_properties_connection_update
{
    _peer_properties_connection_update_quality_bit = 0,
    _peer_properties_connection_update_nat_type_bit = 1,
    _peer_properties_connection_update_language_bit = 2,
    _peer_properties_connection_update_connectivity_mask_bit = 3,
    _peer_properties_connection_update_probed_mask_bit = 4,
    k_peer_properties_connection_update_count = 5
};

enum e_network_peer_update_type
{
    _network_peer_update_type_clear = 0,
    _network_peer_update_type_set = 1,
    k_network_peer_update_type_count = 2
};

enum e_network_player_update_type
{
    _network_player_update_type_clear = 0,
    _network_player_update_type_set = 1,
    k_network_player_update_type_count = 2
};

/* ---------- definitions */

class c_bitstream;
class c_network_message_type_collection;

struct s_network_message_membership_update_peer_properties
{
    bool state_token_updated; // 0x000
    long state_token; // 0x004
    bool peer_name_updated; // 0x008
    wchar_t peer_name[32]; // 0x00A
    wchar_t peer_session_name[32]; // 0x04A
    bool hard_drive_updated; // 0x08A
    bool has_hard_drive; // 0x08B
    bool installed_to_hard_drive; // 0x08C
    unsigned char hard_drive_space; // 0x08D
    unsigned char hard_drive_free_space; // 0x08E
    unsigned short ready_hopper_identifier; // 0x090
    c_enum<e_session_game_start_warning, char, 0, k_session_game_start_warning_count> game_start_warning; // 0x092
    c_enum<e_session_game_start_error, char, 0, k_session_game_start_error_count> game_start_error; // 0x093
    bool peer_map_id_updated; // 0x094
    e_map_id peer_map_id; // 0x098
    bool peer_map_updated; // 0x09C
    e_network_session_map_status peer_map_status; // 0x0A0
    long peer_map_progress_percentage; // 0x0A4
    bool peer_game_instance_updated; // 0x0A8
    unsigned __int64 peer_game_instance; // 0x0B0
    bool available_map_mask_updated; // 0x0B8
    unsigned __int64 available_map_mask; // 0x0C0
    bool available_dlc_map_pack_mask_updated; // 0x0C8
    c_flags_no_init<e_dlc_map_pack, unsigned char, k_dlc_map_pack_count> available_dlc_map_pack_mask; // 0x0C9
    c_flags<e_peer_properties_connection_update, unsigned long, k_peer_properties_connection_update_count> connection_update_flags; // 0x0CC
    s_network_quality_estimated estimated_quality; // 0x0D0
    e_online_nat_type nat_type; // 0x0F4
    e_language language; // 0x0F8
    s_network_session_peer_connectivity connectivity; // 0x0FC
    bool locality_updated; // 0x104
    s_machine_locality locality; // 0x108
    bool versions_updated; // 0x114
    long determinism_version; // 0x118
    long determinism_compatible_version; // 0x11C
    bool party_host_peer_masks_updated; // 0x120
    s_static_array<c_flags<long, unsigned long, 16>, 2> party_host_peer_masks; // 0x124
    bool matchmaking_team_nonce_updated; // 0x12C
    unsigned __int64 matchmaking_team_nonce; // 0x130
    bool social_preferences_updated; // 0x138
    s_network_social_preferences social_preferences; // 0x13C
    bool flags_updated; // 0x14C
    c_network_session_peer_properties_status_flags flags; // 0x150
    bool online_party_updated; // 0x154
    char online_party_player_count; // 0x155
    bool online_party_players_on_enemy_team; // 0x156
    bool squad_session_updated; // 0x157
    char squad_session_friend_count; // 0x158
};

struct s_network_message_membership_update_peer
{
    long peer_index; // 0x000
    e_network_peer_update_type peer_update_type; // 0x004
    e_network_session_peer_state peer_connection_state; // 0x008
    bool peer_info_updated; // 0x00C
    s_transport_secure_address peer_address; // 0x00D
    unsigned __int64 join_nonce; // 0x038
    long network_version_number; // 0x040
    unsigned long creation_timestamp; // 0x044
    bool peer_properties_updated; // 0x048
    s_network_message_membership_update_peer_properties properties_update; // 0x050
};

struct s_network_message_membership_update_player
{
    long player_index; // 0x000
    e_network_player_update_type player_update_type; // 0x004
    bool player_location_updated; // 0x008
    s_player_identifier player_identifier; // 0x009
    short peer_index; // 0x012
    c_enum<e_output_user_index, unsigned char, 0, k_number_of_output_users> peer_output_user_index; // 0x014
    long player_sequence_number; // 0x018
    bool player_occupies_a_public_slot; // 0x01C
    bool player_properties_updated; // 0x01D
    long player_update_number; // 0x020
    e_controller_index controller_index; // 0x024
    s_player_configuration player_data; // 0x028
    s_player_voice_settings player_voice_settings; // 0x110
};

struct s_network_message_membership_update
{
    s_transport_secure_identifier session_id; // 0x0000
    long update_number; // 0x0008
    long incremental_update_number; // 0x000C
    unsigned long baseline_checksum; // 0x0010
    short peer_update_count; // 0x0014
    short player_update_count; // 0x0016
    s_network_message_membership_update_peer peer_updates[k_network_maximum_machines_per_session]; // 0x0018
    s_network_message_membership_update_player player_updates[k_network_maximum_players_per_session]; // 0x1B18
    bool player_sequence_number_updated; // 0x2D18
    long player_sequence_number; // 0x2D1C
    bool leader_updated; // 0x2D20
    long leader_peer_index; // 0x2D24
    bool host_updated; // 0x2D28
    long host_peer_index; // 0x2D2C
    bool slot_counts_updated; // 0x2D30
    long private_slot_count; // 0x2D34
    long public_slot_count; // 0x2D38
    bool friends_only; // 0x2D3C
    bool are_slots_locked; // 0x2D3D
    bool party_nonce_updated; // 0x2D3E
    unsigned __int64 party_nonce; // 0x2D40
    unsigned long checksum; // 0x2D48
};

struct s_network_message_peer_properties
{
    s_transport_secure_identifier session_id;
    s_transport_secure_address secure_address;
    unsigned char m_pad_2C[4];
    s_network_message_membership_update_peer_properties properties;
    bool properties_baseline_valid;
    unsigned long properties_baseline_checksum;
};

struct s_network_message_delegate_leadership
{
    s_transport_secure_identifier session_id;
    s_transport_secure_address desired_leader_address;
};

struct s_network_message_boot_machine
{
    s_transport_secure_identifier session_id;
    e_network_session_boot_reason reason;
    s_transport_secure_address peer_address;
};

struct s_network_message_player_add
{
    s_transport_secure_identifier session_id;
    e_output_user_index output_user_index;
    s_player_identifier player_identifier;
    long player_update_number;
    e_controller_index controller_index;
    unsigned char m_pad_1C[4];
    s_player_configuration_from_client configuration;
    s_player_voice_settings voice_settings;
};

struct s_network_message_player_refuse
{
    s_transport_secure_identifier session_id;
    s_player_identifier player_identifier;
    e_output_user_index output_user_index;
    e_network_join_refuse_reason refuse_reason;
};

struct s_network_message_player_remove
{
    s_transport_secure_identifier session_id;
    e_output_user_index output_user_index;
};

struct s_network_message_player_properties
{
    s_transport_secure_identifier session_id;
    e_output_user_index output_user_index;
    long player_update_number;
    e_controller_index controller_index;
    c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> update_flags;
    s_player_configuration_from_client configuration;
    unsigned long player_data_from_client_baseline_checksum;
    bool player_data_from_client_baseline_checksum_valid;
    unsigned char m_pad_D5[3];
    s_player_voice_settings voice_settings;
};

class c_network_message_membership_update
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_peer_properties
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_delegate_leadership
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_boot_machine
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_player_add
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_player_refuse
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_player_remove
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
};

class c_network_message_player_properties
{
public:
    static void encode(c_bitstream * packet, long message_storage_size, void const * message_storage);
    static bool decode(c_bitstream * packet, long message_storage_size, void * message_storage);
    static bool compare(long message_storage_size, void * message_storage_a, void * message_storage_b);
    static void dispose(long message_storage_size, void * message_storage);
};

/* ---------- prototypes */

extern void network_message_types_register_session_membership(c_network_message_type_collection * message_collection);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MESSAGES_SESSION_MEMBERSHIP_H__
