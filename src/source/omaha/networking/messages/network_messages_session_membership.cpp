/* ---------- headers */

#include "omaha\networking\messages\network_messages_session_membership.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "networkinglib\simulation_profiler.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_session_membership.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_network_message_membership_update::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    long player_update_index;
    long peer_update_index;
    s_network_message_membership_update const * message = static_cast<s_network_message_membership_update const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(49, message_storage_size==sizeof(struct s_network_message_membership_update));
    assert_tag_debug_untracked_jul_11_2011(50, message->peer_update_count>=0 && message->peer_update_count<=2*k_network_maximum_machines_per_session);
    assert_tag_debug_untracked_jul_11_2011(51, message->player_update_count>=0 && message->player_update_count<=2*k_network_maximum_players_per_session);

    packet->push_structure("membership-update", -1, 0);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 1);
    packet->write_integer("update-number", message->update_number, 32);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 2);

    if (message->incremental_update_number == NONE)
    {
        packet->write_bool("complete-update", true);
    }
    else
    {
        packet->write_bool("complete-update", false);
        packet->write_integer("incremental-update-number", message->incremental_update_number, 32);
        packet->write_integer("baseline-checksum", message->baseline_checksum, 32);
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 3);
    packet->write_integer("peer-count", message->peer_update_count, 5);
    packet->write_integer("player-count", message->player_update_count, 5);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 4);

    for (peer_update_index = 0; peer_update_index < message->peer_update_count; peer_update_index++)
    {
        s_network_message_membership_update_peer const * peer = &message->peer_updates[peer_update_index];
        packet->write_integer("peer-index", peer->peer_index, 4);
        packet->write_integer("peer-update-type", peer->peer_update_type, 1);
        if (peer->peer_update_type == _network_peer_update_type_set)
        {
            packet->write_integer("peer-connection-state", peer->peer_connection_state, 4);
            assert_tag_debug_untracked_jul_11_2011(89, message->incremental_update_number != NONE || peer->peer_info_updated);
            packet->write_bool("peer-info-updated", peer->peer_info_updated);
            if (peer->peer_info_updated)
            {
                packet->write_secure_address("peer-address", &peer->peer_address);
                packet->write_raw_data("peer-join-nonce", &peer->join_nonce, 64);
                packet->write_integer("network-version-number", peer->network_version_number, 32);
                packet->write_integer("peer-creation-timestamp", peer->creation_timestamp, 32);
            }
            packet->write_bool("peer-properties-updated", peer->peer_properties_updated);
            if (peer->peer_properties_updated)
            {
                peer_properties_update_encode(packet, &peer->properties_update);
            }
        }
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 5);

    for (player_update_index = 0; player_update_index < message->player_update_count; player_update_index++)
    {
        s_network_message_membership_update_player const * player = &message->player_updates[player_update_index];
        assert_tag_debug_untracked_jul_11_2011(113, player->player_index>=0 && player->player_index<k_network_maximum_players_per_session);
        assert_tag_debug_untracked_jul_11_2011(114, player->player_update_type>=0 && player->player_update_type<k_network_player_update_type_count);
        packet->write_integer("player-index", player->player_index, 4);
        packet->write_integer("update-type", player->player_update_type, 1);
        if (player->player_update_type == _network_player_update_type_set)
        {
            packet->write_bool("player-location-updated", player->player_location_updated);
            if (player->player_location_updated)
            {
                packet->write_raw_data("identifier", &player->player_identifier, 64);
                packet->write_integer("peer-index", player->peer_index, 4);
                packet->write_integer("peer-output-user-index", player->peer_output_user_index, 2);
                packet->write_integer("player-addition-number", player->player_sequence_number, 20);
                packet->write_bool("player-occupies-a-public-slot", player->player_occupies_a_public_slot);
            }
            packet->write_bool("player-properties-updated", player->player_properties_updated);
            if (player->player_properties_updated)
            {
                packet->write_integer("player-update-number", player->player_update_number, 32);
                packet->write_integer("controller-index", player->controller_index + 1, 3);
                player_configuration_client_encode_simple(packet, &player->player_data.client, _player_configuration_encoding_simple);
                player_configuration_host_encode_simple(packet, &player->player_data.host, _player_configuration_encoding_simple);
                player->player_voice_settings.encode(packet);
            }
        }
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 6);

    packet->write_bool("player-addition-number-updated", message->player_sequence_number_updated);
    if (message->player_sequence_number_updated)
    {
        packet->write_integer("player-addition-number", message->player_sequence_number, 20);
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 7);

    packet->write_bool("leader-updated", message->leader_updated);
    if (message->leader_updated)
    {
        packet->write_integer("leader-peer_index", message->leader_peer_index, 4);
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 8);

    packet->write_bool("host-updated", message->host_updated);
    if (message->host_updated)
    {
        packet->write_integer("host-peer_index", message->host_peer_index, 4);
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 9);

    packet->write_bool("slot-counts-updated", message->slot_counts_updated);
    if (message->slot_counts_updated)
    {
        packet->write_integer("private-slot-count", message->private_slot_count, 5);
        packet->write_integer("public-slot-count", message->public_slot_count, 5);
        packet->write_bool("friends-only", message->friends_only);
        packet->write_bool("are-slots-locked", message->are_slots_locked);
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 10);

    packet->write_bool("party-nonce-updated", message->party_nonce_updated);
    if (message->party_nonce_updated)
    {
        packet->write_raw_data("party-nonce", &message->party_nonce, 64);
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 11);

    packet->write_integer("checksum", message->checksum, 32);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 12);
    packet->pop_structure("membership-update", -1);
}

