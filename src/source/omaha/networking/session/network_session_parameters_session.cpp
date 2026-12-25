#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_session.cpp"

/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_session.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\game\player_control.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include "omaha\networking\logic\network_active_roster_join_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void remote_join_data_encode_function(
    c_bitstream * packet,
    void const * update_message,
    long update_message_size)
{
    s_network_session_remote_session_join_data const * join_data = static_cast<s_network_session_remote_session_join_data const *>(update_message);
    assert_tag_debug_untracked_jul_11_2011(22, update_message!=NULL);
    assert_tag_debug_untracked_jul_11_2011(23, join_data->join_state >= 0 && join_data->join_state < k_join_remote_state_count);
    assert_tag_debug_untracked_jul_11_2011(24, join_data->join_from >= 0 && join_data->join_from < k_join_type_count);
    assert_tag_debug_untracked_jul_11_2011(25, join_data->join_to >= 0 && join_data->join_to < k_join_type_count);
    assert_tag_debug_untracked_jul_11_2011(26, join_data->join_target >= 0 && join_data->join_target < k_join_destination_count);
    assert_tag_debug_untracked_jul_11_2011(27, join_data->join_result >= 0 && join_data->join_result < k_life_cycle_join_result_count);

    packet->push_structure("remote-join-data", NONE, 0);
    packet->write_integer("join-state", join_data->join_state, k_join_remote_state_bits);
    packet->write_integer("join-from", join_data->join_from, k_join_type_bits);
    packet->write_integer("join-to", join_data->join_to, k_join_type_bits);
    packet->write_integer("join-target", join_data->join_target, k_join_destination_bits);
    packet->write_integer("platform", join_data->platform, 1);
    packet->write_raw_data("session-id", &join_data->session_id, sizeof(join_data->session_id) * 8);
    packet->write_raw_data("session-key", &join_data->session_key, sizeof(join_data->session_key) * 8);
    packet->write_raw_data("host-secure-address", &join_data->host_secure_address, sizeof(join_data->host_secure_address) * 8);
    packet->write_enum("session-class", join_data->session_class);
    packet->write_raw_data("join-nonce", &join_data->join_nonce, sizeof(join_data->join_nonce) * 8);
    packet->write_enum("join-result", join_data->join_result);
    packet->write_bool("join-to-public-slots", join_data->join_to_public_slots);
    packet->pop_structure("remote-join-data", NONE);
}

bool remote_join_data_decode_function(
    c_bitstream * packet,
    void * update_message,
    long update_message_size)
{
    bool success = true;
    s_network_session_remote_session_join_data * join_data = static_cast<s_network_session_remote_session_join_data *>(update_message);
    assert_tag_debug_untracked_jul_11_2011(57, update_message);

    packet->push_structure("remote-join-data", NONE, 0);
    join_data->join_state = static_cast<e_networking_join_remote_state>(packet->read_integer("join-state", k_join_remote_state_bits));
    join_data->join_from = static_cast<e_networking_join_type>(packet->read_integer("join-from", k_join_type_bits));
    join_data->join_to = static_cast<e_networking_join_type>(packet->read_integer("join-to", k_join_type_bits));
    join_data->join_target = static_cast<e_networking_join_destination_squad>(packet->read_integer("join-target", k_join_destination_bits));
    join_data->platform = static_cast<e_transport_platform>(packet->read_integer("platform", 1));
    packet->read_raw_data("session-id", &join_data->session_id, sizeof(join_data->session_id) * 8);
    packet->read_raw_data("session-key", &join_data->session_key, sizeof(join_data->session_key) * 8);
    packet->read_raw_data("host-secure-address", &join_data->host_secure_address, sizeof(join_data->host_secure_address) * 8);
    packet->read_enum("session-class", &join_data->session_class);
    packet->read_raw_data("join-nonce", &join_data->join_nonce, sizeof(join_data->join_nonce) * 8);
    packet->read_enum("join-result", &join_data->join_result);
    join_data->join_to_public_slots = packet->read_bool("join-to-public-slots");
    packet->pop_structure("remote-join-data", NONE);

    success = success && join_data->join_state >= 0 && join_data->join_state < k_join_remote_state_count;
    success = success && join_data->join_from >= 0 && join_data->join_from < k_join_type_count;
    success = success && join_data->join_to >= 0 && join_data->join_to < k_join_type_count;
    success = success && join_data->join_result >= 0 && join_data->join_result < k_life_cycle_join_result_count;
    success = success && join_data->join_result >= 0 && join_data->join_result < k_life_cycle_join_result_count;
    success = success && join_data->platform >= 0 && join_data->platform < k_transport_platform_count;
    success = success && join_data->session_class >= 0 && join_data->session_class < k_network_session_class_count;
    success = success && !packet->error_occurred();
    return success;
}

