#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters.cpp"

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\networking\session\network_session_parameters.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "networkinglib\simulation_profiler.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\messages\network_message_gateway.h"
#include "omaha\networking\messages\network_message_queue.h"
#include "omaha\networking\messages\network_messages_session_parameters.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameter_type_collection.h"
#include "omaha\networking\session\network_session_parameters_game.h"
#include "omaha\simulation\simulation_encoding.h"

#include <string.h>

/* ---------- constants */

#define memset_fast(line, pointer, value, size) \
    do \
    { \
        if ((size) >= 64 || ((size) % sizeof(unsigned long)) != 0) \
        { \
            memset_big_crossplatform_internal(pointer, value, size); \
        } \
        else \
        { \
            do \
            { \
                assert_tag_debug_untracked_jul_11_2011(line, pointer_is_aligned(pointer, 2)); \
                break; \
                do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); \
            } while (0); \
            if (!(pointer_is_aligned(pointer, 2) && ((size) % sizeof(unsigned long)) == 0)) \
            { \
                static volatile long x_event_category_index = -1; \
                s_event_properties properties = { _event_error, 0, x_event_category_index }; \
                if (event_query(&properties)) \
                { \
                    long event_id = event_process( \
                        &properties, \
                        "memory: memset_fast (or a variant) has been called with at least one unaligned parameter (%s, %d, 0x%x, 0x%x, 0x%x).  Falling back on memset.", \
                        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, \
                        line, \
                        pointer, \
                        value, \
                        size); \
                    if (properties.category_index == -1) \
                    { \
                        event_store_category(event_id, &x_event_category_index); \
                    } \
                } \
                memset_big_crossplatform_internal(pointer, value, size); \
            } \
            else \
            { \
                unsigned long word_count = (size) / sizeof(unsigned long); \
                unsigned long byte_val = value; \
                unsigned long fill_word = ((value) << 24) | ((value) << 16) | ((value) << 8) | (value); \
                for (unsigned long word_index = 0; word_index < (size) / sizeof(unsigned long); word_index++) \
                { \
                    reinterpret_cast<unsigned long *>(pointer)[word_index] = ((value) << 24) | ((value) << 16) | ((value) << 8) | (value); \
                } \
            } \
        } \
    } while (0)

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_network_session_parameter_type_collection * g_network_session_parameter_type_collection;

/* ---------- public code */

void network_session_parameters_register_parameter_type_collection(c_network_session_parameter_type_collection * parameter_type_collection)
{
    assert_tag_debug_untracked_jul_11_2011(41, parameter_type_collection);
    g_network_session_parameter_type_collection = parameter_type_collection;
}

void network_session_parameters_encode_update_message(c_bitstream * bitstream, s_network_message_parameters_update const * update_message)
{
    c_flags<long, unsigned long, 32> cleared_blocks;
    c_flags<long, unsigned long, 32> updated_blocks;

    bitstream->push_structure("parameters-update", NONE, 0);
    simulation_profiler_recorder_record_set_attribute(static_cast<e_simulation_profiler_attribute>(2), 0);
    bitstream->write_bool("initial-update", update_message->initial_update);
    bitstream->write_raw_data("session-id", &update_message->session_id, 64);
    simulation_profiler_recorder_record_set_attribute(static_cast<e_simulation_profiler_attribute>(2), 1);
    cleared_blocks = bit_block_flags_build(update_message->cleared_parameters, k_network_session_parameter_type_count, 16);
    bit_block_flags_encode(bitstream, cleared_blocks, k_network_session_parameter_type_count, 16);
    updated_blocks = bit_block_flags_build(update_message->updated_parameters, k_network_session_parameter_type_count, 16);
    bit_block_flags_encode(bitstream, updated_blocks, k_network_session_parameter_type_count, 16);
    simulation_profiler_recorder_record_set_attribute(static_cast<e_simulation_profiler_attribute>(2), 2);
    {
        unsigned char const * parameter_update_storage = update_message->payload;
        long parameter_update_storage_size = 0;
        for (e_network_session_parameter_type parameter_type = _network_session_parameter_0; parameter_type < k_network_session_parameter_type_count; parameter_type++)
        {
            bool block_set = bit_block_flags_test(parameter_type, cleared_blocks, 16);
            if (block_set)
            {
                bitstream->write_bool("parameter-cleared-on", update_message->cleared_parameters.test(parameter_type));
            }
        }
        for (e_network_session_parameter_type parameter_type = _network_session_parameter_0; parameter_type < k_network_session_parameter_type_count; parameter_type++)
        {
            bool block_set = bit_block_flags_test(parameter_type, updated_blocks, 16);
            if (block_set)
            {
                bitstream->write_bool("parameter-updated-on", update_message->updated_parameters.test(parameter_type));
                if (update_message->updated_parameters.test(parameter_type))
                {
                    long parameter_payload_size = g_network_session_parameter_type_collection->get_update_size(parameter_type);
                    long parameter_total_size = parameter_payload_size + sizeof(s_network_session_parameter_update);
                    long parameter_total_aligned_size = align_up(parameter_total_size, 2);
                    s_network_session_parameter_update * update = reinterpret_cast<s_network_session_parameter_update *>(const_cast<unsigned char *>(parameter_update_storage));
                    long first_bit_position = bitstream->get_current_stream_bit_position();
                    assert_tag_debug_untracked_jul_11_2011(106, (parameter_update_storage_size+parameter_total_aligned_size) <= sizeof(update_message->payload));
                    update->payload = update + 1;
                    g_network_session_parameter_type_collection->encode_update(parameter_type, bitstream, update->payload, parameter_payload_size);
                    update->payload = NULL;
                    if (network_globals.m_send_logging_enabled)
                    {
                        generate_event(
                            _event_message,
                            "networking:session_parameters:send_log: %d bits written for parameter %s",
                            bitstream->get_current_stream_bit_position() - first_bit_position,
                            g_network_session_parameter_type_collection->get_name(parameter_type));
                    }
                    parameter_update_storage += parameter_total_aligned_size;
                    parameter_update_storage_size += parameter_total_aligned_size;
                }
            }
        }
    }
    bitstream->pop_structure("parameters-update", NONE);
}

