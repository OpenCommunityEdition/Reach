#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_scheduler.cpp"

/* ---------- headers */

#include "omaha\networking\replication\replication_scheduler.h"
#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation/baselib/algorithms/qsort_fast.inl"
#include "networkinglib\network_bandwidth_desires.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\delivery\network_link.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\replication\replication_entity.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view.h"
#include "omaha\simulation\simulation_view_telemetry.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long get_channel_index_from_view_index(long view_index)
{
    long channel_index = NONE;
    c_simulation_world * world = simulation_get_world_if_exists();
    if (world != NULL)
    {
        c_simulation_view * view = world->get_view_by_index(view_index);
        if (view != NULL)
        {
            channel_index = view->get_channel_index();
        }
    }
    if (channel_index == NONE)
    {
        generate_event(_event_error, "networking:replication:scheduler: get_channel_index_from_view_index failed, daldridge wants to know.");
    }
    return channel_index;
}

void clear_bandwidth_desires_by_view_index(long view_index)
{
    long channel_index = get_channel_index_from_view_index(view_index);
    if (channel_index != NONE)
    {
        network_bandwidth_desires_clear(channel_index);
    }
}

void c_replication_scheduler::initialize(long view_index, char const * view_description)
{
    s_replication_outgoing_request::test_safety_of_maximum_request_identifier_index(k_replication_event_maximum_request_identifier_index);
    s_replication_outgoing_request::test_safety_of_maximum_request_identifier_index(k_replication_entity_maximum_request_identifier_index);
    s_replication_outgoing_request::test_safety_of_maximum_request_identifier_index(k_replication_control_maximum_request_identifier_index);
    assert_tag_debug_untracked_jul_11_2011(88, !m_initialized);
    m_view_index = view_index;
    m_total_terminator_bits = 0;
    for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
    {
        m_clients[client_index] = NULL;
        m_client_terminator_bits[client_index] = 0;
    }
    m_telemetry_provider = NULL;
    m_quality_tracker.initialize();
    m_initialized = true;
    clear_bandwidth_desires_by_view_index(m_view_index);
    m_view_description[0] = 0;
    if (view_description != NULL)
    {
        csstrnzcpy(m_view_description, view_description, sizeof(m_view_description));
    }
    m_wasted_bits_statistics.initialize(k_replication_scheduler_wasted_bits_period_msec);
}

void c_replication_scheduler::destroy(void)
{
    assert_tag_debug_untracked_jul_11_2011(123, m_initialized);
    clear_bandwidth_desires_by_view_index(m_view_index);
    m_quality_tracker.dispose();
    m_initialized = false;
}

bool c_replication_scheduler::has_data_to_transmit(bool * data_requires_acknowledgement) const
{
    bool data_to_transmit = false;
    assert_tag_debug_untracked_jul_11_2011(144, m_initialized);
    for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
    {
        c_replication_scheduler_client * client = m_clients[client_index];
        if (client != NULL && client->has_data_to_transmit())
        {
            data_to_transmit = true;
            *data_requires_acknowledgement = true;
        }
    }
    return data_to_transmit;
}

