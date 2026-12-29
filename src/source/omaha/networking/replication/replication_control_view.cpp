/* ---------- headers */

#include "omaha\networking\replication\replication_control_view.h"

#include <string.h>

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\memory\base\base_memory_windows.h"
#include "networkinglib\simulation_profiler.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\replication\replication_encoding.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view_telemetry.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_control_view.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

/* ---------- public code */

char const * control_view_get_data_block_type_name(enum control_view_data_block_type block_type)
{
    char const * type_name = "unknown";
    char const * names[] = { "control", "motion", "prediction" };
    if (block_type >= _control_view_data_block_type_control && block_type < k_control_view_data_block_type_count)
    {
        type_name = names[block_type];
    }
    return type_name;
}

void c_replication_control_view::initialize(c_simulation_view_telemetry_provider * telemetry_provider)
{
    assert_tag_debug_untracked_jul_11_2011(47, !m_initialized);
    assert_tag_debug_untracked_jul_11_2011(48, telemetry_provider);
    m_initialized = true;
    m_telemetry_provider = telemetry_provider;
    m_motion_available_send.clear();
    m_motion_available_receive.clear();
    m_prediction_available_send.clear();
    m_prediction_available_receive.clear();
    m_prediction_read.clear();
    for (long control_index = 0; control_index < k_network_maximum_control_streams; ++control_index)
    {
        m_last_motion_transmit_time[control_index] = 0;
    }
}

void c_replication_control_view::destroy(void)
{
    assert_tag_debug_untracked_jul_11_2011(74, m_initialized);
    m_initialized = false;
    m_telemetry_provider = NULL;
}

void c_replication_control_view::send_motion(long control_index, s_player_motion const * motion)
{
    assert_tag_debug_untracked_jul_11_2011(87, control_index>=0 && control_index<k_network_maximum_control_streams);
    assert_tag_debug_untracked_jul_11_2011(88, motion);
    assert_tag_debug_untracked_jul_11_2011(89, player_motion_valid(motion));
    do
    {
        if (sizeof(s_player_motion) > 100)
        {
            memcpy_big_crossplatform_internal(&m_motion[control_index], motion, sizeof(s_player_motion));
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(93, pointer_is_aligned(&m_motion[control_index], 2));
            assert_tag_debug_untracked_jul_11_2011(93, pointer_is_aligned(motion, 2));
            if (!pointer_is_aligned(&m_motion[control_index], 2) || !pointer_is_aligned(motion, 2) || ((sizeof(s_player_motion) & MASK(2)) != 0))
            {
                do
                {
                    static volatile long x_event_category_index = -1;
                    s_event_properties properties = { _event_error, 0, x_event_category_index };
                    if (event_query(&properties))
                    {
                        long event_id = event_process(
                            &properties,
                            "memory: memcpy_fast (or a variant) has been called with at least one unaligned parameter (%s, %d, 0x%x, 0x%x, 0x%x).  Falling back on memcpy.",
                            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                            93,
                            &m_motion[control_index],
                            motion,
                            sizeof(s_player_motion));
                        if (properties.category_index == -1)
                        {
                            event_store_category(event_id, &x_event_category_index);
                        }
                    }
                } while (0);
                if (sizeof(s_player_motion) > 100)
                {
                    memcpy_big_crossplatform_internal(&m_motion[control_index], motion, sizeof(s_player_motion));
                }
                else
                {
                    memcpy(&m_motion[control_index], motion, sizeof(s_player_motion));
                }
                break;
            }
            {
                unsigned long const dword_count = sizeof(s_player_motion) >> 2;
                for (unsigned long dword_index = 0; dword_index < dword_count; dword_index++)
                {
                    reinterpret_cast<unsigned long *>(&m_motion[control_index])[dword_index] = reinterpret_cast<unsigned long const *>(motion)[dword_index];
                }
            }
        }
    } while (0);
    m_motion_available_send.set(control_index, true);
}

