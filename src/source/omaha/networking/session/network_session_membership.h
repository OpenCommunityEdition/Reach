#pragma once
#ifndef __NETWORK_SESSION_MEMBERSHIP_H__
#define __NETWORK_SESSION_MEMBERSHIP_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\game\players.h"
#include "omaha\networking\logic\storage\game\network_storage_machine_file_definitions.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_network_session_peer_state
{
    _network_session_peer_state_none = 0,
    _network_session_peer_state_reserved = 1,
    _network_session_peer_state_connected = 2,
    _network_session_peer_state_joining = 3,
    _network_session_peer_state_joined = 4,
    _network_session_peer_state_waiting = 5,
    _network_session_peer_state_established = 6,
    _network_session_peer_state_reestablishing = 8,
    k_network_session_peer_state_count
};

enum e_network_session_peer_properties_status_flags
{
    _network_session_peer_properties_status_game_stats_written_bit = 0,
    _network_session_peer_properties_status_match_ready_to_start_bit = 1,
    _network_session_peer_properties_status_match_ready_to_recycle_bit = 2,
    _network_session_peer_properties_status_match_posse_started_bit = 3,
    _network_session_peer_properties_status_match_posse_start_failed_bit = 4,
    _network_session_peer_properties_status_match_arbitration_succeeded_bit = 5,
    _network_session_peer_properties_status_match_arbitration_failed_bit = 6,
    _network_session_peer_properties_status_match_teams_selected_bit = 7,
    _network_session_peer_properties_status_match_repeated_play_set_bit = 8,
    _network_session_peer_properties_status_match_started_bit = 9,
    _network_session_peer_properties_status_match_start_failed_bit = 10,
    _network_session_peer_properties_status_match_initial_stats_written_bit = 11,
    _network_session_peer_properties_status_match_initial_stats_write_failed_bit = 12,
    _network_session_peer_properties_status_match_stats_written_bit = 13,
    _network_session_peer_properties_status_match_rematch_client_bit = 14,
    _network_session_peer_properties_status_match_rematch_host_bit = 15,
    _network_session_peer_properties_status_match_rematch_complete_bit = 16,
    _network_session_peer_properties_status_match_host_selection_complete_bit = 17,
    _network_session_peer_properties_status_match_post_match_countdown_bit = 18,
    _network_session_peer_properties_status_match_idle_controller_bit = 19,
    _network_session_peer_properties_status_match_ready_for_next_match_bit = 20,
    _network_session_peer_properties_status_match_request_sync_bit = 21,
    _network_session_peer_properties_status_match_acknowledge_sync_bit = 22,
    _network_session_peer_properties_status_match_simulation_aborted_bit = 23,
    k_network_session_peer_properties_status_flags_count = 24
};

enum e_peer_property_flag_test_type
{
    _peer_property_flag_test_all_peers = 0,
    _peer_property_flag_test_host = 1,
    _peer_property_flag_test_all_peers_but_host = 2
};

/* ---------- definitions */

class c_bitstream;
enum e_map_id;
enum e_network_session_map_status;
enum e_session_game_start_warning;

struct s_network_message_membership_update;
struct s_network_message_membership_update_peer_properties;
typedef c_flags<e_network_session_peer_properties_status_flags, unsigned long, k_network_session_peer_properties_status_flags_count> c_network_session_peer_properties_status_flags;

struct s_network_session_peer_connectivity
{
    c_flags<long, unsigned long, 16> peer_connectivity_mask; // 0x0
    c_flags<long, unsigned long, 16> peer_probed_mask; // 0x4
};

struct s_network_session_peer_properties
{
    void clear_for_checksum(void);