bool network_session_parameters_decode_update_message(c_bitstream * bitstream, s_network_message_parameters_update * update_message)
{
    c_flags<long, unsigned long, 32> cleared_blocks;
    c_flags<long, unsigned long, 32> updated_blocks;
    bool message_success = true;

    assert_tag_debug_untracked_jul_11_2011(145, bitstream);
    assert_tag_debug_untracked_jul_11_2011(146, update_message);
    bitstream->push_structure("parameters-update", NONE, 0);
    update_message->initial_update = bitstream->read_bool("initial-update");
    bitstream->read_raw_data("session-id", &update_message->session_id, 64);
    cleared_blocks = bit_block_flags_decode(bitstream, k_network_session_parameter_type_count, 16);
    updated_blocks = bit_block_flags_decode(bitstream, k_network_session_parameter_type_count, 16);
    {
        unsigned char * parameter_update_storage = update_message->payload;
        long parameter_update_storage_size = 0;
        for (e_network_session_parameter_type parameter_type = _network_session_parameter_0; parameter_type < k_network_session_parameter_type_count; parameter_type++)
        {
            if (bit_block_flags_test(parameter_type, cleared_blocks, 16))
            {
                update_message->cleared_parameters.set(parameter_type, bitstream->read_bool("parameter-cleared-on"));
            }
            else
            {
                update_message->cleared_parameters.set(parameter_type, false);
            }
        }
        for (e_network_session_parameter_type parameter_type = _network_session_parameter_0; parameter_type < k_network_session_parameter_type_count; parameter_type++)
        {
            if (bit_block_flags_test(parameter_type, updated_blocks, 16))
            {
                update_message->updated_parameters.set(parameter_type, bitstream->read_bool("parameter-updated-on"));
            }
            else
            {
                update_message->updated_parameters.set(parameter_type, false);
            }
            if (update_message->updated_parameters.test(parameter_type))
            {
                long parameter_payload_size = g_network_session_parameter_type_collection->get_update_size(parameter_type);
                long parameter_total_size = parameter_payload_size + sizeof(s_network_session_parameter_update);
                long parameter_total_aligned_size = align_up(parameter_total_size, 2);
                s_network_session_parameter_update * update = reinterpret_cast<s_network_session_parameter_update *>(parameter_update_storage);
                assert_tag_debug_untracked_jul_11_2011(195, (parameter_update_storage_size+parameter_total_aligned_size) <= sizeof(update_message->payload));
                update->payload = update + 1;
                message_success = message_success && g_network_session_parameter_type_collection->decode_update(parameter_type, bitstream, update->payload, parameter_payload_size);
                update->payload = NULL;
                if (message_success)
                {
                    parameter_update_storage += parameter_total_aligned_size;
                    parameter_update_storage_size += parameter_total_aligned_size;
                }
                else
                {
                    generate_event(_event_error, "networking:session_parameters: failed to decode parameter %d for update", parameter_type);
                    break;
                }
            }
        }
    }
    message_success = message_success && !bitstream->error_occurred();
    bitstream->pop_structure("parameters-update", NONE);
    return message_success;
}

bool network_session_parameters_compare_update_messages(s_network_message_parameters_update * message1, s_network_message_parameters_update * message2)
{
    unsigned char * parameter_update_storage1 = message1->payload;
    unsigned char * parameter_update_storage2 = message2->payload;
    long parameter_update_storage_size = 0;
    bool parameters_match = true;

    for (e_network_session_parameter_type parameter_type = _network_session_parameter_0; parameter_type < k_network_session_parameter_type_count; parameter_type++)
    {
        if (message1->updated_parameters.test(parameter_type))
        {
            long parameter_payload_size = g_network_session_parameter_type_collection->get_update_size(parameter_type);
            long parameter_total_size = parameter_payload_size + sizeof(s_network_session_parameter_update);
            long parameter_total_aligned_size = align_up(parameter_total_size, 2);
            s_network_session_parameter_update * update1 = reinterpret_cast<s_network_session_parameter_update *>(parameter_update_storage1);
            s_network_session_parameter_update * update2 = reinterpret_cast<s_network_session_parameter_update *>(parameter_update_storage2);
            assert_tag_debug_untracked_jul_11_2011(249, (parameter_update_storage_size+parameter_total_aligned_size) <= sizeof(message1->payload));
            update1->payload = update1 + 1;
            update2->payload = update2 + 1;
            parameters_match = parameters_match && g_network_session_parameter_type_collection->compare_update(parameter_type, update1->payload, update2->payload, parameter_payload_size);
            update1->payload = NULL;
            update2->payload = NULL;
            if (parameters_match)
            {
                parameter_update_storage1 += parameter_total_aligned_size;
                parameter_update_storage2 += parameter_total_aligned_size;
                parameter_update_storage_size += parameter_total_aligned_size;
            }
            else
            {
                generate_event(_event_error, "networking:session_parameters: failed to decode parameter %d for update", parameter_type);
                break;
            }
        }
    }
    return parameters_match;
}

void network_session_parameters_encode_change_request_message(c_bitstream * bitstream, s_network_message_parameters_request const * request_message)
{
    assert_tag_debug_untracked_jul_11_2011(286, bitstream);
    assert_tag_debug_untracked_jul_11_2011(287, request_message);
    bitstream->push_structure("parameters-request", NONE, 0);
    bitstream->write_raw_data("session-id", &request_message->session_id, 64);
    bitstream->write_bool("initial_update_received", request_message->initial_update_received);
    bitstream->write_raw_data("change-request-parameters", &request_message->change_request_parameters, 64);
    {
        unsigned char const * parameter_change_request_storage = request_message->payload;
        long parameter_change_request_storage_size = 0;
        for (long parameter_type = 0; parameter_type < k_network_session_parameter_type_count; parameter_type++)
        {
            if (TEST_BIT_64(request_message->change_request_parameters, parameter_type))
            {
                long parameter_payload_size = g_network_session_parameter_type_collection->get_change_request_size(static_cast<e_network_session_parameter_type>(parameter_type));
                long aligned_parameter_payload_size = align_up(parameter_payload_size, 2);
                assert_tag_debug_untracked_jul_11_2011(311, (parameter_change_request_storage_size+aligned_parameter_payload_size) <= sizeof(request_message->payload));
                g_network_session_parameter_type_collection->encode_change_request(static_cast<e_network_session_parameter_type>(parameter_type), bitstream, parameter_change_request_storage, parameter_payload_size);
                parameter_change_request_storage += aligned_parameter_payload_size;
                parameter_change_request_storage_size += aligned_parameter_payload_size;
            }
        }
    }
    bitstream->pop_structure("parameters-request", NONE);
}

bool network_session_parameters_decode_change_request_message(c_bitstream * bitstream, s_network_message_parameters_request * request_message)
{
    bool message_success = true;

    assert_tag_debug_untracked_jul_11_2011(336, bitstream);
    assert_tag_debug_untracked_jul_11_2011(337, request_message);
    bitstream->push_structure("parameters-request", NONE, 0);
    bitstream->read_raw_data("session-id", &request_message->session_id, 64);
    request_message->initial_update_received = bitstream->read_bool("initial_update_received");
    bitstream->read_raw_data("change-request-parameters", &request_message->change_request_parameters, 64);
    {
        unsigned char * parameter_change_request_storage = request_message->payload;
        long parameter_change_request_storage_size = 0;
        for (long parameter_type = 0; parameter_type < k_network_session_parameter_type_count; parameter_type++)
        {
            if (TEST_BIT_64(request_message->change_request_parameters, parameter_type))
            {
                long parameter_payload_size = g_network_session_parameter_type_collection->get_change_request_size(static_cast<e_network_session_parameter_type>(parameter_type));
                long aligned_parameter_payload_size = align_up(parameter_payload_size, 2);
                assert_tag_debug_untracked_jul_11_2011(361, (parameter_change_request_storage_size+aligned_parameter_payload_size) <= sizeof(request_message->payload));
                message_success = message_success && g_network_session_parameter_type_collection->decode_change_request(static_cast<e_network_session_parameter_type>(parameter_type), bitstream, parameter_change_request_storage, parameter_payload_size);
                if (message_success)
                {
                    parameter_change_request_storage += aligned_parameter_payload_size;
                    parameter_change_request_storage_size += aligned_parameter_payload_size;
                }
                else
                {
                    generate_event(_event_error, "networking:session_parameters: failed to decode parameter %d for change request", parameter_type);
                    break;
                }
            }
        }
    }
    message_success = message_success && !bitstream->error_occurred();
    bitstream->pop_structure("parameters-request", NONE);
    return message_success;
}