bool c_replication_control_view::retrieve_motion(long control_index, s_player_motion * motion)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(105, control_index>=0 && control_index<k_network_maximum_control_streams);
    assert_tag_debug_untracked_jul_11_2011(106, motion);
    if (m_motion_available_receive.test(control_index))
    {
        *motion = m_motion[control_index];
        assert_tag_debug_untracked_jul_11_2011(112, player_motion_valid(motion));
        m_motion_available_receive.set(control_index, false);
        result = true;
    }
    return result;
}

void c_replication_control_view::send_prediction(long control_index, s_player_prediction const * prediction)
{
    assert_tag_debug_untracked_jul_11_2011(125, control_index>=0 && control_index<k_network_maximum_control_streams);
    assert_tag_debug_untracked_jul_11_2011(126, prediction);
    assert_tag_debug_untracked_jul_11_2011(127, player_prediction_valid(prediction));
    m_prediction[control_index] = *prediction;
    m_prediction_available_send.set(control_index, true);
}

bool c_replication_control_view::retrieve_prediction(long control_index, s_player_prediction * prediction)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(141, control_index>=0 && control_index<k_network_maximum_control_streams);
    assert_tag_debug_untracked_jul_11_2011(142, prediction);
    if (m_prediction_available_receive.test(control_index))
    {
        assert_tag_debug_untracked_jul_11_2011(147, player_prediction_valid(&m_prediction[control_index]));
        *prediction = m_prediction[control_index];
        if (m_prediction_read.test(control_index))
        {
            prediction->flags.set(static_cast<e_player_prediction_flag>(0), false);
        }
        m_prediction_read.set(control_index, true);
        result = true;
    }
    return result;
}

bool c_replication_control_view::has_data_to_transmit(void)
{
    return !m_motion_available_send.is_clear() || !m_prediction_available_send.is_clear();
}