    long state_token; // 0x000
    wchar_t peer_name[32]; // 0x004
    wchar_t peer_session_name[32]; // 0x044
    unsigned __int64 available_map_mask; // 0x088
    c_flags_no_init<e_dlc_map_pack, unsigned char, k_dlc_map_pack_count> available_dlc_map_pack_mask; // 0x090
    e_map_id peer_map_id; // 0x094
    e_network_session_map_status peer_map_status; // 0x098
    long peer_map_progress_percentage; // 0x09C
    unsigned __int64 peer_game_instance; // 0x0A0
    long ready_hopper_identifier; // 0x0A8
    c_enum<e_session_game_start_warning, char, 0, k_session_game_start_warning_count> game_start_warning; // 0x0AC
    c_enum<e_session_game_start_error, char, 0, k_session_game_start_error_count> game_start_error; // 0x0AD
    bool has_hard_drive; // 0x0AE
    bool installed_to_hard_drive; // 0x0AF
    unsigned char hard_drive_space; // 0x0B0
    unsigned char hard_drive_free_space; // 0x0B1
    s_network_quality_estimated estimated_quality; // 0x0B4
    e_online_nat_type nat_type; // 0x0D8
    s_machine_locality locality; // 0x0DC
    s_network_session_peer_connectivity connectivity; // 0x0E8
    e_language language; // 0x0F0
    s_network_social_preferences social_preferences; // 0x0F4
    long determinism_version; // 0x104
    long determinism_compatible_version; // 0x108
    c_network_session_peer_properties_status_flags flags; // 0x10C
    unsigned __int64 matchmaking_team_nonce; // 0x110
    char online_party_player_count; // 0x118
    bool online_party_players_on_enemy_team; // 0x119
    char squad_session_friend_count; // 0x11A
    s_static_array<c_flags<long, unsigned long, 16>, 2> party_host_peer_masks; // 0x11C
};

struct s_network_session_peer
{
    s_transport_secure_address secure_address;
    e_network_session_peer_state connection_state;
    unsigned char m_pad_28[0x04];
    unsigned long m_creation_timestamp;
    unsigned char m_pad_30[0x04];
    wchar_t name[16];
    unsigned char m_pad_54[0x74 - 0x54];
    wchar_t peer_session_name[32]; // 0x074
    unsigned char m_pad_B4[0xB8 - 0xB4];
    unsigned __int64 available_map_mask; // 0x0B8
    unsigned char m_pad_C0[0xC4 - 0xC0];
    e_map_id peer_map_id; // 0x0C4
    e_network_session_map_status peer_map_status; // 0x0C8
    long peer_map_progress_percentage; // 0x0CC
    unsigned char m_pad_D0[0xDC - 0xD0];
    c_enum<e_session_game_start_warning, char, 0, k_session_game_start_warning_count> game_start_warning; // 0x0DC
    unsigned char m_pad_DD;
    bool has_hard_drive; // 0x0DE
    unsigned char m_pad_DF[0x10C - 0xDF];
    s_machine_locality locality; // 0x10C
    s_network_session_peer_connectivity connectivity; // 0x118
    unsigned char m_pad_120[0x13C - 0x120];
    c_flags_no_init<e_network_session_peer_properties_status_flags, unsigned long, k_network_session_peer_properties_status_flags_count> status_flags; // 0x13C
    unsigned __int64 join_nonce;
    unsigned char m_pad_148[0x14C - 0x148];
    s_static_array<c_flags<long, unsigned long, 16>, 2> party_host_peer_masks; // 0x14C
    unsigned char m_pad_154[0x160 - 0x154];
    long player_count; // 0x160
    long user_player_indices[4];
    unsigned char m_pad_174[4];
};

struct s_network_session_player
{
    unsigned long desired_configuration_version;
    s_player_identifier player_identifier;
    long peer_index;
    e_input_user_index peer_user_index;
    long player_sequence_number; // 0x14
    unsigned char m_pad_18[4];
    e_controller_index controller_index;
    s_player_configuration player_data;
    unsigned char m_pad_108[0x118 - 0x108];
};

struct s_network_session_peer_channel
{
    unsigned char m_pad_00[4];
    long channel_index;
    unsigned char m_pad_08[4];
};