bool network_session_parameters_compare_change_request_messages(s_network_message_parameters_request * message1, s_network_message_parameters_request * message2)
{
    unsigned char * message1_change_request_storage = message1->payload;
    unsigned char * message2_change_request_storage = message2->payload;
    long parameter_change_request_storage_size = 0;
    bool message_success = true;

    for (e_network_session_parameter_type parameter_type = _network_session_parameter_0; parameter_type < k_network_session_parameter_type_count; parameter_type++)
    {
        if (TEST_BIT_64(message1->change_request_parameters, parameter_type))
        {
            long parameter_payload_size = g_network_session_parameter_type_collection->get_change_request_size(parameter_type);
            long aligned_parameter_payload_size = align_up(parameter_payload_size, 2);
            assert_tag_debug_untracked_jul_11_2011(413, (parameter_change_request_storage_size+aligned_parameter_payload_size) <= sizeof(message1->payload));
            message_success = message_success && g_network_session_parameter_type_collection->compare_change_request(parameter_type, message1_change_request_storage, message2_change_request_storage, parameter_payload_size);
            if (message_success)
            {
                message1_change_request_storage += aligned_parameter_payload_size;
                message2_change_request_storage += aligned_parameter_payload_size;
                parameter_change_request_storage_size += aligned_parameter_payload_size;
            }
            else
            {
                generate_event(_event_error, "networking:session_parameters: failed to decode parameter %d for change request", parameter_type);
                break;
            }
        }
    }
    return message_success;
}

s_network_session_parameter_game_variant::s_network_session_parameter_game_variant(void)
{
}

game_player_options::game_player_options(void)
{
}

c_network_session_parameters::c_network_session_parameters(void)
{
    m_flags.clear();
    m_peer_initial_update_sent_flags.clear();
    m_peer_initial_update_acknowledged_flags.clear();
    m_parameter_interfaces.set_all(NULL);
    m_session = NULL;
    m_channel_manager = NULL;
}

void c_network_session_parameters::initialize(c_network_session * session, c_network_channel_manager * channel_manager)
{
    assert_tag_debug_untracked_jul_11_2011(459, session);
    assert_tag_debug_untracked_jul_11_2011(460, channel_manager);
    m_session = session;
    m_channel_manager = channel_manager;
    register_parameters();
    check_parameter_registration();
}

void c_network_session_parameters::clear(void)
{
    generate_event(_event_message, "networking:session_parameters: [%s] clearing session parameters", get_session_description());
    m_flags.clear();
    m_peer_initial_update_sent_flags.clear();
    m_peer_initial_update_acknowledged_flags.clear();
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        m_parameter_interfaces[parameter_index]->clear();
    }
}

void c_network_session_parameters::clear_parameter(e_network_session_parameter_type parameter_type)
{
    clear_parameters_with_mask(t_network_session_parameter_mask_no_init::make_flag(parameter_type));
}

void c_network_session_parameters::clear_parameters_with_mask(t_network_session_parameter_mask parameter_mask)
{
    generate_event(_event_message, "networking:session_parameters: [%s] clearing session parameters via mask 0x%08X", get_session_description(), parameter_mask.get_unsafe());
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < k_network_session_parameter_type_count; parameter_index++)
    {
        if (parameter_mask.test(parameter_index))
        {
            assert_tag_debug_untracked_jul_11_2011(514, m_parameter_interfaces[parameter_index]->set_allowed());
            m_parameter_interfaces[parameter_index]->clear();
        }
    }
}

void c_network_session_parameters::update(void)
{
    if (m_session->established() && m_session->current_local_state() != static_cast<e_network_session_state>(9))
    {
        if (m_session->is_host())
        {
            check_to_send_updates();
        }
        else
        {
            check_to_send_change_requests();
        }
    }
}

void c_network_session_parameters::reset_peer_state(long peer_index)
{
    generate_event(_event_message, "networking:session_parameters: [%s] resetting peer state for peer %d", get_session_description(), peer_index);
    m_peer_initial_update_sent_flags.set(peer_index, false);
    m_peer_initial_update_acknowledged_flags.set(peer_index, false);
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        c_network_session_parameter_base * parameter = m_parameter_interfaces[parameter_index];
        parameter->reset_peer_state(peer_index);
    }
}

void c_network_session_parameters::transition_state(bool is_host)
{
    generate_event(_event_message, "networking:session_parameters: [%s] transitioning state [transition to %s]", get_session_description(), is_host ? "HOST" : "CLIENT");
    if (is_host)
    {
        m_peer_initial_update_sent_flags.clear();
        m_peer_initial_update_acknowledged_flags.clear();
        for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
        {
            c_network_session_parameter_base * parameter = m_parameter_interfaces[parameter_index];
            parameter->transition_state_to_become_host();
        }
    }
    else
    {
        clear();
    }
}

char const * c_network_session_parameters::get_session_description(void) const
{
    char const * session_description = "UNKNOWN";
    if (m_session != NULL && m_session->get_session_id(NULL))
    {
        session_description = m_session->get_id_string();
    }
    return session_description;
}

void c_network_session_parameters::check_to_send_updates(void)
{
    c_network_session_membership const * membership;
    long local_peer_index;

    assert_tag_debug_untracked_jul_11_2011(611, m_session->established());
    assert_tag_debug_untracked_jul_11_2011(612, m_session->is_host());
    membership = m_session->get_session_membership();
    local_peer_index = membership->local_peer_index();
    assert_tag_debug_untracked_jul_11_2011(618, membership);
    for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
    {
        if (peer_index != local_peer_index &&
            membership->is_peer_connected(peer_index) &&
            !membership->get_peer_needs_reestablishment(peer_index))
        {
            check_to_send_normal_update_for_peer(peer_index);
            check_to_send_low_priority_update_for_peer(peer_index);
        }
    }
}

