#include "omaha\networking\messages\network_messages_session_protocol.h"

#include <string.h>

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\messages\network_messages_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_game.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_session_protocol.cpp"

enum
{
    k_network_time_synchronize_stage_count = 2,
};

extern void network_matchmaking_search_party_properties_encode(c_bitstream * packet, s_matchmaking_search_party_properties const * properties);
extern bool network_matchmaking_search_party_properties_decode(c_bitstream * packet, s_matchmaking_search_party_properties * properties);

static char const * const k_join_refuse_reason_strings[k_network_join_refuse_reason_count] =
{
    "no-reason-given",
    "tried-to-join-self",
    "could-not-connect",
    "join-timed-out",
    "not-found",
    "privacy-mode",
    "not-joinable",
    "session-full",
    "alpha-split-screen",
    "session-disbanded",
    "session-booted",
    "address-invalid",
    "address-failed",
    "too-many-observers",
    "aborted",
    "abort-ignored",
    "wrong-payload-type",
    "no-reservation",
    "in-matchmaking",
    "player-count-zero",
    "player-not-online-enabled",
    "player-add-pending",
    "player-add-failed",
    "host-time-out",
    "rejected-by-host",
    "peer-version-too-low",
    "host-version-too-low",
    "executable-type-mismatch",
    "holding-in-queue",
    "holding-in-queue-joining",
    "film-in-progress",
    "campaign-in-progress",
    "user-content-not-allowed",
    "joining-to-joining-host-aborted",
    "joining-to-joining-host-timed-out",
    "survival-in-progress",
};

static char const * const k_election_refuse_reason_strings[k_network_election_refuse_reason_count] =
{
    "no-reason-given",
    "no-session",
    "not-established",
    "leaving",
    "still-connected",
    "local-host",
    "alternate-host",
    "decision-corrupt",
    "waiting-for-update",
    "unknown-stranger",
    "give-up",
};

void c_network_message_join_request::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_join_request const * message = static_cast<s_network_message_join_request const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(121, message_storage_size==sizeof(struct s_network_message_join_request));
    assert_tag_debug_untracked_jul_11_2011(122, message->protocol_version==get_network_protocol_version());
    assert_tag_debug_untracked_jul_11_2011(123, message->join_request.joining_peer_count>0 && message->join_request.joining_peer_count<=k_network_maximum_machines_per_session);

    packet->push_structure("join-request", -1, 0);
    packet->write_integer("protocol", message->protocol_version, 16);
    packet->write_integer("minimum-network-version", static_cast<unsigned short>(message->executable_version_min), 16);
    packet->write_integer("current-network-version", static_cast<unsigned short>(message->executable_version_max), 16);
    packet->write_integer("executable-type", message->executable_type, 3);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_raw_data("join-nonce", &message->join_request.join_nonce, 64);
    packet->write_integer("joining-peer-count", message->join_request.joining_peer_count, 5);
    for (long peer_index = 0; peer_index < message->join_request.joining_peer_count; ++peer_index)
    {
        packet->write_secure_address("joining-peer-address", &message->join_request.joining_peers[peer_index].peer_address);
        packet->write_integer("joining-network-version-number", static_cast<unsigned short>(message->join_request.joining_peers[peer_index].joining_network_version_number), 16);
        for (e_input_user_index input_user = first_input_user(); input_user != _input_user_none; input_user = next_input_user(input_user))
        {
            bool valid = (message->join_request.joining_peers[peer_index].input_user_player_index[input_user] != NONE);
            packet->write_bool("joining-peer-player-valid", valid);
            if (valid)
            {
                packet->write_integer("input-user-player-index", message->join_request.joining_peers[peer_index].input_user_player_index[input_user], 5);
            }
        }
    }
    packet->write_integer("joining-player-count", message->join_request.joining_player_count, 5);
    for (long player_index = 0; player_index < message->join_request.joining_player_count; ++player_index)
    {
        packet->write_raw_data("joining-peer-player-id", &message->join_request.joining_players[player_index].player_id, 64);
        packet->write_raw_data("joining-peer-player-xuids", &message->join_request.joining_players[player_index].player_xuid, 64);
        packet->write_bool("joining-peer-is-silver-or-gold-live", message->join_request.joining_players[player_index].is_silver_or_gold_live);
        packet->write_bool("joining-peer-is-online-enabled", message->join_request.joining_players[player_index].is_online_enabled);
        packet->write_bool("joining-peer-is-user-created-content-allowed", message->join_request.joining_players[player_index].is_user_created_content_allowed);
        packet->write_bool("joining-peer-is-friend-created-content-allowed", message->join_request.joining_players[player_index].is_friend_created_content_allowed);
    }
    packet->write_bool("join-from-recruiting", message->join_request.join_from_recruiting);
    packet->write_enum("payload-type", message->join_request.payload_type);
    if (message->join_request.payload_type == _network_session_type_2)
    {
        network_matchmaking_search_party_properties_encode(packet, &message->join_request.matchmaking_search_party_properties);
    }
    packet->pop_structure("join-request", -1);
}