class c_network_session_membership
{
public:
    bool has_membership(void) const;
    void reset_membership(void);
    void reset_transmitted_membership_state(void);
    long local_peer_index(void) const;
    void set_local_peer_index(long peer_index);
    bool is_host(void) const
    {
        bool result = false;
        if (has_membership() && m_host_peer_index != NONE)
        {
            result = m_local_peer_index == m_host_peer_index;
        }
        return result;
    }
    s_network_session_peer const * get_local_peer(void) const;
    long host_peer_index(void) const;
    long host_transition_peer_index(void) const
    {
        return m_host_transition_peer_index;
    }
    long leader_peer_index(void) const;
    bool is_leader(void) const;
    void set_host_peer_index(long peer_index);
    void set_host_transition_peer_index(long peer_index);
    void set_leader_peer_index(long peer_index);
    long update_number(void) const;
    void clear_update_number(void);
    void set_update_number(void);
    void set_membership_update_number(long peer_index, long update_number);
    void set_slot_counts(long private_slot_count, long public_slot_count, bool a3);
    void reset_membership_update_received(void)
    {
        m_membership_update_received = false;
    }
    bool completed_first_player_update(void) const
    {
        return m_completed_first_player_update;
    }
    void update_creation_timestamp(long peer_index);
    bool is_peer_valid(long peer_index) const;
    bool is_peer_joined(long peer_index) const;
    bool has_peer_ever_been_established(long peer_index) const;
    bool is_peer_established(long peer_index) const
    {
        return get_peer(peer_index)->connection_state == _network_session_peer_state_reestablishing;
    }
    bool is_remote_peer(long peer_index) const;
    bool peer_property_flag_test(e_peer_property_flag_test_type test_type, e_network_session_peer_properties_status_flags flag) const;
    bool peer_property_flag_test_any_peer(e_network_session_peer_properties_status_flags flag) const;
    long get_peer_count(void) const;
    long get_player_count(void) const;
    long get_player_sequence_number(void) const
    {
        return m_player_sequence_number;
    }
    long get_established_peer_count(void) const;
    long get_established_player_count(void) const
    {
        long established_player_count = 0;
        for (long player_index = get_first_player(); player_index != NONE; player_index = get_next_player(player_index))
        {
            s_network_session_player const * player = get_player(player_index);
            if (is_peer_established(player->peer_index))
            {
                established_player_count++;
            }
        }
        return established_player_count;
    }
    bool all_peers_established(void) const;
    unsigned __int64 get_party_nonce(void) const
    {
        return m_party_nonce;
    }
    long get_first_peer(void) const;
    long get_next_peer(long peer_index) const;
    long get_channel_index(long peer_index) const;
    long get_host_channel_index(void) const;
    c_flags<long, unsigned long, 16> get_peer_valid_flags(void) const
    {
        return m_peer_valid_flags;
    }
    unsigned long get_peer_valid_mask(void) const;
    s_network_session_peer const * get_peers(void) const
    {
        return m_peers;
    }
    s_network_session_peer * get_peer(long peer_index);
    s_network_session_peer const * get_peer(long peer_index) const;
    s_network_session_peer * get_host_peer(void);
    s_network_session_peer const * get_host_peer(void) const;
    s_transport_secure_address const * get_peer_address(long peer_index) const
    {
        s_transport_secure_address const * result = NULL;
        result = &get_peer(peer_index)->secure_address;
        return result;
    }
    long get_peer_from_secure_address(s_transport_secure_address const * address) const;
    long get_peer_from_incoming_address(transport_address const * address) const;
    long get_peer_from_managed_channel(long channel_index) const;
    bool host_exists_at_incoming_address(transport_address const * address) const;
    unsigned __int64 get_join_nonce(long peer_index) const;
    e_network_session_peer_state get_peer_connection_state(long peer_index) const;
    void set_peer_address(long peer_index, s_transport_secure_address const * secure_address);
    bool set_peer_properties(long peer_index, s_network_message_membership_update_peer_properties const * properties, bool a3, unsigned long a4);
    bool handle_membership_update(s_network_message_membership_update const * message);
    bool add_player_to_player_add_queue(
        s_player_identifier const * identifier,
        long peer_index,
        e_output_user_index user_index,
        long controller_index_unused,
        e_controller_index controller_index,
        s_player_configuration_from_client const * client_config,
        s_player_voice_settings const * voice_settings);
    void remove_player_from_player_add_queue(s_player_identifier const * identifier);
    void remove_player(long player_index);
    bool set_player_properties(
        long player_index,
        long a2,
        e_controller_index controller_index,
        c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> update_flags,
        s_player_configuration_from_client const * client_config,
        bool a7,
        unsigned long a8,
        s_player_voice_settings const * voice_settings);
    bool add_peer(long peer_index, e_network_session_peer_state state, long joining_user_count, s_transport_secure_address const * secure_address, unsigned __int64 join_nonce);
    void remove_peer(long peer_index);
    void set_peer_connection_state(long peer_index, e_network_session_peer_state state);
    void set_peer_needs_reestablishment(long peer_index, bool needs_reestablishment);
    bool all_peers_have_connectivity_information(void) const;
    c_flags<long, unsigned long, 16> get_peer_connectivity_information_valid_mask(void) const;
    bool any_peer_has_full_connectivity(void) const;
    void get_peer_unique_identifier(long peer_index, s_transport_unique_identifier * out_unique_identifier) const;