void c_network_session_parameters::check_to_send_change_requests(void)
{
    assert_tag_debug_untracked_jul_11_2011(639, m_session->established());
    assert_tag_debug_untracked_jul_11_2011(640, !m_session->is_host());

    long host_channel_index = NONE;
    long host_peer_index = NONE;
    long local_peer_index = NONE;
    host_peer_index = m_session->get_session_membership()->host_peer_index();
    local_peer_index = m_session->get_session_membership()->local_peer_index();
    if (host_peer_index == NONE)
    {
        generate_event(_event_warning, "networking:session_parameters: [%s] failed to get host peer index to send change request", get_session_description());
    }
    else
    {
        host_channel_index = m_session->get_peer_channel_index(host_peer_index);
    }

    if (host_channel_index != NONE)
    {
        s_network_message_parameters_request change_request;
        unsigned char * change_request_payload = change_request.payload;
        long change_request_payload_size = 0;
        memset_fast(667, &change_request, 0, sizeof(change_request));
        m_session->get_session_id(&change_request.session_id);
        if (m_flags.test(_network_session_parameters_acknowledge_initial_update_bit))
        {
            change_request.initial_update_received = true;
        }
        for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
        {
            c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_index];
            if (parameter->desires_change_request())
            {
                long change_request_size = parameter->get_change_request_size();
                long aligned_change_request_size = align_up(change_request_size, 2);
                if (change_request_payload_size + aligned_change_request_size <= sizeof(change_request.payload))
                {
                    parameter->build_change_request(local_peer_index, host_peer_index, change_request_payload, change_request_size);
                    assert_tag_debug_untracked_jul_11_2011(690, !TEST_BIT_64(change_request.change_request_parameters, parameter_index));
                    SET_BIT_64(change_request.change_request_parameters, parameter_index, true);
                    change_request_payload += aligned_change_request_size;
                    change_request_payload_size += aligned_change_request_size;
                }
                else
                {
                    break;
                }
            }
        }
        if (change_request.change_request_parameters != 0 || change_request.initial_update_received)
        {
            e_network_channel_manager_owner channel_manager_owner = m_session->channel_manager_owner();
            assert_tag_debug_untracked_jul_11_2011(708, change_request_payload_size > 0 || change_request.initial_update_received);
            if (!m_channel_manager->channel_connected(channel_manager_owner, host_channel_index))
            {
                // the channel is not up yet, try again on a later update
            }
            else
            {
                if (m_channel_manager->channel_backlogged(channel_manager_owner, host_channel_index, _network_message_type_parameters_request, false))
                {
                    m_channel_manager->channel_set_waiting_on_backlog(channel_manager_owner, host_channel_index, _network_message_type_parameters_request, false);
                }
                else
                {
                    m_channel_manager->channel_send_message(m_session->channel_manager_owner(), host_channel_index, false, false, _network_message_type_parameters_request, sizeof(change_request), &change_request);
                    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
                    {
                        if (TEST_BIT_64(change_request.change_request_parameters, parameter_index))
                        {
                            c_network_session_parameter_base * parameter = m_parameter_interfaces[parameter_index];
                            parameter->notify_change_request_sent();
                        }
                    }
                    m_flags.set(_network_session_parameters_acknowledge_initial_update_bit, false);
                }
            }
        }
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters: [%s] failed to get host channel index to send change request", get_session_description());
    }
}