bool c_network_message_join_request::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_join_request * message = static_cast<s_network_message_join_request *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(189, message_storage_size==sizeof(struct s_network_message_join_request));

    packet->push_structure("join-request", -1, 0);
    message->protocol_version = static_cast<unsigned short>(packet->read_integer("protocol", 16));
    message->executable_version_min = static_cast<short>(packet->read_integer("minimum-network-version", 16));
    message->executable_version_max = static_cast<short>(packet->read_integer("current-network-version", 16));
    message->executable_type = packet->read_integer("executable-type", 3);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->read_raw_data("join-nonce", &message->join_request.join_nonce, 64);
    message->join_request.joining_peer_count = packet->read_integer("joining-peer-count", 5);
    for (long peer_index = 0; peer_index < message->join_request.joining_peer_count; ++peer_index)
    {
        packet->read_secure_address("joining-peer-address", &message->join_request.joining_peers[peer_index].peer_address);
        message->join_request.joining_peers[peer_index].joining_network_version_number = static_cast<short>(packet->read_integer("joining-network-version-number", 16));
        for (e_input_user_index input_user = first_input_user(); input_user != _input_user_none; input_user = next_input_user(input_user))
        {
            bool valid = packet->read_bool("joining-peer-player-valid");
            if (valid)
            {
                message->join_request.joining_peers[peer_index].input_user_player_index[input_user] = packet->read_integer("input-user-player-index", 5);
            }
            else
            {
                message->join_request.joining_peers[peer_index].input_user_player_index[input_user] = NONE;
            }
        }
    }
    message->join_request.joining_player_count = packet->read_integer("joining-player-count", 5);
    for (long player_index = 0; player_index < message->join_request.joining_player_count; ++player_index)
    {
        packet->read_raw_data("joining-peer-player-id", &message->join_request.joining_players[player_index].player_id, 64);
        packet->read_raw_data("joining-peer-player-xuids", &message->join_request.joining_players[player_index].player_xuid, 64);
        message->join_request.joining_players[player_index].is_silver_or_gold_live = packet->read_bool("joining-peer-is-silver-or-gold-live");
        message->join_request.joining_players[player_index].is_online_enabled = packet->read_bool("joining-peer-is-online-enabled");
        message->join_request.joining_players[player_index].is_user_created_content_allowed = packet->read_bool("joining-peer-is-user-created-content-allowed");
        message->join_request.joining_players[player_index].is_friend_created_content_allowed = packet->read_bool("joining-peer-is-friend-created-content-allowed");
    }
    message->join_request.join_from_recruiting = packet->read_bool("join-from-recruiting");
    packet->read_enum("payload-type", &message->join_request.payload_type);
    if (message->join_request.payload_type == _network_session_type_2)
    {
        success = success && network_matchmaking_search_party_properties_decode(packet, &message->join_request.matchmaking_search_party_properties);
    }
    packet->pop_structure("join-request", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_peer_connect::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_peer_connect const * message = static_cast<s_network_message_peer_connect const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(259, message_storage_size==sizeof(struct s_network_message_peer_connect));
    packet->push_structure("peer-connect", -1, 0);
    packet->write_integer("protocol", message->protocol_version, 16);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_raw_data("join-nonce", &message->join_nonce, 64);
    packet->pop_structure("peer-connect", -1);
}