bool c_network_message_membership_update::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_membership_update * message = static_cast<s_network_message_membership_update *>(message_storage);
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(211, message_storage_size==sizeof(struct s_network_message_membership_update));

    packet->push_structure("membership-update", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->update_number = static_cast<long>(packet->read_integer("update-number", 32));
    if (packet->read_bool("complete-update"))
    {
        message->incremental_update_number = NONE;
    }
    else
    {
        message->incremental_update_number = static_cast<long>(packet->read_integer("incremental-update-number", 32));
        message->baseline_checksum = packet->read_integer("baseline-checksum", 32);
    }
    message->peer_update_count = static_cast<short>(packet->read_integer("peer-count", 5));
    message->player_update_count = static_cast<short>(packet->read_integer("player-count", 5));
    if (VALID_COUNT(message->peer_update_count, 2 * k_network_maximum_machines_per_session)
        && VALID_COUNT(message->player_update_count, 2 * k_network_maximum_players_per_session))
    {
        long player_index;
        long peer_index;
        for (peer_index = 0; peer_index < message->peer_update_count; peer_index++)
        {
            s_network_message_membership_update_peer * peer = &message->peer_updates[peer_index];
            peer->peer_index = static_cast<long>(packet->read_integer("peer-index", 4));
            peer->peer_update_type = static_cast<e_network_peer_update_type>(packet->read_integer("peer-update-type", 1));
            success = success && VALID_INDEX(peer->peer_index, k_network_maximum_machines_per_session);
            success = success && VALID_INDEX(peer->peer_update_type, k_network_peer_update_type_count);
            if (peer->peer_update_type == _network_peer_update_type_set)
            {
                peer->peer_connection_state = static_cast<e_network_session_peer_state>(packet->read_integer("peer-connection-state", 4));
                success = success && VALID_INDEX(peer->peer_connection_state, k_network_session_peer_state_count);
                peer->peer_info_updated = packet->read_bool("peer-info-updated");
                if (peer->peer_info_updated)
                {
                    packet->read_secure_address("peer-address", &peer->peer_address);
                    packet->read_raw_data("peer-join-nonce", &peer->join_nonce, 64);
                    peer->network_version_number = static_cast<long>(packet->read_integer("network-version-number", 32));
                    peer->creation_timestamp = packet->read_integer("peer-creation-timestamp", 32);
                }
                peer->peer_properties_updated = packet->read_bool("peer-properties-updated");
                if (peer->peer_properties_updated)
                {
                    success = success && peer_properties_update_decode(packet, &peer->properties_update);
                }
            }
        }

        for (player_index = 0; player_index < message->player_update_count; player_index++)
        {
            s_network_message_membership_update_player * player = &message->player_updates[player_index];
            player->player_index = static_cast<long>(packet->read_integer("player-index", 4));
            player->player_update_type = static_cast<e_network_player_update_type>(packet->read_integer("update-type", 1));
            success = success && VALID_INDEX(player->player_index, k_network_maximum_players_per_session);
            success = success && VALID_INDEX(player->player_update_type, k_network_player_update_type_count);
            if (player->player_update_type == _network_player_update_type_set)
            {
                player->player_location_updated = packet->read_bool("player-location-updated");
                if (player->player_location_updated)
                {
                    packet->read_raw_data("identifier", &player->player_identifier, 64);
                    player->peer_index = static_cast<short>(packet->read_integer("peer-index", 4));
                    player->peer_output_user_index = static_cast<e_output_user_index>(packet->read_integer("peer-output-user-index", 2));
                    player->player_sequence_number = static_cast<long>(packet->read_integer("player-addition-number", 20));
                    player->player_occupies_a_public_slot = packet->read_bool("player-occupies-a-public-slot");
                    success = success && VALID_INDEX(player->peer_index, k_network_maximum_machines_per_session);
                    success = success && VALID_INDEX(player->peer_output_user_index, k_number_of_output_users);
                }
                player->player_properties_updated = packet->read_bool("player-properties-updated");
                if (player->player_properties_updated)
                {
                    player->player_update_number = static_cast<long>(packet->read_integer("player-update-number", 32));
                    player->controller_index = static_cast<e_controller_index>(packet->read_integer("controller-index", 3) - 1);
                    success = success && player_configuration_client_decode_simple(packet, &player->player_data.client, _player_configuration_encoding_simple);
                    success = success && player_configuration_host_decode_simple(packet, &player->player_data.host, _player_configuration_encoding_simple);
                    player->player_voice_settings.decode(packet);
                }
            }
        }
    }
    else
    {
        success = false;
    }

    message->player_sequence_number_updated = packet->read_bool("player-addition-number-updated");
    if (message->player_sequence_number_updated)
    {
        message->player_sequence_number = static_cast<long>(packet->read_integer("player-addition-number", 20));
    }
    message->leader_updated = packet->read_bool("leader-updated");
    if (message->leader_updated)
    {
        message->leader_peer_index = static_cast<long>(packet->read_integer("leader-peer_index", 4));
    }
    message->host_updated = packet->read_bool("host-updated");
    if (message->host_updated)
    {
        message->host_peer_index = static_cast<long>(packet->read_integer("host-peer_index", 4));
    }
    message->slot_counts_updated = packet->read_bool("slot-counts-updated");
    if (message->slot_counts_updated)
    {
        message->private_slot_count = static_cast<long>(packet->read_integer("private-slot-count", 5));
        message->public_slot_count = static_cast<long>(packet->read_integer("public-slot-count", 5));
        message->friends_only = packet->read_bool("friends-only");
        message->are_slots_locked = packet->read_bool("are-slots-locked");
    }
    message->party_nonce_updated = packet->read_bool("party-nonce-updated");
    if (message->party_nonce_updated)
    {
        packet->read_raw_data("party-nonce", &message->party_nonce, 64);
    }
    message->checksum = packet->read_integer("checksum", 32);
    packet->pop_structure("membership-update", -1);
    success = success && !packet->error_occurred();
    success = success && (message->incremental_update_number == NONE || message->incremental_update_number < message->update_number);
    return success;
}