void c_network_session_parameters::register_parameters(void)
{
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(0)] = &m_parameters.session_size;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(0)]->initialize(static_cast<e_network_session_parameter_type>(0), "session-size", _parameter_update_priority_high, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(1)] = &m_parameters.life_cycle;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(1)]->initialize(static_cast<e_network_session_parameter_type>(1), "life-cycle", _parameter_update_priority_high, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(2)] = &m_parameters.privacy_mode;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(2)]->initialize(static_cast<e_network_session_parameter_type>(2), "privacy-mode", _parameter_update_priority_high, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(3)] = &m_parameters.ui_game_mode;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(3)]->initialize(static_cast<e_network_session_parameter_type>(3), "ui-game-mode", _parameter_update_priority_high, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(6)] = &m_parameters.map;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(6)]->initialize(static_cast<e_network_session_parameter_type>(6), "map", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(7)] = &m_parameters.initial_participants;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(7)]->initialize(static_cast<e_network_session_parameter_type>(7), "initial-participants", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(8)] = &m_parameters.game_instance;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(8)]->initialize(static_cast<e_network_session_parameter_type>(8), "game-instance", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(9)] = &m_parameters.random_seed;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(9)]->initialize(static_cast<e_network_session_parameter_type>(9), "random-seed", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(10)] = &m_parameters.language;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(10)]->initialize(static_cast<e_network_session_parameter_type>(10), "language", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(11)] = &m_parameters.determinism_version;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(11)]->initialize(static_cast<e_network_session_parameter_type>(11), "determinism-version", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(12)] = &m_parameters.simulation_protocol;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(12)]->initialize(static_cast<e_network_session_parameter_type>(12), "simulation-protocol", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(13)] = &m_parameters.campaign_difficulty;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(13)]->initialize(static_cast<e_network_session_parameter_type>(13), "campaign-difficulty", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(14)] = &m_parameters.campaign_active_skulls;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(14)]->initialize(static_cast<e_network_session_parameter_type>(14), "active-skulls", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(15)] = &m_parameters.campaign_metagame_scoring;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(15)]->initialize(static_cast<e_network_session_parameter_type>(15), "campaign-metagame-scoring", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(16)] = &m_parameters.campaign_insertion_point;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(16)]->initialize(static_cast<e_network_session_parameter_type>(16), "campaign-insertion_point", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(5)] = &m_parameters.end_game;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(5)]->initialize(static_cast<e_network_session_parameter_type>(5), "end-game", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(4)] = &m_parameters.start_mode;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(4)]->initialize(static_cast<e_network_session_parameter_type>(4), "start-mode", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(17)] = &m_parameters.game_variant;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(17)]->initialize(static_cast<e_network_session_parameter_type>(17), "game-variant", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(18)] = &m_parameters.map_variant;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(18)]->initialize(static_cast<e_network_session_parameter_type>(18), "map-variant", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(19)] = &m_parameters.saved_film_description;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(19)]->initialize(static_cast<e_network_session_parameter_type>(19), "saved-film", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(20)] = &m_parameters.game_start_status;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(20)]->initialize(static_cast<e_network_session_parameter_type>(20), "game-start-status", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(21)] = &m_parameters.countdown_timer;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(21)]->initialize(static_cast<e_network_session_parameter_type>(21), "countdown-timer", _parameter_update_priority_default, _parameter_change_request_access_peer, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(22)] = &m_parameters.requested_remote_join_data;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(22)]->initialize(static_cast<e_network_session_parameter_type>(22), "requested-remote-join-data", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(23)] = &m_parameters.remote_join_data;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(23)]->initialize(static_cast<e_network_session_parameter_type>(23), "remote-join-data", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(24)] = &m_parameters.active_roster_outgoing_join_request;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(24)]->initialize(static_cast<e_network_session_parameter_type>(24), "active-roster-outgoing-join-request", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(25)] = &m_parameters.active_roster_outgoing_join_data;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(25)]->initialize(static_cast<e_network_session_parameter_type>(25), "active-roster-outgoing-join-data", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(26)] = &m_parameters.active_roster_incoming_join_data;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(26)]->initialize(static_cast<e_network_session_parameter_type>(26), "active-roster-incoming-join-data", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(27)] = &m_parameters.matchmaking_arbitration_nonce;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(27)]->initialize(static_cast<e_network_session_parameter_type>(27), "matchmaking-arbitration-nonce", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(28)] = &m_parameters.matchmaking_host_selected;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(28)]->initialize(static_cast<e_network_session_parameter_type>(28), "matchmaking-host-selected", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(29)] = &m_parameters.matchmaking_hopper_list;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(29)]->initialize(static_cast<e_network_session_parameter_type>(29), "matchmaking-hopper-list", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(30)] = &m_parameters.matchmaking_requested_hopper;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(30)]->initialize(static_cast<e_network_session_parameter_type>(30), "matchmaking-requested-hopper", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(31)] = &m_parameters.matchmaking_hopper;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(31)]->initialize(static_cast<e_network_session_parameter_type>(31), "matchmaking-hopper", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(32)] = &m_parameters.matchmaking_abort_requested;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(32)]->initialize(static_cast<e_network_session_parameter_type>(32), "matchmaking-abort-requested", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(33)] = &m_parameters.matchmaking_search_preference;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(33)]->initialize(static_cast<e_network_session_parameter_type>(33), "matchmaking-search-preference", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(34)] = &m_parameters.matchmaking_progress;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(34)]->initialize(static_cast<e_network_session_parameter_type>(34), "matchmaking-progress", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(35)] = &m_parameters.matchmaking_progress_search_criteria;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(35)]->initialize(static_cast<e_network_session_parameter_type>(35), "matchmaking-progress-search-criteria", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(36)] = &m_parameters.matchmaking_assembly_peer_evict_mask;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(36)]->initialize(static_cast<e_network_session_parameter_type>(36), "matchmaking-assembly-peer-evict-mask", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(37)] = &m_parameters.matchmaking_rematch_data;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(37)]->initialize(static_cast<e_network_session_parameter_type>(37), "matchmaking-rematch-data", _parameter_update_priority_default, _parameter_change_request_access_peer, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(38)] = &m_parameters.matchmaking_hopper_statistics;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(38)]->initialize(static_cast<e_network_session_parameter_type>(38), "matchmaking-hopper-statistics", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(39)] = &m_parameters.matchmaking_tip;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(39)]->initialize(static_cast<e_network_session_parameter_type>(39), "matchmaking-tip", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(40)] = &m_parameters.session_messaging;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(40)]->initialize(static_cast<e_network_session_parameter_type>(40), "matchmaking-messaging", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(41)] = &m_parameters.matchmaking_voting_results;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(41)]->initialize(static_cast<e_network_session_parameter_type>(41), "matchmaking-voting-results", _parameter_update_priority_default, _parameter_change_request_access_peer, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(42)] = &m_parameters.matchmaking_voting_rounds;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(42)]->initialize(static_cast<e_network_session_parameter_type>(42), "matchmaking-voting-rounds", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(43)] = &m_parameters.matchmaking_voting_description;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(43)]->initialize(static_cast<e_network_session_parameter_type>(43), "matchmaking-voting-descriptions", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(44)] = &m_parameters.matchmaking_game_configuration;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(44)]->initialize(static_cast<e_network_session_parameter_type>(44), "matchmaking-game-configuration", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(45)] = &m_parameters.synchronous_out_of_sync;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(45)]->initialize(static_cast<e_network_session_parameter_type>(45), "synchronous-out-of-sync", _parameter_update_priority_default, _parameter_change_request_access_peer, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(46)] = &m_parameters.request_campaign_quit;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(46)]->initialize(static_cast<e_network_session_parameter_type>(46), "request-campaign-quit", _parameter_update_priority_default, _parameter_change_request_access_peer, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(47)] = &m_parameters.leader_properties;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(47)]->initialize(static_cast<e_network_session_parameter_type>(47), "leader-properties", _parameter_update_priority_default, _parameter_change_request_access_leader, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(48)] = &m_parameters.synchronous_halt_state;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(48)]->initialize(static_cast<e_network_session_parameter_type>(48), "synchronous-halt-state", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(49)] = &m_parameters.speculative_migration;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(49)]->initialize(static_cast<e_network_session_parameter_type>(49), "speculative_migration", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(50)] = &m_parameters.voice;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(50)]->initialize(static_cast<e_network_session_parameter_type>(50), "voice-repeater", _parameter_update_priority_default, _parameter_change_request_access_peer, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(51)] = &m_parameters.scoreboard_quality;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(51)]->initialize(static_cast<e_network_session_parameter_type>(51), "scoreboard_quality", _parameter_update_priority_default, _parameter_change_request_access_default, m_session);
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(52)] = &m_parameters.live_quality;
    m_parameter_interfaces[static_cast<e_network_session_parameter_type>(52)]->initialize(static_cast<e_network_session_parameter_type>(52), "network_quality", _parameter_update_priority_low, _parameter_change_request_access_peer, m_session);
    set_transmission_periods(static_cast<e_network_session_parameter_type>(52), 30.0f, 1.0f);
}

void c_network_session_parameters::check_parameter_registration(void)
{
    bool non_high_priority_parameter_found = false;
    long high_priority_total_update_size = 0;

    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_index];
        assert_tag_debug_untracked_jul_11_2011(1022, parameter);
        if (parameter->get_update_priority() == _parameter_update_priority_high)
        {
            assert_tag_debug_untracked_jul_11_2011(1028, !non_high_priority_parameter_found);
            high_priority_total_update_size += parameter->get_update_payload_size();
        }
        else
        {
            non_high_priority_parameter_found = true;
        }
    }
    assert_tag_debug_untracked_jul_11_2011(1038, high_priority_total_update_size <= sizeof(((s_network_message_parameters_update *)0)->payload));
}

void c_network_session_parameters::set_initial_update_received(void)
{
    m_flags.set(_network_session_parameters_initial_update_received_bit, true);
}

void c_network_session_parameters::set_transmission_periods(e_network_session_parameter_type parameter_type, float a2, float a3)
{
    m_parameter_interfaces[parameter_type]->set_transmission_periods(a2, a3);
}

bool c_network_session_parameters::initial_update_received(void) const
{
    bool received = false;
    if (m_session->is_host())
    {
        received = true;
    }
    else
    {
        received = m_flags.test(_network_session_parameters_initial_update_received_bit);
    }
    return received;
}

t_network_session_parameter_mask c_network_session_parameters::get_outstanding_parameter_update_mask_for_peer(long peer_index) const
{
    t_network_session_parameter_mask outstanding_mask(0);
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_index];
        if (parameter->peer_requires_update(peer_index))
        {
            outstanding_mask.set(parameter_index, true);
        }
    }
    return outstanding_mask;
}