long c_network_session_parameter_session_size::get_max_peer_count(void) const
{
    long result = k_network_maximum_players_per_session;
    if (get_allowed())
    {
        result = m_parameter_data.maximum_peer_count;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:session_size: [%s] failed to get max peer count, unavailable", get_session_description());
    }
    return result;
}

long c_network_session_parameter_session_size::get_max_player_count(void) const
{
    long result = k_network_maximum_players_per_session;
    if (get_allowed())
    {
        result = m_parameter_data.maximum_player_count;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:session_size: [%s] failed to get max player count, unavailable", get_session_description());
    }
    return result;
}

bool c_network_session_parameter_session_size::set_max_peer_count(
    long max_peer_count)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(132, max_peer_count>=0&&max_peer_count<=k_network_maximum_machines_per_session);
    if (set_allowed())
    {
        if (max_peer_count != m_parameter_data.maximum_peer_count || !get_allowed())
        {
            m_parameter_data.maximum_peer_count = max_peer_count;
            set_update_required();
            validate();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:session_size: [%s] failed to set max peer count [%s]", get_session_description(), get_set_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_session_size::set_max_player_count(
    long player_count)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(161, player_count>=0&&player_count<=k_network_maximum_players_per_session);
    if (set_allowed())
    {
        if (player_count != m_parameter_data.maximum_player_count || !get_allowed())
        {
            m_parameter_data.maximum_player_count = player_count;
            set_update_required();
            validate();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:session_size: [%s] failed to set max player count [%s]", get_session_description(), get_set_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_session_size::request_set_max_player_count(
    long player_count)
{
    bool success = false;
    if (set_allowed())
    {
        success = set_max_player_count(player_count);
    }
    else if (change_request_allowed())
    {
        m_request_data.maximum_peer_count = m_parameter_data.maximum_peer_count;
        m_request_data.maximum_player_count = player_count;
        validate_request();
        if (!get_allowed() || memcmp(&m_parameter_data, &m_request_data, sizeof(m_parameter_data)) != 0)
        {
            set_desires_change_request();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:session_mode: [%s] failed to request change [%s]", get_session_description(), get_change_request_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_session_size::handle_change_request_payload(
    void const * payload)
{
    bool result = true;
    s_network_session_parameter_session_size const * session_size = static_cast<s_network_session_parameter_session_size const *>(payload);
    if (session_size->maximum_player_count >= m_session->get_session_membership()->get_player_count() &&
        session_size->maximum_peer_count >= m_session->get_session_membership()->get_peer_count())
    {
        if (memcmp(&m_parameter_data, payload, sizeof(s_network_session_parameter_session_size)) != 0 || !get_allowed())
        {
            m_parameter_data = *session_size;
            set_update_required();
            validate();
        }
    }
    return result;
}

void session_size_encode_function(
    c_bitstream * packet,
    void const * update_message,
    long update_message_size)
{
    s_network_session_parameter_session_size const * message = static_cast<s_network_session_parameter_session_size const *>(update_message);
    packet->push_structure("session-size", NONE, 0);
    packet->write_integer("maximum-peer-count", message->maximum_peer_count, 5);
    packet->write_integer("maximum-player-count", message->maximum_player_count, 5);
    packet->pop_structure("session-size", NONE);
}

bool session_size_decode_function(
    c_bitstream * packet,
    void * update_message,
    long update_message_size)
{
    bool success = true;
    s_network_session_parameter_session_size * message = static_cast<s_network_session_parameter_session_size *>(update_message);
    packet->push_structure("session-size", NONE, 0);
    message->maximum_peer_count = packet->read_integer("maximum-peer-count", 5);
    message->maximum_player_count = packet->read_integer("maximum-player-count", 5);
    packet->pop_structure("session-size", NONE);

    success = success && message->maximum_peer_count >= 0 && message->maximum_peer_count <= k_network_maximum_machines_per_session;
    success = success && message->maximum_player_count >= 0 && message->maximum_player_count <= k_network_maximum_players_per_session;
    success = success && !packet->error_occurred();
    return success;
}

bool c_network_session_parameter_life_cycle::set_state(
    e_life_cycle_state state)
{
    bool success = false;
    e_life_cycle_mode mode = _life_cycle_mode_active;
    e_life_cycle_disbanding_reason reason = _life_cycle_disbanding_reason_none;
    if (set_allowed())
    {
        if (state != m_parameter_data.state ||
            mode != m_parameter_data.mode ||
            reason != m_parameter_data.disbanding_reason ||
            !get_allowed())
        {
            m_parameter_data.state = state;
            m_parameter_data.mode = mode;
            m_parameter_data.disbanding_reason = reason;
            increment_state_token();
            set_update_required();
            validate();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:life_cycle_state: [%s] failed to set state [%s]", get_session_description(), get_set_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_life_cycle::set_mode(
    e_life_cycle_mode mode)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(329, mode != _life_cycle_mode_disbanding);
    e_life_cycle_disbanding_reason reason = _life_cycle_disbanding_reason_none;
    if (set_allowed())
    {
        if (mode != m_parameter_data.mode ||
            reason != m_parameter_data.disbanding_reason ||
            !get_allowed())
        {
            m_parameter_data.mode = mode;
            m_parameter_data.disbanding_reason = reason;
            set_update_required();
            validate();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:life_cycle_state: [%s] failed to set mode [%s]", get_session_description(), get_set_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_life_cycle::increment_state_token(void)
{
    bool success = false;
    if (set_allowed())
    {
        increment_state_token_internal();
        set_update_required();
        validate();
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:life_cycle_state: [%s] failed to set state [%s]", get_session_description(), get_set_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_life_cycle::set_disbanding(
    e_life_cycle_disbanding_reason disbanding_reason)
{
    bool success = false;
    e_life_cycle_mode mode = _life_cycle_mode_disbanding;
    if (set_allowed())
    {
        if (mode != m_parameter_data.mode ||
            disbanding_reason != m_parameter_data.disbanding_reason ||
            !get_allowed())
        {
            m_parameter_data.mode = mode;
            m_parameter_data.disbanding_reason = disbanding_reason;
            set_update_required();
            validate();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:life_cycle_state: [%s] failed to set disbanding [%s]", get_session_description(), get_set_denied_reason());
    }
    return success;
}

void c_network_session_parameter_life_cycle::increment_state_token_internal(void)
{
    m_parameter_data.state_token = (m_parameter_data.state_token + 1) % 8;
}

void life_cycle_encode_function(
    c_bitstream * packet,
    void const * update_message,
    long update_message_size)
{
    s_network_session_parameter_life_cycle const * life_cycle = static_cast<s_network_session_parameter_life_cycle const *>(update_message);
    packet->push_structure("life-cycle", NONE, 0);
    packet->write_enum("state", life_cycle->state);
    packet->write_enum("mode", life_cycle->mode);
    packet->write_integer("state-token", life_cycle->state_token, 3);
    if (life_cycle->mode == _life_cycle_mode_disbanding)
    {
        packet->write_enum("disbanding-reason", life_cycle->disbanding_reason);
    }
    packet->pop_structure("life-cycle", NONE);
}

bool life_cycle_decode_function(
    c_bitstream * packet,
    void * update_message,
    long update_message_size)
{
    bool success = true;
    s_network_session_parameter_life_cycle * life_cycle = static_cast<s_network_session_parameter_life_cycle *>(update_message);
    packet->push_structure("life-cycle", NONE, 0);
    packet->read_enum("state", &life_cycle->state);
    packet->read_enum("mode", &life_cycle->mode);
    life_cycle->state_token = packet->read_integer("state-token", 3);
    if (life_cycle->mode == _life_cycle_mode_disbanding)
    {
        packet->read_enum("disbanding-reason", &life_cycle->disbanding_reason);
    }
    packet->pop_structure("life-cycle", NONE);

    success = success && life_cycle->state >= 0 && life_cycle->state < k_life_cycle_state_count;
    success = success && life_cycle->mode >= 0 && life_cycle->mode < k_life_cycle_mode_count;
    success = success && !packet->error_occurred();
    return success;
}

void network_active_roster_outgoing_join_request_encode_function(
    c_bitstream * packet,
    void const * update_message,
    long update_message_size)
{
    s_network_active_roster_outgoing_join_request const * data = static_cast<s_network_active_roster_outgoing_join_request const *>(update_message);
    network_active_roster_outgoing_join_request_encode(packet, data);
}

bool network_active_roster_outgoing_join_request_decode_function(
    c_bitstream * packet,
    void * update_message,
    long update_message_size)
{
    bool success = true;
    s_network_active_roster_outgoing_join_request * data = static_cast<s_network_active_roster_outgoing_join_request *>(update_message);
    success = network_active_roster_outgoing_join_request_decode(packet, data);
    return success;
}

void network_active_roster_outgoing_join_data_encode_function(
    c_bitstream * packet,
    void const * update_message,
    long update_message_size)
{
    s_network_active_roster_outgoing_join_session_data const * data = static_cast<s_network_active_roster_outgoing_join_session_data const *>(update_message);
    network_active_roster_outgoing_join_data_encode(packet, data);
}

bool network_active_roster_outgoing_join_data_decode_function(
    c_bitstream * packet,
    void * update_message,
    long update_message_size)
{
    bool success = true;
    s_network_active_roster_outgoing_join_session_data * data = static_cast<s_network_active_roster_outgoing_join_session_data *>(update_message);
    success = network_active_roster_outgoing_join_data_decode(packet, data);
    return success;
}

void network_active_roster_incoming_join_data_encode_function(
    c_bitstream * packet,
    void const * update_message,
    long update_message_size)
{
    s_network_active_roster_incoming_join_session_data const * data = static_cast<s_network_active_roster_incoming_join_session_data const *>(update_message);
    network_active_roster_incoming_join_data_encode(packet, data);
}

bool network_active_roster_incoming_join_data_decode_function(
    c_bitstream * packet,
    void * update_message,
    long update_message_size)
{
    bool success = true;
    s_network_active_roster_incoming_join_session_data * data = static_cast<s_network_active_roster_incoming_join_session_data *>(update_message);
    success = network_active_roster_incoming_join_data_decode(packet, data);
    return success;
}

void s_network_session_parameter_speculative_migration::encode(
    c_bitstream * packet) const
{
    packet->write_integer("speculative_migration_count", PIN(m_field_00, 0, 100), 7);
    packet->write_raw_data("speculative_migration_required_quality_improvement", &m_required_quality_improvement, sizeof(m_required_quality_improvement) * 8);
    generate_event(_event_status, "networking:session:required_quality_improvement: encoded quality improvement of %f", m_required_quality_improvement);
}

void s_network_session_parameter_speculative_migration::decode(
    c_bitstream * packet)
{
    m_field_00 = packet->read_integer("speculative_migration_count", 7);
    packet->read_raw_data("speculative_migration_required_quality_improvement", &m_required_quality_improvement, sizeof(m_required_quality_improvement) * 8);
    generate_event(_event_status, "networking:session:required_quality_improvement: decoded quality improvement of %f", m_required_quality_improvement);
}

void speculative_migration_encode_function(
    c_bitstream * packet,
    void const * update_message,
    long update_message_size)
{
    s_network_session_parameter_speculative_migration const * data = static_cast<s_network_session_parameter_speculative_migration const *>(update_message);
    data->encode(packet);
}

bool speculative_migration_decode_function(
    c_bitstream * packet,
    void * update_message,
    long update_message_size)
{
    s_network_session_parameter_speculative_migration * data = static_cast<s_network_session_parameter_speculative_migration *>(update_message);
    data->decode(packet);
    return true;
}

/* ---------- private code */