long c_replication_control_view::build_outgoing_requests(
    void const * telemetry_data,
    long maximum_number_of_requests,
    s_replication_outgoing_request * requests)
{
    long number_of_requests = 0;
    assert_tag_debug_untracked_jul_11_2011(182, has_data_to_transmit());
    for (long control_index = 0; control_index < k_network_maximum_control_streams; ++control_index)
    {
        bool has_motion = false;
        bool has_prediction = false;
        if (number_of_requests >= maximum_number_of_requests)
        {
            break;
        }
        has_motion = m_motion_available_send.test(control_index);
        has_prediction = m_prediction_available_send.test(control_index);
        if (has_motion || has_prediction)
        {
            s_replication_scalars const * config = &get_network_configuration().replication.scalars;
            s_replication_outgoing_request * request = &requests[number_of_requests++];
            assert_tag_debug_untracked_jul_11_2011(204, number_of_requests<=maximum_number_of_requests);
            float priority = config->m_f32_12F8;
            if (has_motion)
            {
                long desired_period;
                float relevance;
                m_telemetry_provider->calculate_control_relevance(control_index, telemetry_data, &relevance, &desired_period);
                long elapsed_time = network_time_since(m_last_motion_transmit_time[control_index]);
                if (elapsed_time >= config->m_u32_12FC)
                {
                    priority = config->m_f32_1300;
                }
                else if (elapsed_time >= desired_period)
                {
                    priority = config->m_f32_1304 + (relevance * config->m_f32_1308);
                }
                else
                {
                    priority = config->m_f32_130C + (relevance * config->m_f32_1310);
                }
            }
            request->set_client_index(m_client_index);
            request->set_priority(priority);
            request->set_request_identifier(control_index);
            request->set_request_type(NONE);
        }
    }
    return number_of_requests;
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void c_replication_control_view::write_request_description_to_string(
    s_replication_outgoing_request const * request,
    void const * telemetry_data,
    long buffer_length,
    char * buffer)
{
    long control_index = request->get_request_identifier();
    assert_tag_debug_untracked_jul_11_2011(257, VALID_INDEX(control_index, k_network_maximum_control_streams));
    float relevance;
    long transmission_period;
    m_telemetry_provider->calculate_control_relevance(control_index, telemetry_data, &relevance, &transmission_period);
    csnzprintf(buffer, buffer_length, "player control: control_index=%d: relevance=%5.3f", control_index, relevance);
}

void c_replication_control_view::write_to_packet(s_replication_scheduler_client_write_to_packet_data * write_data)
{
    long control_index = write_data->request_identifier;
    assert_tag_debug_untracked_jul_11_2011(275, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(276, write_data->packet_sequence_number!=NONE);
    assert_tag_debug_untracked_jul_11_2011(279, control_index>=0 && control_index<k_network_maximum_control_streams);
    assert_tag_debug_untracked_jul_11_2011(280, m_motion_available_send.test(control_index) || m_prediction_available_send.test(control_index));
    write_data->packet->push_position();
    simulation_profiler_recorder_set_current_object_index(NONE);
    simulation_profiler_recorder_record_start(
        write_data->packet,
        static_cast<e_simulation_profiler_bandwidth_use_context>(0),
        static_cast<e_simulation_profiler_attribute_type_value>(3));
    simulation_profiler_recorder_record_set_attribute(
        static_cast<e_simulation_profiler_attribute>(1),
        static_cast<unsigned char>(_control_view_data_block_type_control));
    write_data->packet->write_bool("control-exists", true);
    write_data->packet->write_integer("control-index", control_index, 4);
    simulation_profiler_recorder_record_set_attribute(
        static_cast<e_simulation_profiler_attribute>(1),
        static_cast<unsigned char>(_control_view_data_block_type_motion));
    write_data->packet->write_bool("motion-exists", m_motion_available_send.test(control_index));
    if (m_motion_available_send.test(control_index))
    {
        bandwidth_profiler_record_push(static_cast<e_bandwidth_usage_type>(0), _bandwidth_usage_context_send, write_data->packet);
        player_motion_encode(write_data->packet, &m_motion[control_index]);
        bandwidth_profiler_record_pop(static_cast<e_bandwidth_usage_type>(0), _bandwidth_usage_context_send, write_data->packet);
    }
    simulation_profiler_recorder_record_set_attribute(
        static_cast<e_simulation_profiler_attribute>(1),
        static_cast<unsigned char>(_control_view_data_block_type_prediction));
    write_data->packet->write_bool("prediction-exists", m_prediction_available_send.test(control_index));
    if (m_prediction_available_send.test(control_index))
    {
        bandwidth_profiler_record_push(static_cast<e_bandwidth_usage_type>(1), _bandwidth_usage_context_send, write_data->packet);
        player_prediction_encode(write_data->packet, &m_prediction[control_index], true);
        bandwidth_profiler_record_pop(static_cast<e_bandwidth_usage_type>(1), _bandwidth_usage_context_send, write_data->packet);
    }
    if (write_data->packet->get_space_left_in_bits() < write_data->must_leave_space_bits)
    {
        write_data->packet->pop_position(true);
        simulation_profiler_recorder_record_cancel();
    }
    else
    {
        write_data->packet->pop_position(false);
        simulation_profiler_recorder_record_stop(write_data->packet);
        m_motion_available_send.set(control_index, false);
        m_prediction_available_send.set(control_index, false);
        m_last_motion_transmit_time[control_index] = network_time_get();
    }
}

void c_replication_control_view::write_terminator_to_packet(long packet_sequence_number, c_bitstream * packet)
{
    assert_tag_debug_untracked_jul_11_2011(349, packet);
    assert_tag_debug_untracked_jul_11_2011(350, m_initialized);
    packet->write_bool("control-exists", false);
}

e_network_read_result c_replication_control_view::read_from_packet(
    s_received_packet_info const * packet_info,
    c_bitstream * packet,
    long maximum_number_of_requests,
    s_replication_incoming_request * requests,
    long * out_number_of_requests)
{
    e_network_read_result result = _network_read_result_ok;
    long number_of_requests = 0;
    assert_tag_debug_untracked_jul_11_2011(368, m_initialized);
    simulation_profiler_recorder_record_start(
        packet,
        static_cast<e_simulation_profiler_bandwidth_use_context>(1),
        static_cast<e_simulation_profiler_attribute_type_value>(3));
    simulation_profiler_recorder_set_current_object_index(NONE);
    while (result == _network_read_result_ok)
    {
        simulation_profiler_recorder_record_set_attribute(
            static_cast<e_simulation_profiler_attribute>(1),
            static_cast<unsigned char>(_control_view_data_block_type_control));
        if (packet->read_bool("control-exists"))
        {
        long control_index = packet->read_integer("control-index", 4);
        if (control_index >= 0 && control_index < k_network_maximum_control_streams)
        {
            if (number_of_requests >= maximum_number_of_requests)
            {
                generate_event(_event_error, "networking:replication:control:read_from_packet: ran out of requests");
                result = _network_read_result_corrupt;
            }
            else
        {
            struct
            {
                void * block;
                bool exists;
            } motion_state, prediction_state;
            motion_state.block = NULL;
            prediction_state.block = NULL;
            simulation_profiler_recorder_record_set_attribute(
                static_cast<e_simulation_profiler_attribute>(1),
                static_cast<unsigned char>(_control_view_data_block_type_motion));
            motion_state.exists = packet->read_bool("motion-exists");
            if (motion_state.exists)
            {
                motion_state.block = network_heap_allocate_block(
                    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                    401,
                    _network_memory_block_replication_control_motion,
                    sizeof(s_player_motion));
                if (motion_state.block != NULL)
                {
                    s_player_motion * motion = static_cast<s_player_motion *>(motion_state.block);
                    bandwidth_profiler_record_push(static_cast<e_bandwidth_usage_type>(0), _bandwidth_usage_context_receive, packet);
                    if (player_motion_decode(packet, motion))
                    {
                        assert_tag_debug_untracked_jul_11_2011(413, player_motion_valid(motion));
                    }
                    else
                    {
                        generate_event(_event_error, "networking:replication:control:read_from_packet:motion decode failed, packet is corrupt");
                        result = _network_read_result_corrupt;
                    }
                    bandwidth_profiler_record_pop(static_cast<e_bandwidth_usage_type>(0), _bandwidth_usage_context_receive, packet);
                }
                else
                {
                    char heap_description[1024];
                    generate_event(
                        _event_error,
                        "networking:replication:control: OUT OF MEMORY allocating incoming player motion [%s]",
                        network_heap_describe(heap_description, sizeof(heap_description)));
                    result = _network_read_result_error;
                }
            }
            simulation_profiler_recorder_record_set_attribute(
                static_cast<e_simulation_profiler_attribute>(1),
                static_cast<unsigned char>(_control_view_data_block_type_prediction));
            prediction_state.exists = packet->read_bool("prediction-exists");
            if (prediction_state.exists)
            {
                prediction_state.block = network_heap_allocate_block(
                    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                    441,
                    _network_memory_block_replication_control_prediction,
                    sizeof(s_player_prediction));
                if (prediction_state.block != NULL)
                {
                    s_player_prediction * prediction = static_cast<s_player_prediction *>(prediction_state.block);
                    bandwidth_profiler_record_push(static_cast<e_bandwidth_usage_type>(1), _bandwidth_usage_context_receive, packet);
                    if (player_prediction_decode(packet, prediction, true))
                    {
                        assert_tag_debug_untracked_jul_11_2011(453, player_prediction_valid(prediction));
                    }
                    else
                    {
                        generate_event(_event_error, "networking:replication:control:read_from_packet:prediction decode failed, packet is corrupt");
                        result = _network_read_result_corrupt;
                    }
                    bandwidth_profiler_record_pop(static_cast<e_bandwidth_usage_type>(1), _bandwidth_usage_context_receive, packet);
                }
                else
                {
                    char heap_description[1024];
                    generate_event(
                        _event_error,
                        "networking:replication:control: OUT OF MEMORY allocating incoming player prediction [%s]",
                        network_heap_describe(heap_description, sizeof(heap_description)));
                    result = _network_read_result_error;
                }
            }
            if (result == _network_read_result_ok && !motion_state.exists && !prediction_state.exists)
            {
                generate_event(
                    _event_error,
                    "networking:replication:control:read_from_packet: neither motion or prediction for control index %d, packet is corrupt",
                    control_index);
                result = _network_read_result_corrupt;
            }
            if (result == _network_read_result_ok && !packet_info->out_of_order)
            {
                s_replication_incoming_request * request = &requests[number_of_requests++];
                request->request_identifier = control_index;
                request->request_type = NONE;
                request->block_count = 2;
                request->blocks[0].block_type = _network_memory_block_replication_control_motion;
                request->blocks[0].block_size = motion_state.block != NULL ? sizeof(s_player_motion) : 0;
                request->blocks[0].block_data = motion_state.block;
                request->blocks[1].block_type = _network_memory_block_replication_control_prediction;
                request->blocks[1].block_size = prediction_state.block != NULL ? sizeof(s_player_prediction) : 0;
                request->blocks[1].block_data = prediction_state.block;
                motion_state.block = NULL;
                prediction_state.block = NULL;
            }
            else
            {
                if (motion_state.block != NULL)
                {
                    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 513, _network_memory_block_replication_control_motion, motion_state.block);
                    motion_state.block = NULL;
                }
                if (prediction_state.block != NULL)
                {
                    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 519, _network_memory_block_replication_control_prediction, prediction_state.block);
                    prediction_state.block = NULL;
                }
            }
        }
        }
        else
        {
            generate_event(_event_error, "networking:replication:control:read_from_packet:invalid control index, packet is corrupt");
            result = _network_read_result_corrupt;
        }
        }
        else
        {
            break;
        }
    }
    simulation_profiler_recorder_record_stop(packet);
    *out_number_of_requests = number_of_requests;
    return result;
}