bool c_network_session_parameters::parameter_valid(e_network_session_parameter_type parameter_type) const
{
    return parameters_valid(t_network_session_parameter_mask_no_init::make_flag(parameter_type));
}

bool c_network_session_parameters::parameters_valid(t_network_session_parameter_mask parameter_mask) const
{
    t_network_session_parameter_mask valid_mask = get_valid_parameter_mask();
    bool valid = false;
    if (parameter_mask.is_clear())
    {
        valid = true;
    }
    else if ((valid_mask & parameter_mask) == parameter_mask)
    {
        valid = true;
    }
    return valid;
}

t_network_session_parameter_mask c_network_session_parameters::get_valid_parameter_mask(void) const
{
    t_network_session_parameter_mask valid_mask(0);
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_index];
        if (parameter->get_allowed())
        {
            valid_mask.set(parameter_index, true);
        }
    }
    return valid_mask;
}

bool c_network_session_parameters::parameter_transmitted_to_peers(e_network_session_parameter_type parameter_type) const
{
    return parameters_transmitted_to_peers(t_network_session_parameter_mask_no_init::make_flag(parameter_type));
}

bool c_network_session_parameters::parameters_transmitted_to_peers(t_network_session_parameter_mask parameter_mask) const
{
    c_network_session_membership const * membership = m_session->get_session_membership();
    long host_peer_index = membership->host_peer_index();
    bool updates_transmitted = true;
    for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
    {
        if (peer_index != host_peer_index)
        {
            t_network_session_parameter_mask outstanding_mask = get_outstanding_parameter_update_mask_for_peer(peer_index);
            if (!(outstanding_mask & parameter_mask).is_clear())
            {
                updates_transmitted = false;
                break;
            }
        }
    }
    return updates_transmitted;
}

bool c_network_session_parameters::parameter_outgoing_change_request(e_network_session_parameter_type parameter_type) const
{
    bool outgoing = false;
    if (m_session->is_leader())
    {
        c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_type];
        outgoing = parameter->desires_change_request();
    }
    return outgoing;
}

bool c_network_session_parameters::parameter_incoming_change_request(e_network_session_parameter_type parameter_type) const
{
    bool incoming = false;
    if (m_session->is_host())
    {
        c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_type];
        incoming = parameter->change_request_incoming();
    }
    return incoming;
}

bool c_network_session_parameters::handle_update(s_network_message_parameters_update const * update)
{
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(1207, update);
    if (!m_session->compare_session_id(&update->session_id))
    {
        generate_event(_event_error, "networking:session_parameters: [%s] session id mismatch handling update", get_session_description());
    }
    else if (m_session->is_host())
    {
        generate_event(_event_error, "networking:session_parameters: [%s] received update as host?", get_session_description());
    }
    else if (update->updated_parameters.is_clear() && update->cleared_parameters.is_clear())
    {
        generate_event(_event_error, "networking:session_parameters: [%s] received update with no updated parameter flags?", get_session_description());
    }
    else
    {
        long handled_update_size = 0;
        t_network_session_parameter_mask handled_update_mask(0);
        generate_event(
            _event_status,
            "networking:session_parameters: [%s] handling session parameter update [cleared 0x%08X updated 0x%08X initial:%s]",
            get_session_description(),
            update->cleared_parameters,
            update->updated_parameters,
            update->initial_update ? "YES" : "NO");
        if (update->initial_update)
        {
            generate_event(_event_status, "networking:session_parameters: [%s] received initial update, clearing", get_session_description());
            clear();
            m_flags.set(_network_session_parameters_acknowledge_initial_update_bit, true);
        }
        if (!update->cleared_parameters.is_clear())
        {
            for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
            {
                if (update->cleared_parameters.test(parameter_index))
                {
                    c_network_session_parameter_base * parameter = m_parameter_interfaces[parameter_index];
                    if (parameter->desires_change_request())
                    {
                        generate_event(_event_message, "networking:session_parameters: not clearing parameter %d as it has a change request pending", parameter_index);
                    }
                    else
                    {
                        parameter->clear();
                    }
                }
            }
        }
        if (!update->updated_parameters.is_clear())
        {
            success = parameters_handle_update(update->updated_parameters, update->payload, sizeof(update->payload), &handled_update_size, &handled_update_mask);
        }
        if (!success)
        {
            generate_event(
                _event_error,
                "networking:session_parameters: [%s] failed to handle update (params 0x%8X/cleared 0x%08X/initial %s)",
                get_session_description(),
                update->updated_parameters,
                update->cleared_parameters,
                update->initial_update ? "YES" : "NO");
        }
        else if (!handled_update_mask.is_clear() && handled_update_size == 0)
        {
            generate_event(_event_error, "networking:session_parameters: [%s] we think we handled an update but our size is 0?", get_session_description());
        }
        else
        {
            m_flags.set(_network_session_parameters_initial_update_received_bit, true);
        }
    }
    return success;
}

bool c_network_session_parameters::handle_change_request(e_parameter_change_request_source source, s_network_message_parameters_request const * change_request, long peer_index)
{
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(1314, change_request);
    if (!m_session->compare_session_id(&change_request->session_id))
    {
        generate_event(_event_error, "networking:session_parameters: [%s] session id mismatch handling change request", get_session_description());
    }
    else if (!m_session->is_host())
    {
        generate_event(_event_error, "networking:session_parameters: [%s] not host, can't handle change request", get_session_description());
    }
    else
    {
        unsigned char const * change_request_payload = change_request->payload;
        long change_request_payload_size = 0;
        generate_event(
            _event_status,
            "networking:session_parameters: [%s] handling session parameter change request [requested 0x%08X]",
            get_session_description(),
            change_request->change_request_parameters);
        if (change_request->initial_update_received)
        {
            m_peer_initial_update_acknowledged_flags.set(peer_index, true);
        }
        for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; success && parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
        {
            if (TEST_BIT_64(change_request->change_request_parameters, parameter_index))
            {
                c_network_session_parameter_base * parameter = m_parameter_interfaces[parameter_index];
                long change_request_size = parameter->get_change_request_size();
                long aligned_change_request_size = align_up(change_request_size, 2);
                if (change_request_payload_size + aligned_change_request_size <= sizeof(change_request->payload))
                {
                    success = parameter->handle_change_request(change_request_payload, change_request_size);
                    if (!success)
                    {
                        generate_event(_event_error, "networking:session_parameters: [%s] parameter %d failed to handle change request", get_session_description(), parameter_index);
                    }
                    else
                    {
                        change_request_payload += aligned_change_request_size;
                        change_request_payload_size += aligned_change_request_size;
                    }
                }
                else
                {
                    generate_event(
                        _event_error,
                        "networking:session_parameters: [%s] parameter %d [%s] change request size out of bounds of payload size [0x%8X 0x%8X 0x%8X]",
                        get_session_description(),
                        parameter_index,
                        parameter->m_parameter_type_description,
                        change_request_size,
                        change_request_payload_size,
                        sizeof(change_request->payload));
                    success = false;
                }
            }
        }
    }
    return success;
}