void c_replication_scheduler::register_client(long client_index, c_replication_scheduler_client * client)
{
    assert_tag_debug_untracked_jul_11_2011(167, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(168, VALID_INDEX(client_index, NUMBEROF(m_clients)));
    assert_tag_debug_untracked_jul_11_2011(169, m_clients[client_index]== NULL);
    m_clients[client_index] = client;
    m_client_terminator_bits[client_index] = client->terminator_required_bits();
    m_total_terminator_bits += m_client_terminator_bits[client_index];
    client->m_client_index = client_index;
}

void c_replication_scheduler::deregister_client(long client_index)
{
    assert_tag_debug_untracked_jul_11_2011(181, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(182, VALID_INDEX(client_index, NUMBEROF(m_clients)));
    assert_tag_debug_untracked_jul_11_2011(183, m_clients[client_index]!= NULL);
    m_total_terminator_bits -= m_client_terminator_bits[client_index];
    m_clients[client_index] = NULL;
}

void c_replication_scheduler::register_telemetry_provider(c_simulation_view_telemetry_provider * telemetry_provider)
{
    assert_tag_debug_untracked_jul_11_2011(193, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(194, m_telemetry_provider==NULL);
    m_telemetry_provider = telemetry_provider;
}

void c_replication_scheduler::deregister_telemetry_provider(void)
{
    assert_tag_debug_untracked_jul_11_2011(201, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(202, m_telemetry_provider!=NULL);
    m_telemetry_provider = NULL;
}

long c_replication_scheduler::space_required_bits(long packet_size_bits, long packet_remaining_bits)
{
    assert_tag_debug_untracked_jul_11_2011(212, m_initialized);
    return m_total_terminator_bits + k_replication_scheduler_header_bits;
}

bool c_replication_scheduler::write_to_packet(long packet_sequence_number, c_bitstream * packet, long reserved_space_bits, long must_leave_space_bits)
{
    s_replication_outgoing_request requests[k_replication_scheduler_maximum_outgoing_requests];
    long number_of_requests = 0;
    void const * telemetry_data = NULL;
    bool desired_more_data = false;
    bool entity_index_bucket_encoding_enabled = replication_entity_get_bucket_encoding_enabled();

    assert_tag_debug_untracked_jul_11_2011(251, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(252, packet);
    assert_tag_debug_untracked_jul_11_2011(253, m_telemetry_provider!=NULL);

    telemetry_data = m_telemetry_provider->get_telemetry_for_for_view();
    m_telemetry_provider->packet_send_begin();

    packet->write_bool("bucket_encoding_enabled", replication_entity_get_bucket_encoding_enabled());
    packet->write_bool("expecting_remote_client", view_is_to_remote_client());
    assert_tag_debug_untracked_jul_11_2011(270, !replication_entity_bucket_encoding_setting_is_overridden());

    for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
    {
        c_replication_scheduler_client * client = m_clients[client_index];
        if (client != NULL && client->has_data_to_transmit())
        {
            number_of_requests += client->build_outgoing_requests(
                telemetry_data,
                k_replication_scheduler_maximum_outgoing_requests - number_of_requests,
                &requests[number_of_requests]);
        }
    }

    if (number_of_requests == k_replication_scheduler_maximum_outgoing_requests)
    {
        generate_event(_event_error, "Some replication outgoing requests could not be built due to more than %d requests being extant.", k_replication_scheduler_maximum_outgoing_requests);
    }

    qsort_elements_fast(static_cast<s_sorted_replication_outgoing_request *>(requests), number_of_requests, NULL);
    number_of_requests = CEILING(number_of_requests, k_replication_scheduler_maximum_incoming_requests);

    if (get_network_configuration().replication.m_u32_1314 != 0)
    {
        c_simulation_world * simulation_world = simulation_get_world_if_exists();
        if (simulation_world != NULL && simulation_world->get_view_count() > 0)
        {
            long max_request_for_this_view = get_network_configuration().replication.m_u32_1314 / simulation_world->get_view_count();
            number_of_requests = CEILING(number_of_requests, max_request_for_this_view);
        }
    }

    {
        unsigned char packet_buffer[k_replication_scheduler_client_count * k_network_link_maximum_game_data_size];
        long usable_remaining_bits = packet->get_space_left_in_bits() - must_leave_space_bits;
        c_bitstream client_packets[k_replication_scheduler_client_count];
        long first_request_not_written = NONE;

        assert_tag_debug_untracked_jul_11_2011(334, usable_remaining_bits >= reserved_space_bits);
        assert_tag_debug_untracked_jul_11_2011(335, reserved_space_bits>=m_total_terminator_bits);
        usable_remaining_bits -= m_total_terminator_bits;

        for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
        {
            c_bitstream * client_packet = &client_packets[client_index];
            long offset = client_index * k_network_link_maximum_game_data_size;
            unsigned char * buffer = &packet_buffer[offset];
            assert_tag_debug_untracked_jul_11_2011(350, (offset+k_network_link_maximum_game_data_size)<=sizeof(packet_buffer));
            client_packet->set_data(buffer, k_network_link_maximum_game_data_size);
            client_packet->begin_writing(1);
        }

        if (packet_sequence_number != NONE)
        {
            long const k_minimum_usable_bits = 7;
            long const k_overflow_usable_bits = 50;
            long const k_maximum_overflowed_requests = 10;
            long overflowed_request_count = 0;
            bool done = false;
            bool print_requests = false;

            if (network_globals.m_print_replication_requests && (!g_network_status_filter_name[0] || csstristr(m_view_description, g_network_status_filter_name)))
            {
                print_requests = true;
            }
            if (print_requests)
            {
                generate_event(_event_warning, "networking: ========== REPLICATION REQUESTS ==========");
            }

            for (long request_index = 0; request_index < number_of_requests; request_index++)
            {
                long client_index = requests[request_index].get_client_index();
                c_replication_scheduler_client * client = m_clients[client_index];
                c_bitstream * client_packet = &client_packets[client_index];

                assert_tag_debug_untracked_jul_11_2011(385, VALID_INDEX(client_index, NUMBEROF(m_clients)));

                if (client == NULL)
                {
                    generate_event(_event_error, "networking:replication: invalid client! inconceivable!");
                }
                else
                {
                    char client_request_description[1024];
                    long bits_used;
                    long client_must_leave_space_bits;
                    s_replication_scheduler_client_write_to_packet_data write_data;

                    if (print_requests)
                    {
                        m_clients[client_index]->write_request_description_to_string(
                            &requests[request_index],
                            telemetry_data,
                            NUMBEROF(client_request_description),
                            client_request_description);
                    }

                    bits_used = client_packet->get_space_used_in_bits();
                    client_must_leave_space_bits = client_packet->get_space_left_in_bits() - usable_remaining_bits;
                    assert_tag_debug_untracked_jul_11_2011(429, client_must_leave_space_bits >= 0);

                    write_data.request_identifier = requests[request_index].get_request_identifier();
                    write_data.request_type = requests[request_index].get_request_type();
                    write_data.telemetry_data = telemetry_data;
                    write_data.packet_sequence_number = packet_sequence_number;
                    write_data.packet = client_packet;
                    write_data.must_leave_space_bits = client_must_leave_space_bits;
                    write_data.last_second_quality = get_quality()->last_second_quality;
                    client->write_to_packet(&write_data);

                    bits_used = client_packet->get_space_used_in_bits() - bits_used;
                    assert_tag_debug_untracked_jul_11_2011(442, bits_used <= usable_remaining_bits);
                    usable_remaining_bits -= bits_used;

                    if (bits_used >= 0)
                    {
                        if (usable_remaining_bits <= k_minimum_usable_bits)
                        {
                            if (first_request_not_written == NONE)
                            {
                                first_request_not_written = request_index + 1;
                                if (first_request_not_written == number_of_requests)
                                {
                                    first_request_not_written = NONE;
                                }
                            }
                            done = true;
                        }
                    }
                    else
                    {
                        if (first_request_not_written == NONE)
                        {
                            first_request_not_written = request_index;
                        }
                        if (usable_remaining_bits <= k_overflow_usable_bits)
                        {
                            overflowed_request_count++;
                            if (overflowed_request_count >= k_maximum_overflowed_requests)
                            {
                                generate_event(
                                    _event_verbose,
                                    "networking:replication: Scheduler write_to_packet ended due to overflowing requests. %d bits wasted, %d requests overflowed, %f was the priority of the last failed request.",
                                    usable_remaining_bits,
                                    overflowed_request_count,
                                    requests[request_index].get_priority());
                                done = true;
                            }
                        }
                    }

                    if (print_requests)
                    {
                        if (bits_used == 0)
                        {
                            generate_event(
                                _event_warning,
                                "networking: [%6.4f]:available=%d:FAILED:%s",
                                requests[request_index].get_priority(),
                                usable_remaining_bits + bits_used,
                                client_request_description);
                        }
                        else
                        {
                            generate_event(
                                _event_warning,
                                "networking: [%6.4f]:available=%d:sent=%d:%s",
                                requests[request_index].get_priority(),
                                usable_remaining_bits + bits_used,
                                bits_used,
                                client_request_description);
                        }
                    }
                }

                if (done)
                {
                    break;
                }
            }
        }

        assert_tag_debug_untracked_jul_11_2011(556, usable_remaining_bits >= 0);

        if (first_request_not_written != NONE)
        {
            desired_more_data = true;
            m_wasted_bits_statistics.add_event(usable_remaining_bits);
        }

        for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
        {
            c_replication_scheduler_client * client = m_clients[client_index];
            c_bitstream * client_packet = &client_packets[client_index];
            if (client != NULL)
            {
                long bits_used = client_packet->get_space_used_in_bits();
                client->write_terminator_to_packet(packet_sequence_number, client_packet);
                bits_used = client_packet->get_space_used_in_bits() - bits_used;
                assert_tag_debug_untracked_jul_11_2011(581, bits_used <= m_client_terminator_bits[client_index]);
            }
        }

        packet->push_structure("replication-scheduler", NONE, 0);
        for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
        {
            c_replication_scheduler_client * client = m_clients[client_index];
            c_bitstream * client_packet = &client_packets[client_index];
            if (client != NULL)
            {
                packet->push_structure("client-payload", NONE, 0);
                assert_tag_debug_untracked_jul_11_2011(596, client_packet->get_space_used_in_bits() > 0);
                client_packet->finish_writing(NULL);
                packet->append(client_packet);
                packet->pop_structure("client-payload", NONE);
            }
        }
        packet->pop_structure("replication-scheduler", NONE);

        assert_tag_debug_untracked_jul_11_2011(606, packet->get_space_left_in_bits() >= must_leave_space_bits);
        m_quality_tracker.add_packet_quality_sample(requests, number_of_requests, first_request_not_written);
    }

    m_telemetry_provider->packet_send_end();
    assert_tag_debug_untracked_jul_11_2011(619, entity_index_bucket_encoding_enabled==replication_entity_get_bucket_encoding_enabled());
    return desired_more_data;
}

e_network_read_result c_replication_scheduler::read_from_packet(s_received_packet_info * packet_info, c_bitstream * packet)
{
    long number_of_requests = 0;
    e_network_read_result read_result = _network_read_result_ok;
    long client_first_request[k_replication_scheduler_client_count + 1];
    s_replication_incoming_request requests[k_replication_scheduler_maximum_incoming_requests];
    bool bucket_encoding_enabled = false;
    bool expecting_remote_client = false;
    bool ignore_requests = false;

    assert_tag_debug_untracked_jul_11_2011(636, m_initialized);

    bucket_encoding_enabled = packet->read_bool("bucket_encoding_enabled");
    if (!packet->read_only_for_consistency() && !view_is_to_remote_client())
    {
        replication_entity_set_bucket_encoding_enabled(bucket_encoding_enabled);
    }

    expecting_remote_client = packet->read_bool("expecting_remote_client");
    if (!packet->read_only_for_consistency() && expecting_remote_client != !view_is_to_remote_client())
    {
        generate_event(
            _event_error,
            "networking:replication:scheduler: (%d) remote machine thinks we're a %s but we're not - we don't handle this properly in release!",
            m_view_index,
            expecting_remote_client ? "CLIENT" : "AUTHORITY");
    }

    c_replication_entity_bucket_encoding_scope_controller bucket_encoding_scope_controller(bucket_encoding_enabled);

    packet->push_structure("replication-scheduler", NONE, 0);
    for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
    {
        c_replication_scheduler_client * client = m_clients[client_index];
        client_first_request[client_index] = number_of_requests;
        if (client != NULL && read_result == _network_read_result_ok)
        {
            long client_number_of_requests = 0;
            packet->push_structure("client-payload", NONE, 0);
            read_result = client->read_from_packet(
                packet_info,
                packet,
                k_replication_scheduler_maximum_incoming_requests - number_of_requests,
                &requests[number_of_requests],
                &client_number_of_requests);
            if (read_result == _network_read_result_ok)
            {
                packet->pop_structure("client-payload", NONE);
            }
            number_of_requests += client_number_of_requests;
            assert_tag_debug_untracked_jul_11_2011(691, number_of_requests<=NUMBEROF(requests));
        }
    }
    client_first_request[k_replication_scheduler_client_count] = number_of_requests;
    packet->pop_structure("replication-scheduler", NONE);

    if (read_result == _network_read_result_ok && !ignore_requests && !packet->read_only_for_consistency())
    {
        for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
        {
            c_replication_scheduler_client * client = m_clients[client_index];
            long request_index = client_first_request[client_index];
            long sentinel_request_index = client_first_request[client_index + 1];
            while (request_index < sentinel_request_index)
            {
                assert_tag_debug_untracked_jul_11_2011(711, client!=NULL);
                client->process_incoming_request(&requests[request_index]);
                request_index++;
            }
        }
    }

    for (long request_index = 0; request_index < number_of_requests; request_index++)
    {
        s_replication_incoming_request * request = &requests[request_index];
        for (long block_index = 0; block_index < request->block_count; block_index++)
        {
            if (request->blocks[block_index].block_data != NULL)
            {
                if (packet->read_only_for_consistency())
                {
                    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 731, request->blocks[block_index].block_type, request->blocks[block_index].block_data);
                }
                else
                {
                    switch (request->blocks[block_index].block_type)
                    {
                    case _network_memory_block_forward_simulation_queue_element:
                    {
                        c_simulation_queue_element * simulation_queue_element = *static_cast<c_simulation_queue_element **>(request->blocks[block_index].block_data);
                        c_simulation_world * world = simulation_get_world();
                        world->simulation_queue_free(simulation_queue_element);
                        break;
                    }
                    case _network_memory_block_forward_simulation_object_glue:
                    {
                        long simulation_object_glue_index = *static_cast<long *>(request->blocks[block_index].block_data);
                        simulation_object_glue_delete(simulation_object_glue_index);
                        break;
                    }
                    }
                    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 754, request->blocks[block_index].block_type, request->blocks[block_index].block_data);
                }
                request->blocks[block_index].block_data = NULL;
            }
        }
    }

    return read_result;
}

void c_replication_scheduler::notify_packet_acknowledged(long packet_sequence_number, bool a2)
{
    assert_tag_debug_untracked_jul_11_2011(770, m_initialized);
    for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
    {
        c_replication_scheduler_client * client = m_clients[client_index];
        if (client != NULL)
        {
            client->notify_packet_acknowledged(packet_sequence_number, a2);
        }
    }
}

void c_replication_scheduler::notify_packet_retired(long packet_sequence_number, bool delivered, bool unknown)
{
    assert_tag_debug_untracked_jul_11_2011(791, m_initialized);
    for (long client_index = 0; client_index < k_replication_scheduler_client_count; client_index++)
    {
        c_replication_scheduler_client * client = m_clients[client_index];
        if (client != NULL)
        {
            client->notify_packet_retired(packet_sequence_number, delivered, unknown);
        }
    }
}

void c_replication_scheduler_quality_tracker::initialize(void)
{
    memset(&m_quality, 0, sizeof(m_quality));
    m_first_unprocessed_sample_index = NONE;
}

void c_replication_scheduler_quality_tracker::dispose(void)
{
}

void c_replication_scheduler_quality_tracker::add_packet_quality_sample(s_replication_outgoing_request const * requests, long request_count, long first_request_that_did_not_fit)
{
    float quality_sample = 0.0f;
    if (first_request_that_did_not_fit == NONE)
    {
        quality_sample = 1.0f;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(836, VALID_INDEX(first_request_that_did_not_fit, request_count));
        float priority = requests[first_request_that_did_not_fit].get_priority();
        quality_sample = 1.0f - priority;
    }
    assert_tag_debug_untracked_jul_11_2011(849, IN_RANGE_INCLUSIVE(quality_sample, 0.0f, 1.0f));
    quality_sample = PIN(quality_sample, 0.0f, 1.0f);

    {
        if (m_packet_samples.full())
        {
            m_packet_samples.remove_element();
        }
        long sample_index = m_packet_samples.add_element();
        s_packet_quality_sample * sample = &m_packet_samples.get_element(sample_index);
        if (m_first_unprocessed_sample_index == NONE)
        {
            m_first_unprocessed_sample_index = sample_index;
        }
        sample->quality = quality_sample;
        sample->timestamp = network_time_get();
    }

    update();
}

unsigned long network_time_get(void)
{
    unsigned long result;
    if (network_time_globals.clock_paused)
    {
        result = network_time_globals.time;
    }
    else
    {
        result = network_time_get_exact();
    }
    return result;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void c_replication_scheduler_quality_tracker::update(void)
{
    if (m_packet_samples.count() > 0)
    {
        unsigned long oldest_sample_time = m_packet_samples.get_element(m_first_unprocessed_sample_index).timestamp;
        bool should_update = network_time_since(oldest_sample_time) > 1000.0f;
        if (should_update)
        {
            float quality_sample_total = 0.0f;
            long quality_sample_count = 0;
            unsigned long interval_end_time = oldest_sample_time + 1000;
            long first_sample_index = m_first_unprocessed_sample_index;

            m_first_unprocessed_sample_index = NONE;
            for (long sample_index = first_sample_index; sample_index != NONE; sample_index = m_packet_samples.next_element(sample_index))
            {
                s_packet_quality_sample const * sample = &m_packet_samples.get_element(sample_index);
                if (network_time_difference_msec(interval_end_time, sample->timestamp) > 0)
                {
                    m_first_unprocessed_sample_index = sample_index;
                    break;
                }
                quality_sample_total += sample->quality;
                quality_sample_count++;
            }
            assert_tag_debug_untracked_jul_11_2011(918, quality_sample_count>0);

            if (m_second_samples.full())
            {
                m_second_samples.remove_element();
            }
            m_second_samples.get_element(m_second_samples.add_element()).quality = quality_sample_total / quality_sample_count;

            {
                float recent_quality_sum = 0.0f;
                long recent_count = 0;
                float average_total = 0.0f;
                for (long sample_index = m_second_samples.last_element(); sample_index != NONE; sample_index = m_second_samples.previous_element(sample_index))
                {
                    if (recent_count < k_recent_quality_sampling_interval_seconds)
                    {
                        recent_quality_sum += m_second_samples.get_element(sample_index).quality;
                        recent_count++;
                    }
                    average_total += m_second_samples.get_element(sample_index).quality;
                }
                m_quality.last_second_quality = m_second_samples.get_element(m_second_samples.last_element()).quality;
                m_quality.recent_quality = recent_quality_sum / recent_count;
                m_quality.average_quality = average_total / m_second_samples.count();
            }
        }
    }
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

bool c_replication_scheduler::view_is_to_remote_client(void) const
{
    bool result = false;
    c_simulation_world * world = simulation_get_world_if_exists();
    if (world != NULL)
    {
        c_simulation_view * view = world->get_view_by_index(m_view_index);
        if (view != NULL)
        {
            result = view->is_client_view();
        }
        else
        {
            generate_event(_event_critical, "networking:replication:scheduler: (%d) no simulation view but replication scheduler is running!", m_view_index);
        }
    }
    else
    {
        generate_event(_event_critical, "networking:replication:scheduler: (%d) no simulation world but replication scheduler is running!", m_view_index);
    }
    return result;
}

bool s_sorted_replication_outgoing_request::compare(s_sorted_replication_outgoing_request * __restrict a, s_sorted_replication_outgoing_request * __restrict b)
{
    return a->m_quantized_priority < b->m_quantized_priority;
}

void s_sorted_replication_outgoing_request::swap(s_sorted_replication_outgoing_request * __restrict a, s_sorted_replication_outgoing_request * __restrict b, void * userdata)
{
    unsigned long * a_data = reinterpret_cast<unsigned long *>(a);
    unsigned long * b_data = reinterpret_cast<unsigned long *>(b);
    unsigned long temp = *a_data;
    *a_data = *b_data;
    *b_data = temp;
}

/* ---------- private code */