bool c_network_message_peer_connect::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_peer_connect * message = static_cast<s_network_message_peer_connect *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(280, message_storage_size==sizeof(struct s_network_message_peer_connect));
    packet->push_structure("peer-connect", -1, 0);
    message->protocol_version = static_cast<unsigned short>(packet->read_integer("protocol", 16));
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->read_raw_data("join-nonce", &message->join_nonce, 64);
    packet->pop_structure("peer-connect", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_join_abort::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_join_abort const * message = static_cast<s_network_message_join_abort const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(304, message_storage_size==sizeof(struct s_network_message_join_abort));
    packet->push_structure("join-abort", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_raw_data("join-nonce", &message->join_nonce, 64);
    packet->write_bool("leaving", message->m_unknown_10);
    packet->pop_structure("join-abort", -1);
}

bool c_network_message_join_abort::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_join_abort * message = static_cast<s_network_message_join_abort *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(324, message_storage_size==sizeof(struct s_network_message_join_abort));
    packet->push_structure("join-abort", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->read_raw_data("join-nonce", &message->join_nonce, 64);
    message->m_unknown_10 = packet->read_bool("leaving");
    packet->pop_structure("join-abort", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_join_refuse::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_join_refuse const * message = static_cast<s_network_message_join_refuse const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(345, message_storage_size==sizeof(struct s_network_message_join_refuse));
    packet->push_structure("join-refuse", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("reason", message->reason, 6);
    packet->pop_structure("join-refuse", -1);
}

bool c_network_message_join_refuse::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_join_refuse * message = static_cast<s_network_message_join_refuse *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(363, message_storage_size==sizeof(struct s_network_message_join_refuse));
    packet->push_structure("join-refuse", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->reason = packet->read_integer("reason", 6);
    packet->pop_structure("join-refuse", -1);
    bool success = !packet->error_occurred();
    return success;
}

void c_network_message_leave_session::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_leave_session const * message = static_cast<s_network_message_leave_session const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(383, message_storage_size==sizeof(struct s_network_message_leave_session));
    packet->push_structure("leave-session", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("leave-session", -1);
}

bool c_network_message_leave_session::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_leave_session * message = static_cast<s_network_message_leave_session *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(400, message_storage_size==sizeof(struct s_network_message_leave_session));
    packet->push_structure("leave-session", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("leave-session", -1);
    bool success = !packet->error_occurred();
    return success;
}

void c_network_message_leave_acknowledge::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_leave_acknowledge const * message = static_cast<s_network_message_leave_acknowledge const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(419, message_storage_size==sizeof(struct s_network_message_leave_acknowledge));
    packet->push_structure("leave-acknowledge", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("leave-acknowledge", -1);
}

bool c_network_message_leave_acknowledge::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_leave_acknowledge * message = static_cast<s_network_message_leave_acknowledge *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(436, message_storage_size==sizeof(struct s_network_message_leave_acknowledge));
    packet->push_structure("leave-acknowledge", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("leave-acknowledge", -1);
    bool success = !packet->error_occurred();
    return success;
}

void c_network_message_session_disband::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_session_disband const * message = static_cast<s_network_message_session_disband const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(455, message_storage_size==sizeof(struct s_network_message_session_disband));
    packet->push_structure("session-disband", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("session-disband", -1);
}

bool c_network_message_session_disband::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_session_disband * message = static_cast<s_network_message_session_disband *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(472, message_storage_size==sizeof(struct s_network_message_session_disband));
    packet->push_structure("session-disband", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("session-disband", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_session_boot::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_session_boot const * message = static_cast<s_network_message_session_boot const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(491, message_storage_size==sizeof(struct s_network_message_session_boot));
    packet->push_structure("session-boot", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("reason", message->reason, 4);
    packet->pop_structure("session-boot", -1);
}

bool c_network_message_session_boot::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_session_boot * message = static_cast<s_network_message_session_boot *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(509, message_storage_size==sizeof(struct s_network_message_session_boot));
    packet->push_structure("session-boot", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->reason = static_cast<e_network_session_boot_reason>(packet->read_integer("reason", 4));
    packet->pop_structure("session-boot", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_host_handoff::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_host_handoff const * message = static_cast<s_network_message_host_handoff const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(529, message_storage_size==sizeof(struct s_network_message_host_handoff));
    vassert_tag_debug_untracked_jul_11_2011(530, message->m_unknown_2C >= 0 && message->m_unknown_2C <= k_network_maximum_machines_per_session, "message->new_host_peer_index>=0 && message->new_host_peer_index<=k_network_maximum_machines_per_session");
    packet->push_structure("host-handoff", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("host-peer-index", message->m_unknown_2C, 4);
    packet->write_secure_address("host-address", &message->m_unknown_08);
    packet->pop_structure("host-handoff", -1);
}

bool c_network_message_host_handoff::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_host_handoff * message = static_cast<s_network_message_host_handoff *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(550, message_storage_size==sizeof(struct s_network_message_host_handoff));
    packet->push_structure("host-handoff", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->m_unknown_2C = static_cast<short>(packet->read_integer("host-peer-index", 4));
    packet->read_secure_address("host-address", &message->m_unknown_08);
    packet->pop_structure("host-handoff", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_peer_handoff::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_peer_handoff const * message = static_cast<s_network_message_peer_handoff const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(572, message_storage_size==sizeof(struct s_network_message_peer_handoff));
    vassert_tag_debug_untracked_jul_11_2011(573, message->m_unknown_2C >= 0 && message->m_unknown_2C <= k_network_maximum_machines_per_session, "message->new_host_peer_index>=0 && message->new_host_peer_index<=k_network_maximum_machines_per_session");
    packet->push_structure("peer-handoff", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("peer-index", message->m_unknown_2C, 4);
    packet->write_secure_address("peer-address", &message->m_unknown_08);
    packet->pop_structure("peer-handoff", -1);
}

bool c_network_message_peer_handoff::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_peer_handoff * message = static_cast<s_network_message_peer_handoff *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(593, message_storage_size==sizeof(struct s_network_message_peer_handoff));
    packet->push_structure("peer-handoff", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->m_unknown_2C = static_cast<short>(packet->read_integer("peer-index", 4));
    packet->read_secure_address("peer-address", &message->m_unknown_08);
    packet->pop_structure("peer-handoff", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_host_transition::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_host_transition const * message = static_cast<s_network_message_host_transition const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(615, message_storage_size==sizeof(struct s_network_message_host_transition));
    packet->push_structure("host-transition", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    message->speculative_migration.encode(packet);
    packet->pop_structure("host-transition", -1);
}

bool c_network_message_host_transition::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_host_transition * message = static_cast<s_network_message_host_transition *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(633, message_storage_size==sizeof(struct s_network_message_host_transition));
    packet->push_structure("host-transition", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->speculative_migration.decode(packet);
    packet->pop_structure("host-transition", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_host_reestablish::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_host_reestablish const * message = static_cast<s_network_message_host_reestablish const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(653, message_storage_size==sizeof(struct s_network_message_host_reestablish));
    packet->push_structure("host-reestablish", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_raw_data("new-session-id", &message->description.id, 64);
    packet->write_raw_data("new-session-host-address", &message->description.host_address, 288);
    packet->write_raw_data("new-session-key", &message->description.key, 128);
    packet->write_integer("secure-key-platform", message->platform, 1);
    packet->pop_structure("host-reestablish", -1);
}

bool c_network_message_host_reestablish::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_host_reestablish * message = static_cast<s_network_message_host_reestablish *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(675, message_storage_size==sizeof(struct s_network_message_host_reestablish));
    packet->push_structure("host-reestablish", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->read_raw_data("new-session-id", &message->description.id, 64);
    packet->read_raw_data("new-session-host-address", &message->description.host_address, 288);
    packet->read_raw_data("new-session-key", &message->description.key, 128);
    message->platform = static_cast<e_transport_platform>(packet->read_integer("secure-key-platform", 1));
    packet->pop_structure("host-reestablish", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_host_decline::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_host_decline const * message = static_cast<s_network_message_host_decline const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(698, message_storage_size==sizeof(struct s_network_message_host_decline));
    packet->push_structure("host-decline", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_bool("session-exists", message->session_exists);
    if (message->session_exists)
    {
        packet->write_bool("peer-exists", message->peer_exists);
        packet->write_bool("host-exists", message->has_host);
        if (message->has_host)
        {
            packet->write_secure_address("host-address", &message->host_address);
        }
    }
    packet->pop_structure("host-decline", -1);
}

bool c_network_message_host_decline::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_host_decline * message = static_cast<s_network_message_host_decline *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(725, message_storage_size==sizeof(struct s_network_message_host_decline));
    packet->push_structure("host-decline", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->session_exists = packet->read_bool("session-exists");
    if (message->session_exists)
    {
        message->peer_exists = packet->read_bool("peer-exists");
        message->has_host = packet->read_bool("host-exists");
        if (message->has_host)
        {
            packet->read_secure_address("host-address", &message->host_address);
        }
    }
    packet->pop_structure("host-decline", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_peer_reestablish::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_peer_reestablish const * message = static_cast<s_network_message_peer_reestablish const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(754, message_storage_size==sizeof(struct s_network_message_peer_reestablish));
    packet->push_structure("peer-reestablish", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("peer-reestablish", -1);
}

bool c_network_message_peer_reestablish::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_peer_reestablish * message = static_cast<s_network_message_peer_reestablish *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(771, message_storage_size==sizeof(struct s_network_message_peer_reestablish));
    packet->push_structure("peer-reestablish", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("peer-reestablish", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_peer_establish::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_peer_establish const * message = static_cast<s_network_message_peer_establish const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(790, message_storage_size==sizeof(struct s_network_message_peer_establish));
    packet->push_structure("peer-establish", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("peer-establish", -1);
}

bool c_network_message_peer_establish::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_peer_establish * message = static_cast<s_network_message_peer_establish *>(message_storage);
    bool success = true;
    vassert_tag_debug_untracked_jul_11_2011(807, message_storage_size==sizeof(struct s_network_message_peer_establish), "message_storage_size==sizeof(struct s_network_message_peer_reestablish)");
    packet->push_structure("peer-establish", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->pop_structure("peer-establish", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_election::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_election const * message = static_cast<s_network_message_election const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(826, message_storage_size==sizeof(struct s_network_message_election));
    packet->push_structure("election", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_secure_address("previous-host-address", &message->decision.host_address);
    packet->write_integer("lost-connection-to-host", message->decision.disconnected_peers, 16);
    packet->write_integer("peer-count", message->decision.current_peer_count, 5);
    for (long peer_index = 0; peer_index < message->decision.current_peer_count; ++peer_index)
    {
        packet->write_secure_address("peer-address", &message->decision.current_peers[peer_index]);
        packet->write_integer("connectivity", message->decision.peer_masks[peer_index], 16);
    }
    packet->pop_structure("election", -1);
}

bool c_network_message_election::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_election * message = static_cast<s_network_message_election *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(856, message_storage_size==sizeof(struct s_network_message_election));
    packet->push_structure("election", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->read_secure_address("previous-host-address", &message->decision.host_address);
    message->decision.disconnected_peers = packet->read_integer("lost-connection-to-host", 16);
    message->decision.current_peer_count = packet->read_integer("peer-count", 5);
    success = success && (static_cast<unsigned long>(message->decision.current_peer_count) <= k_network_maximum_machines_per_session);
    if (success)
    {
        for (long peer_index = 0; peer_index < message->decision.current_peer_count; ++peer_index)
        {
            packet->read_secure_address("peer-address", &message->decision.current_peers[peer_index]);
            message->decision.peer_masks[peer_index] = packet->read_integer("connectivity", 16);
        }
    }
    packet->pop_structure("election", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_election_refuse::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_election_refuse const * message = static_cast<s_network_message_election_refuse const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(894, message_storage_size==sizeof(struct s_network_message_election_refuse));
    vassert_tag_debug_untracked_jul_11_2011(895, message->reason>_network_election_refuse_reason_none && message->reason<k_network_election_refuse_reason_count, "message->refuse_reason>_network_election_refuse_reason_none && message->refuse_reason<k_network_election_refuse_reason_count");
    packet->push_structure("election-refuse", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("refusal-reason", message->reason, 4);
    packet->write_bool("alternate-host-valid", message->has_alternate);
    if (message->has_alternate)
    {
        packet->write_secure_address("alternate-host-address", &message->alternate);
    }
    packet->pop_structure("election-refuse", -1);
}

bool c_network_message_election_refuse::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_election_refuse * message = static_cast<s_network_message_election_refuse *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(920, message_storage_size==sizeof(struct s_network_message_election_refuse));
    packet->push_structure("election-refuse", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->reason = static_cast<e_network_election_refuse_reason>(packet->read_integer("refusal-reason", 4));
    message->has_alternate = packet->read_bool("alternate-host-valid");
    if (message->has_alternate)
    {
        packet->read_secure_address("alternate-host-address", &message->alternate);
    }
    packet->pop_structure("election-refuse", -1);
    success = success && !packet->error_occurred();
    success = success && (message->reason > _network_election_refuse_reason_none && message->reason < k_network_election_refuse_reason_count);
    return success;
}

void c_network_message_security::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_security const * message = static_cast<s_network_message_security const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(947, message_storage_size==sizeof(struct s_network_message_security));
    packet->push_structure("security", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_enum("type", message->type);
    packet->write_integer("challenging_peer_index", message->challenging_peer_index, 4);
    packet->write_integer("challenged_peer_index", message->challenged_peer_index, 4);
    packet->write_raw_data("salt", &message->salt, 128);
    if (message->type == _network_message_security_type_1)
    {
        packet->write_raw_data("hash", &message->hash, 160);
    }
    packet->pop_structure("security", -1);
}

bool c_network_message_security::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_security * message = static_cast<s_network_message_security *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(977, message_storage_size==sizeof(struct s_network_message_security));
    packet->push_structure("security", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->read_enum("type", &message->type);
    message->challenging_peer_index = packet->read_integer("challenging_peer_index", 4);
    message->challenged_peer_index = packet->read_integer("challenged_peer_index", 4);
    packet->read_raw_data("salt", &message->salt, 128);
    if (message->type == _network_message_security_type_1)
    {
        packet->read_raw_data("hash", &message->hash, 160);
    }
    packet->pop_structure("security", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_time_synchronize::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_time_synchronize const * message = static_cast<s_network_message_time_synchronize const *>(message_storage);
    assert_tag_debug_untracked_jul_11_2011(1009, message_storage_size==sizeof(struct s_network_message_time_synchronize));
    vassert_tag_debug_untracked_jul_11_2011(1010, message->m_unknown_18>=0 && message->m_unknown_18<k_network_time_synchronize_stage_count, "message->synchronization_stage>=0 && message->synchronization_stage<k_network_time_synchronize_stage_count");
    assert_tag_debug_untracked_jul_11_2011(1011, network_session_time_exists(&message->session_id));

    packet->push_structure("time-synchronize", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("synchronization-stage", message->m_unknown_18, 1);
    switch (message->m_unknown_18)
    {
    case 0:
    {
        unsigned long client_timestamp = network_time_get_exact();
        vassert_tag_debug_untracked_jul_11_2011(1026, message->client_timestamp[0]==NONE, "message->client_timestamps[0]==NONE");
        vassert_tag_debug_untracked_jul_11_2011(1027, message->client_timestamp[1]==NONE, "message->client_timestamps[1]==NONE");
        vassert_tag_debug_untracked_jul_11_2011(1028, message->authority_timestamp[0]==NONE, "message->authority_timestamps[0]==NONE");
        vassert_tag_debug_untracked_jul_11_2011(1029, message->authority_timestamp[1]==NONE, "message->authority_timestamps[1]==NONE");
        packet->write_integer("client-timestamp-0", client_timestamp, 32);
        break;
    }
    case 1:
    {
        unsigned long authority_timestamp = network_session_time_get_time(&message->session_id);
        vassert_tag_debug_untracked_jul_11_2011(1039, message->client_timestamp[1]==NONE, "message->client_timestamps[1]==NONE");
        vassert_tag_debug_untracked_jul_11_2011(1040, message->authority_timestamp[1]==NONE, "message->authority_timestamps[1]==NONE");
        packet->write_integer("client-timestamp-0", message->client_timestamp[0], 32);
        packet->write_integer("authority-timestamp-0", message->authority_timestamp[0], 32);
        packet->write_integer("authority-timestamp-1", authority_timestamp, 32);
        break;
    }
    default:
        vassert_tag_debug_untracked_jul_11_2011(1048, false, "unreachable");
        break;
    }
    packet->pop_structure("time-synchronize", -1);
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

bool c_network_message_time_synchronize::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_time_synchronize * message = static_cast<s_network_message_time_synchronize *>(message_storage);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(1065, message_storage_size==sizeof(struct s_network_message_time_synchronize));
    packet->push_structure("time-synchronize", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->m_unknown_18 = packet->read_integer("synchronization-stage", 1);
    success = success && !packet->error_occurred();
    success = success && (message->m_unknown_18 >= 0 && message->m_unknown_18 < k_network_time_synchronize_stage_count);
    if (success)
    {
        switch (message->m_unknown_18)
        {
        case 0:
            message->client_timestamp[0] = packet->read_integer("client-timestamp-0", 32);
            message->client_timestamp[1] = NONE;
            message->authority_timestamp[0] = network_session_time_get_time(&message->session_id);
            message->authority_timestamp[1] = NONE;
            break;
        case 1:
            message->client_timestamp[0] = packet->read_integer("client-timestamp-0", 32);
            message->client_timestamp[1] = network_time_get_exact();
            message->authority_timestamp[0] = packet->read_integer("authority-timestamp-0", 32);
            message->authority_timestamp[1] = packet->read_integer("authority-timestamp-1", 32);
            break;
        default:
            vassert_tag_debug_untracked_jul_11_2011(1099, false, "unreachable");
            break;
        }
    }
    packet->pop_structure("time-synchronize", -1);
    return success;
}

bool c_network_message_time_synchronize::compare(long message_storage_size, void * message_a, void * message_b)
{
    s_network_message_time_synchronize * message = static_cast<s_network_message_time_synchronize *>(message_b);
    assert_tag_debug_untracked_jul_11_2011(1115, message_storage_size==sizeof(struct s_network_message_time_synchronize));
    memset(message->client_timestamp, NONE, sizeof(message->client_timestamp));
    memset(message->authority_timestamp, NONE, sizeof(message->authority_timestamp));
    return true;
}

void c_network_message_time_synchronize::dispose(long message_storage_size, void * message_storage)
{
}

void network_message_types_register_session_protocol(c_network_message_type_collection * message_collection)
{
    assert_tag_debug_untracked_jul_11_2011(1137, message_collection);
    message_collection->register_message_type(_network_message_type_join_request, "join-request", 0, sizeof(s_network_message_join_request), sizeof(s_network_message_join_request), &c_network_message_join_request::encode, &c_network_message_join_request::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_peer_connect, "peer-connect", 0, sizeof(s_network_message_peer_connect), sizeof(s_network_message_peer_connect), &c_network_message_peer_connect::encode, &c_network_message_peer_connect::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_join_abort, "join-abort", 0, sizeof(s_network_message_join_abort), sizeof(s_network_message_join_abort), &c_network_message_join_abort::encode, &c_network_message_join_abort::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_join_refuse, "join-refuse", 0, sizeof(s_network_message_join_refuse), sizeof(s_network_message_join_refuse), &c_network_message_join_refuse::encode, &c_network_message_join_refuse::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_leave_session, "leave-session", 0, sizeof(s_network_message_leave_session), sizeof(s_network_message_leave_session), &c_network_message_leave_session::encode, &c_network_message_leave_session::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_leave_acknowledge, "leave-acknowledge", 0, sizeof(s_network_message_leave_acknowledge), sizeof(s_network_message_leave_acknowledge), &c_network_message_leave_acknowledge::encode, &c_network_message_leave_acknowledge::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_session_disband, "session-disband", 0, sizeof(s_network_message_session_disband), sizeof(s_network_message_session_disband), &c_network_message_session_disband::encode, &c_network_message_session_disband::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_session_boot, "session-boot", 0, sizeof(s_network_message_session_boot), sizeof(s_network_message_session_boot), &c_network_message_session_boot::encode, &c_network_message_session_boot::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_host_handoff, "host-handoff", 0, sizeof(s_network_message_host_handoff), sizeof(s_network_message_host_handoff), &c_network_message_host_handoff::encode, &c_network_message_host_handoff::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_peer_handoff, "peer-handoff", 0, sizeof(s_network_message_peer_handoff), sizeof(s_network_message_peer_handoff), &c_network_message_peer_handoff::encode, &c_network_message_peer_handoff::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_host_transition, "host-transition", 0, sizeof(s_network_message_host_transition), sizeof(s_network_message_host_transition), &c_network_message_host_transition::encode, &c_network_message_host_transition::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_host_reestablish, "host-reestablish", 0, sizeof(s_network_message_host_reestablish), sizeof(s_network_message_host_reestablish), &c_network_message_host_reestablish::encode, &c_network_message_host_reestablish::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_host_decline, "host-decline", 0, sizeof(s_network_message_host_decline), sizeof(s_network_message_host_decline), &c_network_message_host_decline::encode, &c_network_message_host_decline::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_peer_reestablish, "peer-reestablish", 0, sizeof(s_network_message_peer_reestablish), sizeof(s_network_message_peer_reestablish), &c_network_message_peer_reestablish::encode, &c_network_message_peer_reestablish::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_peer_establish, "peer-establish", 0, sizeof(s_network_message_peer_establish), sizeof(s_network_message_peer_establish), &c_network_message_peer_establish::encode, &c_network_message_peer_establish::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_election, "election", 0, sizeof(s_network_message_election), sizeof(s_network_message_election), &c_network_message_election::encode, &c_network_message_election::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_election_refuse, "election-refuse", 0, sizeof(s_network_message_election_refuse), sizeof(s_network_message_election_refuse), &c_network_message_election_refuse::encode, &c_network_message_election_refuse::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_security, "security", 0, sizeof(s_network_message_security), sizeof(s_network_message_security), &c_network_message_security::encode, &c_network_message_security::decode, NULL, NULL);
    message_collection->register_message_type(_network_message_type_time_synchronize, "time-synchronize", 0, sizeof(s_network_message_time_synchronize), sizeof(s_network_message_time_synchronize), &c_network_message_time_synchronize::encode, &c_network_message_time_synchronize::decode, &c_network_message_time_synchronize::compare, &c_network_message_time_synchronize::dispose);
}

char const * network_message_join_refuse_get_reason_string(long reason)
{
    char const * result = "<unknown>";
    if (reason >= 0 && reason < k_network_join_refuse_reason_count)
    {
        result = k_join_refuse_reason_strings[reason];
    }
    return result;
}

char const * network_message_election_refuse_get_reason_string(long reason)
{
    char const * result = "<unknown>";
    if (reason >= 0 && reason < k_network_election_refuse_reason_count)
    {
        result = k_election_refuse_reason_strings[reason];
    }
    return result;
}