/* ---------- private code */

void c_network_session_parameters::add_parameters_to_update(
    long peer_index,
    e_session_parameter_update_subset update_subset,
    bool suppress_chunked_parameters,
    unsigned char * parameter_update_payload,
    long maximum_update_size,
    t_network_session_parameter_mask * parameters_update_mask_out,
    long * parameter_update_size_out)
{
    long parameter_update_size = 0;
    t_network_session_parameter_mask parameters_update_mask = *parameters_update_mask_out;
    assert_tag_debug_untracked_jul_11_2011(1398, parameter_update_payload);
    assert_tag_debug_untracked_jul_11_2011(1399, maximum_update_size > 0);
    assert_tag_debug_untracked_jul_11_2011(1400, parameters_update_mask_out);
    assert_tag_debug_untracked_jul_11_2011(1401, parameter_update_size_out);
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_index];
        bool in_update_subset = true;
        switch (update_subset)
        {
        case _session_parameter_update_subset_high_priority:
            in_update_subset = parameter->get_update_priority() == _parameter_update_priority_high;
            break;
        case _session_parameter_update_subset_normal:
            in_update_subset = parameter->get_update_priority() == _parameter_update_priority_high || parameter->get_update_priority() == _parameter_update_priority_default;
            break;
        case _session_parameter_update_subset_low_priority:
            in_update_subset = parameter->get_update_priority() == _parameter_update_priority_low;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1426, "unreachable");
        }
        if (suppress_chunked_parameters && parameter->is_chunked())
        {
            in_update_subset = false;
        }
        if (parameter->peer_requires_update(peer_index) && in_update_subset)
        {
            long update_size = parameter->get_update_size();
            long aligned_update_size = align_up(update_size, 2);
            assert_tag_debug_untracked_jul_11_2011(1443, !parameters_update_mask.test((e_network_session_parameter_type)parameter_index));
            if (parameter_update_size + aligned_update_size < maximum_update_size)
            {
                s_network_session_parameter_update * update = reinterpret_cast<s_network_session_parameter_update *>(parameter_update_payload);
                update->payload = update + 1;
                parameter->build_update(peer_index, update, update_size);
                update->payload = NULL;
                parameter_update_payload += aligned_update_size;
                parameter_update_size += aligned_update_size;
                parameters_update_mask.set(parameter_index, true);
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(1462, parameter->get_update_priority() != _parameter_update_priority_high);
                break;
            }
        }
    }
    *parameters_update_mask_out = parameters_update_mask;
    *parameter_update_size_out = parameter_update_size;
}

bool c_network_session_parameters::parameters_handle_update(
    t_network_session_parameter_mask update_parameter_mask,
    unsigned char const * update,
    long update_max_size,
    long * updated_size_out,
    t_network_session_parameter_mask * handled_update_mask_out)
{
    bool update_handled = true;
    t_network_session_parameter_mask handled_update_mask(0);
    long handled_size = 0;
    assert_tag_debug_untracked_jul_11_2011(1485, !update_parameter_mask.is_clear());
    assert_tag_debug_untracked_jul_11_2011(1486, update);
    assert_tag_debug_untracked_jul_11_2011(1487, update_max_size > 0);
    assert_tag_debug_untracked_jul_11_2011(1488, updated_size_out);
    assert_tag_debug_untracked_jul_11_2011(1489, handled_update_mask_out);
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; update_handled && parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        c_network_session_parameter_base * parameter = m_parameter_interfaces[parameter_index];
        if (update_parameter_mask.test(parameter_index))
        {
            long update_size = parameter->get_update_size();
            long aligned_update_size = align_up(update_size, 2);
            s_network_session_parameter_update parameter_update = *reinterpret_cast<s_network_session_parameter_update const *>(update);
            assert_tag_debug_untracked_jul_11_2011(1503, (aligned_update_size + handled_size) < update_max_size);
            parameter_update.payload = const_cast<unsigned char *>(update) + sizeof(s_network_session_parameter_update);
            update_handled = parameter->handle_update(&parameter_update, update_size);
            if (!update_handled)
            {
                generate_event(_event_error, "networking:session_parameters: failed to handle update for parameter index %d", parameter_index);
            }
            else
            {
                update += aligned_update_size;
                handled_size += aligned_update_size;
                handled_update_mask.set(parameter_index, true);
            }
        }
    }
    *updated_size_out = handled_size;
    *handled_update_mask_out = handled_update_mask;
    return update_handled;
}

void c_network_session_parameters::check_to_send_normal_update_for_peer(long peer_index)
{
    s_network_message_parameters_update parameters_update_message;
    c_network_session_membership const * membership = m_session->get_session_membership();
    t_network_session_parameter_mask parameters_clear_mask = build_clear_mask_for_peer(peer_index);
    e_session_parameter_update_subset subset = _session_parameter_update_subset_normal;
    bool suppress_chunked_parameters = false;
    long peer_channel_index = m_session->get_peer_channel_index(peer_index);
    e_network_channel_manager_owner channel_manager_owner = m_session->channel_manager_owner();
    if (!membership->is_peer_established(peer_index))
    {
        subset = _session_parameter_update_subset_high_priority;
    }
    if (peer_channel_index != NONE)
    {
        long const reserved_message_space_bytes = 384;
        c_network_channel const * channel = m_channel_manager->channel_get_network_channel(channel_manager_owner, peer_channel_index);
        float minimum_space_fraction = 1.0f - static_cast<float>(reserved_message_space_bytes) / static_cast<float>(channel->get_message_space_maximum_size_bytes(_network_channel_message_queue_reliable));
        float available_fraction = static_cast<float>(channel->get_message_space_available(_network_channel_message_queue_reliable)) / static_cast<float>(channel->get_message_space_maximum_size_bytes(_network_channel_message_queue_reliable));
        if (available_fraction < minimum_space_fraction)
        {
            suppress_chunked_parameters = true;
        }
    }
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_index];
        if (parameter->is_chunked() &&
            parameter->peer_requires_update(peer_index) &&
            network_time_since(parameter->get_last_peer_update_timestamp(peer_index)) > 1000)
        {
            generate_event(_event_warning, "networking:session_parameters: [%s] chunked parameter suppression forced off for peer %d param %d.", get_session_description(), peer_index, parameter_index);
            suppress_chunked_parameters = false;
        }
    }
    {
        t_network_session_parameter_mask parameters_update_mask = build_update_for_peer(peer_index, subset, suppress_chunked_parameters, &parameters_update_message);
        assert_tag_debug_untracked_jul_11_2011(1601, (parameters_update_mask & parameters_clear_mask).is_clear());
        if (!parameters_update_mask.is_clear() || !parameters_clear_mask.is_clear())
        {
            assert_tag_debug_untracked_jul_11_2011(1607, peer_channel_index != NONE);
            if (!m_channel_manager->channel_connected(channel_manager_owner, peer_channel_index))
            {
                return;
            }
            if (m_channel_manager->channel_backlogged(channel_manager_owner, peer_channel_index, _network_message_type_parameters_update, false))
            {
                m_channel_manager->channel_set_waiting_on_backlog(channel_manager_owner, peer_channel_index, _network_message_type_parameters_update, false);
            }
            else
            {
                finalize_and_send_update_to_peer(peer_index, &parameters_update_message, parameters_update_mask, parameters_clear_mask, false);
            }
        }
    }
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