void c_replication_control_view::process_incoming_request(s_replication_incoming_request * request)
{
    long control_index = request->request_identifier;
    assert_tag_debug_untracked_jul_11_2011(551, control_index>=0 && control_index<k_network_maximum_control_streams);
    assert_tag_debug_untracked_jul_11_2011(552, request->block_count==2);
    assert_tag_debug_untracked_jul_11_2011(555, request->blocks[0].block_type==_network_memory_block_replication_control_motion);
    if (request->blocks[0].block_data != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(558, request->blocks[0].block_size==sizeof(s_player_motion));
        assert_tag_debug_untracked_jul_11_2011(559, player_motion_valid((const s_player_motion *) request->blocks[0].block_data));
        memcpy(&m_motion[control_index], request->blocks[0].block_data, sizeof(s_player_motion));
        m_motion_available_receive.set(control_index, true);
    }
    assert_tag_debug_untracked_jul_11_2011(566, request->blocks[1].block_type==_network_memory_block_replication_control_prediction);
    if (request->blocks[1].block_data != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(569, request->blocks[1].block_size==sizeof(s_player_prediction));
        assert_tag_debug_untracked_jul_11_2011(570, player_prediction_valid((const s_player_prediction *) request->blocks[1].block_data));
        memcpy(&m_prediction[control_index], request->blocks[1].block_data, sizeof(s_player_prediction));
        m_prediction_available_receive.set(control_index, true);
        m_prediction_read.set(control_index, false);
    }
}

void c_replication_control_view::notify_packet_acknowledged(long packet_sequence_number, bool a2)
{
}

void c_replication_control_view::notify_packet_retired(long packet_sequence_number, bool delivered, bool unknown)
{
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