void c_network_message_peer_properties::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_peer_properties const * message = static_cast<s_network_message_peer_properties const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(380, message_storage_size==sizeof(struct s_network_message_peer_properties));

    packet->push_structure("peer-properties", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_raw_data("secure-address", &message->secure_address, 288);
    peer_properties_update_encode(packet, &message->properties);
    packet->write_bool("properties_baseline_valid", message->properties_baseline_valid);
    if (message->properties_baseline_valid)
    {
        packet->write_raw_data("properties_baseline_checksum", &message->properties_baseline_checksum, 32);
    }
    packet->pop_structure("peer-properties", -1);
}

bool c_network_message_peer_properties::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_peer_properties * message = static_cast<s_network_message_peer_properties *>(message_storage);
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(406, message_storage_size==sizeof(struct s_network_message_peer_properties));

    packet->push_structure("peer-properties", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->read_raw_data("secure-address", &message->secure_address, 288);
    success = success && peer_properties_update_decode(packet, &message->properties);
    message->properties_baseline_valid = packet->read_bool("properties_baseline_valid");
    if (message->properties_baseline_valid)
    {
        packet->read_raw_data("properties_baseline_checksum", &message->properties_baseline_checksum, 32);
    }
    packet->pop_structure("peer-properties", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_delegate_leadership::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_delegate_leadership const * message = static_cast<s_network_message_delegate_leadership const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(435, message_storage_size==sizeof(struct s_network_message_delegate_leadership));

    packet->push_structure("delegate-leadership", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_secure_address("desired-leader-address", &message->desired_leader_address);
    packet->pop_structure("delegate-leadership", -1);
}

bool c_network_message_delegate_leadership::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_delegate_leadership * message = static_cast<s_network_message_delegate_leadership *>(message_storage);
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(455, message_storage_size==sizeof(struct s_network_message_delegate_leadership));

    packet->push_structure("delegate-leadership", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->read_secure_address("desired-leader-address", &message->desired_leader_address);
    packet->pop_structure("delegate-leadership", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_boot_machine::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_boot_machine const * message = static_cast<s_network_message_boot_machine const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(477, message_storage_size==sizeof(struct s_network_message_boot_machine));

    packet->push_structure("boot-machine", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("reason", message->reason, 4);
    packet->write_secure_address("boot-peer-address", &message->peer_address);
    packet->pop_structure("boot-machine", -1);
}

bool c_network_message_boot_machine::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_boot_machine * message = static_cast<s_network_message_boot_machine *>(message_storage);
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(497, message_storage_size==sizeof(struct s_network_message_boot_machine));

    packet->push_structure("boot-machine", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->reason = static_cast<e_network_session_boot_reason>(packet->read_integer("reason", 4));
    packet->read_secure_address("boot-peer-address", &message->peer_address);
    packet->pop_structure("boot-machine", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_player_add::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_player_add const * message = static_cast<s_network_message_player_add const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(520, message_storage_size==sizeof(struct s_network_message_player_add));
    assert_tag_debug_untracked_jul_11_2011(521, VALID_INDEX(message->output_user_index, k_number_of_output_users));
    assert_tag_debug_untracked_jul_11_2011(522, VALID_CONTROLLER(message->controller_index));

    packet->push_structure("player-add", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("output-user-index", message->output_user_index, 2);
    packet->write_raw_data("player-identifier", &message->player_identifier, 64);
    packet->write_integer("player-update-number", message->player_update_number, 32);
    packet->write_integer("controller-index", message->controller_index, 2);
    player_configuration_client_encode_simple(packet, &message->configuration, _player_configuration_encoding_simple);
    message->voice_settings.encode(packet);
    packet->pop_structure("player-add", -1);
}

bool c_network_message_player_add::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_player_add * message = static_cast<s_network_message_player_add *>(message_storage);
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(548, message_storage_size==sizeof(struct s_network_message_player_add));

    packet->push_structure("player-add", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->output_user_index = static_cast<e_output_user_index>(packet->read_integer("output-user-index", 2));
    packet->read_raw_data("player-identifier", &message->player_identifier, 64);
    message->player_update_number = static_cast<long>(packet->read_integer("player-update-number", 32));
    message->controller_index = static_cast<e_controller_index>(packet->read_integer("controller-index", 2));
    success = success && player_configuration_client_decode_simple(packet, &message->configuration, _player_configuration_encoding_simple);
    message->voice_settings.decode(packet);
    packet->pop_structure("player-add", -1);
    success = success && !packet->error_occurred();
    success = success && VALID_INDEX(message->output_user_index, k_number_of_output_users);
    success = success && VALID_CONTROLLER(message->controller_index);
    return success;
}

void c_network_message_player_refuse::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_player_refuse const * message = static_cast<s_network_message_player_refuse const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(579, message_storage_size==sizeof(struct s_network_message_player_refuse));

    packet->push_structure("player-refuse", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_raw_data("player-identifier", &message->player_identifier, 64);
    packet->write_integer("output-user-index", message->output_user_index, 2);
    packet->write_integer("refuse-reason", message->refuse_reason, 6);
    packet->pop_structure("player-refuse", -1);
}

bool c_network_message_player_refuse::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_player_refuse * message = static_cast<s_network_message_player_refuse *>(message_storage);
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(601, message_storage_size==sizeof(struct s_network_message_player_refuse));

    packet->push_structure("player-refuse", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    packet->read_raw_data("player-identifier", &message->player_identifier, 64);
    message->output_user_index = static_cast<e_output_user_index>(packet->read_integer("output-user-index", 2));
    message->refuse_reason = static_cast<e_network_join_refuse_reason>(packet->read_integer("refuse-reason", 6));
    packet->pop_structure("player-refuse", -1);
    success = success && !packet->error_occurred();
    return success;
}

void c_network_message_player_remove::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_player_remove const * message = static_cast<s_network_message_player_remove const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(625, message_storage_size==sizeof(struct s_network_message_player_remove));

    packet->push_structure("player-remove", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("output-user-index", message->output_user_index, 2);
    packet->pop_structure("player-remove", -1);
}

bool c_network_message_player_remove::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_player_remove * message = static_cast<s_network_message_player_remove *>(message_storage);
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(644, message_storage_size==sizeof(struct s_network_message_player_remove));

    packet->push_structure("player-remove", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->output_user_index = static_cast<e_output_user_index>(packet->read_integer("output-user-index", 2));
    packet->pop_structure("player-remove", -1);
    success = success && !packet->error_occurred();
    success = success && VALID_INDEX(message->output_user_index, k_number_of_output_users);
    return success;
}

void c_network_message_player_properties::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_player_properties const * message = static_cast<s_network_message_player_properties const *>(message_storage);

    assert_tag_debug_untracked_jul_11_2011(667, message_storage_size==sizeof(struct s_network_message_player_properties));

    packet->push_structure("player-properties", -1, 0);
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("output-user-index", message->output_user_index, 2);
    packet->write_integer("player-update-number", message->player_update_number, 32);
    packet->write_integer("controller-index", message->controller_index, 2);
    player_configuration_client_encode(packet, &message->configuration, _player_configuration_encoding_simple, message->update_flags);
    packet->write_bool("player_data_from_client_baseline_checksum_valid", message->player_data_from_client_baseline_checksum_valid);
    if (message->player_data_from_client_baseline_checksum_valid)
    {
        packet->write_raw_data("player_data_from_client_baseline_checksum", &message->player_data_from_client_baseline_checksum, 32);
    }
    message->voice_settings.encode(packet);
    packet->pop_structure("player-properties", -1);
}

bool c_network_message_player_properties::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_player_properties * message = static_cast<s_network_message_player_properties *>(message_storage);
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(703, message_storage_size==sizeof(struct s_network_message_player_properties));

    packet->push_structure("player-properties", -1, 0);
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->output_user_index = static_cast<e_output_user_index>(packet->read_integer("output-user-index", 2));
    message->player_update_number = static_cast<long>(packet->read_integer("player-update-number", 32));
    message->controller_index = static_cast<e_controller_index>(packet->read_integer("controller-index", 2));
    success = success && player_configuration_client_decode(packet, &message->configuration, _player_configuration_encoding_simple, &message->update_flags);
    message->player_data_from_client_baseline_checksum_valid = packet->read_bool("player_data_from_client_baseline_checksum_valid");
    if (message->player_data_from_client_baseline_checksum_valid)
    {
        packet->read_raw_data("player_data_from_client_baseline_checksum", &message->player_data_from_client_baseline_checksum, 32);
    }
    message->voice_settings.decode(packet);
    packet->pop_structure("player-properties", -1);
    success = success && !packet->error_occurred();
    success = success && VALID_INDEX(message->output_user_index, k_number_of_output_users);
    success = success && VALID_CONTROLLER(message->controller_index);
    return success;
}

bool c_network_message_player_properties::compare(long message_storage_size, void * message_storage_a, void * message_storage_b)
{
    bool result = true;
    s_network_message_player_properties * message_a = static_cast<s_network_message_player_properties *>(message_storage_a);
    s_network_message_player_properties * message_b = static_cast<s_network_message_player_properties *>(message_storage_b);

    assert_tag_debug_untracked_jul_11_2011(744, message_storage_size==sizeof(s_network_message_player_properties));

    player_configuration_client_clear_for_comparison(&message_a->configuration, _player_configuration_encoding_simple, message_a->update_flags);
    player_configuration_client_clear_for_comparison(&message_b->configuration, _player_configuration_encoding_simple, message_b->update_flags);
    return result;
}

void c_network_message_player_properties::dispose(long message_storage_size, void * message_storage)
{
}

void network_message_types_register_session_membership(c_network_message_type_collection * message_collection)
{
    assert_tag_debug_untracked_jul_11_2011(772, message_collection);

    message_collection->register_message_type(
        _network_message_type_membership_update,
        "membership-update",
        0,
        sizeof(struct s_network_message_membership_update),
        sizeof(struct s_network_message_membership_update),
        c_network_message_membership_update::encode,
        c_network_message_membership_update::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_peer_properties,
        "peer-properties",
        0,
        sizeof(struct s_network_message_peer_properties),
        sizeof(struct s_network_message_peer_properties),
        c_network_message_peer_properties::encode,
        c_network_message_peer_properties::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_delegate_leadership,
        "delegate-leadership",
        0,
        sizeof(struct s_network_message_delegate_leadership),
        sizeof(struct s_network_message_delegate_leadership),
        c_network_message_delegate_leadership::encode,
        c_network_message_delegate_leadership::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_boot_machine,
        "boot-machine",
        0,
        sizeof(struct s_network_message_boot_machine),
        sizeof(struct s_network_message_boot_machine),
        c_network_message_boot_machine::encode,
        c_network_message_boot_machine::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_player_add,
        "player-add",
        0,
        sizeof(struct s_network_message_player_add),
        sizeof(struct s_network_message_player_add),
        c_network_message_player_add::encode,
        c_network_message_player_add::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_player_refuse,
        "player-refuse",
        0,
        sizeof(struct s_network_message_player_refuse),
        sizeof(struct s_network_message_player_refuse),
        c_network_message_player_refuse::encode,
        c_network_message_player_refuse::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_player_remove,
        "player-remove",
        0,
        sizeof(struct s_network_message_player_remove),
        sizeof(struct s_network_message_player_remove),
        c_network_message_player_remove::encode,
        c_network_message_player_remove::decode,
        NULL,
        NULL);
    message_collection->register_message_type(
        _network_message_type_player_properties,
        "player-properties",
        0,
        sizeof(struct s_network_message_player_properties),
        sizeof(struct s_network_message_player_properties),
        c_network_message_player_properties::encode,
        c_network_message_player_properties::decode,
        c_network_message_player_properties::compare,
        c_network_message_player_properties::dispose);
}

/* ---------- private code */