unsigned long network_time_get(void)
{
    unsigned long time;
    if (network_time_globals.clock_paused)
    {
        time = network_time_globals.time;
    }
    else
    {
        time = network_time_get_exact();
    }
    return time;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void c_network_session_parameters::check_to_send_low_priority_update_for_peer(long peer_index)
{
    static unsigned long x_last_log_time;
    s_network_message_parameters_update parameters_update_message;
    e_session_parameter_update_subset update_subset = _session_parameter_update_subset_low_priority;
    t_network_session_parameter_mask parameters_update_mask = build_update_for_peer(peer_index, update_subset, false, &parameters_update_message);
    if (!parameters_update_mask.is_clear())
    {
        if (m_peer_initial_update_acknowledged_flags.test(peer_index))
        {
            long peer_channel_index = m_session->get_peer_channel_index(peer_index);
            e_network_channel_manager_owner channel_manager_owner = m_session->channel_manager_owner();
            assert_tag_debug_untracked_jul_11_2011(1664, peer_channel_index != NONE);
            if (!m_channel_manager->channel_connected(channel_manager_owner, peer_channel_index))
            {
                // the channel is not up yet, try again on a later update
            }
            else
            {
                c_network_channel const * channel = m_channel_manager->channel_get_network_channel(channel_manager_owner, peer_channel_index);
                if (channel != NULL)
                {
                    c_network_message_queue const * message_queue = channel->network_message_queue_get(static_cast<e_network_channel_message_queue>(1));
                    long outgoing_fragment_count = message_queue->get_outgoing_fragment_count(_network_message_type_parameters_update, 255);
                    if (outgoing_fragment_count == 0)
                    {
                        if (m_channel_manager->channel_backlogged(channel_manager_owner, peer_channel_index, _network_message_type_parameters_update, true))
                        {
                            m_channel_manager->channel_set_waiting_on_backlog(channel_manager_owner, peer_channel_index, _network_message_type_parameters_update, true);
                        }
                        else
                        {
                            finalize_and_send_update_to_peer(peer_index, &parameters_update_message, parameters_update_mask, t_network_session_parameter_mask(0), true);
                        }
                    }
                }
            }
        }
        else if (system_milliseconds() > x_last_log_time + 1000)
        {
            generate_event(
                _event_warning,
                "networking:session_parameters: [%s] can't consider low pri session parameters for peer %d because we're waiting for their ack of our initial update.  Waiting to send params: %s",
                get_session_description(),
                peer_index,
                parameters_update_mask.to_string().get_string());
            x_last_log_time = system_milliseconds();
        }
    }
}

void c_network_session_parameters::finalize_and_send_update_to_peer(
    long peer_index,
    s_network_message_parameters_update * parameters_update_message,
    t_network_session_parameter_mask parameters_update_mask,
    t_network_session_parameter_mask parameters_clear_mask,
    bool low_priority)
{
    long peer_channel_index = m_session->get_peer_channel_index(peer_index);
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        if (parameters_update_mask.test(parameter_index))
        {
            c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_index];
            if (low_priority)
            {
                assert_tag_debug_untracked_jul_11_2011(1747, parameter->get_update_priority() == _parameter_update_priority_low);
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(1751, parameter->get_update_priority() != _parameter_update_priority_low);
            }
        }
    }
    if (low_priority)
    {
        assert_tag_debug_untracked_jul_11_2011(1759, parameters_clear_mask.is_clear());
    }
    if (!m_peer_initial_update_acknowledged_flags.test(peer_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1768, !low_priority);
    }
    m_session->get_session_id(&parameters_update_message->session_id);
    parameters_update_message->initial_update = !m_peer_initial_update_sent_flags.test(peer_index);
    parameters_update_message->updated_parameters = parameters_update_mask;
    parameters_update_message->cleared_parameters = parameters_clear_mask;
    generate_event(
        _event_status,
        "networking:session_parameters: [%s] sending session parameter update [cleared 0x%08X updated 0x%08X initial:%s]",
        get_session_description(),
        parameters_update_message->cleared_parameters.get_unsafe(),
        parameters_update_message->updated_parameters.get_unsafe(),
        parameters_update_message->initial_update ? "YES" : "NO");
    m_channel_manager->channel_send_message(m_session->channel_manager_owner(), peer_channel_index, false, low_priority, _network_message_type_parameters_update, sizeof(*parameters_update_message), parameters_update_message);
    if (!low_priority)
    {
        m_peer_initial_update_sent_flags.set(peer_index, true);
    }
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        c_network_session_parameter_base * parameter = m_parameter_interfaces[parameter_index];
        if (parameters_clear_mask.test(parameter_index))
        {
            parameter->notify_clear_sent_to_peer(peer_index);
        }
        else if (parameters_update_mask.test(parameter_index))
        {
            parameter->notify_update_sent_to_peer(peer_index);
        }
    }
}

t_network_session_parameter_mask c_network_session_parameters::build_update_for_peer(
    long peer_index,
    e_session_parameter_update_subset update_subset,
    bool suppress_chunked_parameters,
    s_network_message_parameters_update * parameters_update_message)
{
    t_network_session_parameter_mask parameters_update_mask;
    long parameters_update_payload_size = 0;
    memset_fast(1827, parameters_update_message, 0, sizeof(*parameters_update_message));
    parameters_update_mask.clear();
    add_parameters_to_update(peer_index, update_subset, suppress_chunked_parameters, parameters_update_message->payload, sizeof(parameters_update_message->payload), &parameters_update_mask, &parameters_update_payload_size);
    assert_tag_debug_untracked_jul_11_2011(1839, parameters_update_payload_size < sizeof(parameters_update_message->payload));
    if (!parameters_update_mask.is_clear())
    {
        assert_tag_debug_untracked_jul_11_2011(1844, parameters_update_payload_size > 0);
    }
    return parameters_update_mask;
}

t_network_session_parameter_mask c_network_session_parameters::build_clear_mask_for_peer(long peer_index)
{
    t_network_session_parameter_mask parameters_clear_mask;
    parameters_clear_mask.clear();
    for (e_network_session_parameter_type parameter_index = _network_session_parameter_0; parameter_index < NUMBEROF(m_parameter_interfaces.m_elements); parameter_index++)
    {
        c_network_session_parameter_base const * parameter = m_parameter_interfaces[parameter_index];
        if (parameter->peer_requires_clear(peer_index))
        {
            parameters_clear_mask.set(parameter_index, true);
        }
    }
    return parameters_clear_mask;
}