    c_flags<long, unsigned long, 16> get_player_valid_flags(void) const
    {
        return m_player_valid_flags;
    }
    unsigned long get_player_valid_mask(void) const;
    s_network_session_player * get_players(void);
    s_player_configuration const * get_player_data(long player_index) const;
    long get_player_from_identifier(s_player_identifier const * player_identifier) const;
    bool does_player_exist(s_player_identifier const * player_identifier, long peer_index, long peer_output_user_index) const;
    void player_data_updated(void);
    static void apply_peer_properties_update(
        s_network_session_peer_properties * properties,
        s_network_message_membership_update_peer_properties const * update_data);
    static void build_peer_properties_update(
        s_network_session_peer_properties const * properties,
        s_network_session_peer_properties const * baseline_properties,
        s_network_message_membership_update_peer_properties * update_data);
    s_network_session_player const * get_players(void) const
    {
        return m_players;
    }
    s_network_session_player const * get_player(long player_index) const;
    s_network_session_player const * get_player_from_peer(long peer_index, e_output_user_index user_index) const;
    bool is_player_valid(long player_index) const;
    bool is_player_established(long player_index) const;
    s_player_identifier const * get_player_identifier(long player_index) const;
    long get_first_player(void) const;
    long get_next_player(long player_index) const;
    long get_compatible_determinism_version_from_peers(void) const;
    bool get_peer_needs_reestablishment(long peer_index) const;
    bool is_peer_connected(long peer_index) const
    {
        return get_peer(peer_index)->connection_state >= _network_session_peer_state_joined;
    }
    void pack_player_array(void);
    unsigned __int64 get_player_xuid(long player_index) const;
    void validate_peer_host_party_masks(void) const;
    c_flags_no_init<e_dlc_map_pack, unsigned char, k_dlc_map_pack_count> get_available_dlc_map_pack_mask(void) const;
    c_flags<long, unsigned long, 16> get_player_incompatible_determinism_mask(long determinism_version) const;
    unsigned __int64 get_available_map_mask(void) const
    {
        unsigned __int64 available_map_mask = ~0ui64;
        for (long peer_index = get_first_peer(); peer_index != NONE; peer_index = get_next_peer(peer_index))
        {
            s_network_session_peer const * peer = get_peer(peer_index);
            available_map_mask &= peer->available_map_mask;
        }
        return available_map_mask;
    }

    unsigned char m_pad_0000[0x08];
    long m_update_number;
    long m_leader_peer_index;
    long m_host_peer_index;
    unsigned char m_pad_0014[0x0020 - 0x0014];
    unsigned __int64 m_party_nonce; // 0x0020
    long m_peer_count;
    c_flags<long, unsigned long, 16> m_peer_valid_flags;
    s_network_session_peer m_peers[16];
    long m_player_count;
    c_flags<long, unsigned long, 16> m_player_valid_flags;
    s_network_session_player m_players[16];
    long m_player_sequence_number;
    unsigned char m_pad_293C[0x527C - 0x293C];
    bool m_membership_update_received;
    bool m_completed_first_player_update;
    unsigned char m_pad_527E[2];
    long m_host_transition_peer_index;
    long m_local_peer_index;
    unsigned char m_pad_5288[0x528C - 0x5288];
    s_network_session_peer_channel m_peer_channels[16];
    unsigned char m_pad_534C[0x56D8 - 0x534C];
};

/* ---------- prototypes */

extern char const * network_session_peer_state_get_string(e_network_session_peer_state state);
extern void peer_properties_update_encode(c_bitstream * packet, s_network_message_membership_update_peer_properties const * update_data);
extern bool peer_properties_update_decode(c_bitstream * packet, s_network_message_membership_update_peer_properties * update_data);

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_membership.h"

inline bool c_network_session_membership::has_membership(void) const
{
    return m_update_number != NONE;
}

inline bool c_network_session_membership::is_leader(void) const
{
    bool result = false;
    if (has_membership())
    {
        result = m_local_peer_index == m_leader_peer_index;
    }
    return result;
}

inline bool c_network_session_membership::is_player_valid(long player_index) const
{
    return m_player_valid_flags.test(player_index);
}

inline s_network_session_player const * c_network_session_membership::get_player(long player_index) const
{
    assert_tag_debug_untracked_jul_11_2011(1218, is_player_valid(player_index));
    return &m_players[player_index];
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __NETWORK_SESSION_MEMBERSHIP_H__
