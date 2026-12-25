#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\game_interface\\simulation_game_debug_globals.cpp"

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_debug_globals.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\simulation\priority\simulation_priority.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_object_glue.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_simulation_debug_globals_entity_definition g_simulation_debug_globals_entity_definition;

/* ---------- public code */

e_simulation_entity_type c_simulation_debug_globals_entity_definition::entity_type(void)
{
    return _simulation_entity_type_debug_globals;
}

char const * c_simulation_debug_globals_entity_definition::entity_type_name(void)
{
    return "debug-globals";
}

long c_simulation_debug_globals_entity_definition::state_data_size(void)
{
    return sizeof(s_simulation_debug_globals_state_data);
}

long c_simulation_debug_globals_entity_definition::creation_data_size(void)
{
    return 0;
}

long c_simulation_debug_globals_entity_definition::update_flag_count(void)
{
    return k_simulation_debug_globals_update_flag_count;
}

t_simulation_entity_update_mask c_simulation_debug_globals_entity_definition::initial_update_mask(void)
{
    t_simulation_entity_update_mask update_mask;
    update_mask.set_range(_simulation_debug_globals_update_host_framerate_bit, k_simulation_debug_globals_update_flag_count - 1, true);
    return update_mask;
}

bool c_simulation_debug_globals_entity_definition::entity_replication_required_for_view_activation(s_simulation_entity const * entity)
{
    return true;
}

bool c_simulation_debug_globals_entity_definition::entity_type_is_gameworld_object(void)
{
    return false;
}

bool c_simulation_debug_globals_entity_definition::gameworld_attachment_valid(long simulation_object_glue_index)
{
    bool valid = false;
    long current_simulation_object_glue_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(91, simulation_object_glue_index != NONE);
    current_simulation_object_glue_index = simulation_debug_globals_get_simulation_object_glue_index();
    if (current_simulation_object_glue_index != simulation_object_glue_index)
    {
        generate_event(_event_warning, "networking:simulation: debug-globals object_glue mismatch during attachment verification (object_glues 0x%8X 0x%8X", current_simulation_object_glue_index, simulation_object_glue_index);
    }
    else
    {
        valid = true;
    }
    return valid;
}

bool c_simulation_debug_globals_entity_definition::entity_can_be_created(s_simulation_entity const * entity, s_simulation_view_telemetry_data const * telemetry_data)
{
    return true;
}

void c_simulation_debug_globals_entity_definition::write_creation_description_to_string(s_simulation_entity const * entity, s_simulation_view_telemetry_data const * telemetry_data, long buffer_size, char * buffer)
{
    float relevance = 0.0f;
    assert_tag_debug_untracked_jul_11_2011(123, buffer);
    simulation_calculate_entity_creation_priority(entity, telemetry_data, &relevance);
    csnzprintf(buffer, buffer_size, "debug globals creation: relevance=%5.3f", relevance);
}

void c_simulation_debug_globals_entity_definition::write_update_description_to_string(s_simulation_entity const * entity, s_entity_evaluate_update_inputs const * inputs, long buffer_size, char * buffer)
{
    float relevance = 0.0f;
    long update_period = 0;
    assert_tag_debug_untracked_jul_11_2011(141, entity);
    assert_tag_debug_untracked_jul_11_2011(142, entity->state_data_size==state_data_size());
    assert_tag_debug_untracked_jul_11_2011(143, buffer);
    simulation_calculate_entity_update_priority(entity, inputs, &relevance, &update_period);
    csnzprintf(buffer, buffer_size, "debug globals update:relevance=%5.3f: period=%d", relevance, update_period);
}

void c_simulation_debug_globals_entity_definition::prepare_creation_data_for_gameworld(long creation_data_size, void * creation_data)
{
}

void c_simulation_debug_globals_entity_definition::prepare_state_data_for_gameworld(t_simulation_entity_update_mask update_mask, long state_data_size, void * state_data)
{
}

void c_simulation_debug_globals_entity_definition::entity_creation_encode(long creation_data_size, void const * creation_data, s_simulation_view_telemetry_data const * telemetry_data, c_bitstream * packet, bool unknown_bool)
{
    assert_tag_debug_untracked_jul_11_2011(177, creation_data_size==0);
}

bool c_simulation_debug_globals_entity_definition::entity_creation_decode(long creation_data_size, void * creation_data, c_bitstream * packet, bool unknown_bool)
{
    assert_tag_debug_untracked_jul_11_2011(188, creation_data_size==0);
    return true;
}

bool c_simulation_debug_globals_entity_definition::entity_update_encode(s_entity_update_encode_data * encode_data)
{
    s_simulation_debug_globals_state_data const * debug_globals_state = static_cast<s_simulation_debug_globals_state_data const *>(encode_data->state_data);
    bool success = false;
    c_bitstream * packet = encode_data->bitstream;
    c_entity_update_encode_helper encode_helper;
    assert_tag_debug_untracked_jul_11_2011(202, !encode_data->update_mask.is_clear());
    assert_tag_debug_untracked_jul_11_2011(203, encode_data->state_data_size==sizeof(struct s_simulation_debug_globals_state_data));
    assert_tag_debug_untracked_jul_11_2011(204, encode_data->state_data);
    assert_tag_debug_untracked_jul_11_2011(205, encode_data->update_mask_written);
    assert_tag_debug_untracked_jul_11_2011(206, !encode_data->update_mask_written->test_range(0, k_simulation_debug_globals_update_flag_count-1));
    packet->push_structure("debug-globals-update", NONE, 0);
    if (encode_helper.start_encoding_update_simpler(packet, encode_data->m_unknown_28, 0, 0, k_simulation_debug_globals_update_flag_count, encode_data->update_mask, _simulation_debug_globals_update_player_network_metrics_bit))
    {
        if (encode_helper.start_component(_simulation_debug_globals_update_host_framerate_bit, "host-framerate"))
        {
            packet->write_integer("host-framerate", debug_globals_state->host_framerate_quality, k_network_rough_quality_bits);
        }
        encode_helper.finish_component();
        for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
        {
            long component_index = _simulation_debug_globals_update_player_basic_scoreboard_metrics_bit + absolute_player_index;
            if (encode_helper.start_component(component_index, "player_network_quality"))
            {
                packet->write_quantized_real("network_quality", debug_globals_state->player_basic_scoreboard_metrics->network_quality, 0.0f, 1.0f, 4, false, true);
            }
            encode_helper.finish_component();
        }
        for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
        {
            long component_index = _simulation_debug_globals_update_player_network_metrics_bit + absolute_player_index;
            s_simulation_player_network_metrics const * player_network_metrics = &debug_globals_state->player_network_metrics[absolute_player_index];
            if (encode_helper.start_component(component_index, "player_network_metrics"))
            {
                packet->write_bool("is-host", player_network_metrics->is_host);
                if (player_network_metrics->is_host)
                {
                    packet->write_integer("host-transmission-rate", player_network_metrics->host_transmission_rate, 5);
                    packet->write_integer("host-transmission-kbps", player_network_metrics->host_transmission_kbps, 11);
                }
                packet->write_integer("client-rtt-msec", player_network_metrics->client_rtt_msec, 12);
                packet->write_integer("client_rtt_deviation_msec", player_network_metrics->client_rtt_deviation_msec, 10);
                packet->write_integer("client-packet-rate", player_network_metrics->client_packet_rate, 5);
                packet->write_integer("client-bandwidth-kbps", player_network_metrics->client_bandwidth_kbps, 11);
                packet->write_integer("client-packet-loss", player_network_metrics->client_packet_loss, 7);
            }
            encode_helper.finish_component();
        }
        encode_helper.finish_encoding_update(encode_data->update_mask_written);
        success = true;
    }
    packet->pop_structure("debug-globals-update", NONE);
    return success;
}

bool c_simulation_debug_globals_entity_definition::entity_update_decode(s_entity_update_decode_data * decode_data)
{
    s_simulation_debug_globals_state_data * debug_globals_state = static_cast<s_simulation_debug_globals_state_data *>(decode_data->state_data);
    c_bitstream * packet = decode_data->bitstream;
    c_entity_update_decode_helper decode_helper;
    assert_tag_debug_untracked_jul_11_2011(284, decode_data->update_mask);
    assert_tag_debug_untracked_jul_11_2011(285, decode_data->state_data_size == sizeof(s_simulation_debug_globals_state_data));
    assert_tag_debug_untracked_jul_11_2011(286, decode_data->state_data);
    assert_tag_debug_untracked_jul_11_2011(287, packet);
    assert_tag_debug_untracked_jul_11_2011(288, !decode_data->update_mask->test_range(0, k_simulation_debug_globals_update_flag_count-1));
    packet->push_structure("debug-globals-update", NONE, 0);
    decode_helper.start_decoding_update_simpler(packet, 0, k_simulation_debug_globals_update_flag_count, _simulation_debug_globals_update_player_network_metrics_bit);
    if (decode_helper.read_component(_simulation_debug_globals_update_host_framerate_bit, "host-framerate"))
    {
        debug_globals_state->host_framerate_quality = static_cast<e_network_rough_quality>(packet->read_integer("host-framerate", k_network_rough_quality_bits));
    }
    for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
    {
        long component_index = _simulation_debug_globals_update_player_basic_scoreboard_metrics_bit + absolute_player_index;
        if (decode_helper.read_component(component_index, "player_network_quality"))
        {
            debug_globals_state->player_basic_scoreboard_metrics[absolute_player_index].network_quality = packet->read_quantized_real("network_quality", 0.0f, 1.0f, 4, false, true);
        }
    }
    for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
    {
        long component_index = _simulation_debug_globals_update_player_network_metrics_bit + absolute_player_index;
        s_simulation_player_network_metrics * player_network_metrics = &debug_globals_state->player_network_metrics[absolute_player_index];
        if (decode_helper.read_component(component_index, "player_network_metrics"))
        {
            memset(&debug_globals_state->player_network_metrics[absolute_player_index], 0, sizeof(debug_globals_state->player_network_metrics[absolute_player_index]));
            player_network_metrics->is_host = packet->read_bool("is-host");
            if (player_network_metrics->is_host)
            {
                player_network_metrics->host_transmission_rate = static_cast<unsigned short>(packet->read_integer("host-transmission-rate", 5));
                player_network_metrics->host_transmission_kbps = static_cast<unsigned short>(packet->read_integer("host-transmission-kbps", 11));
            }
            player_network_metrics->client_rtt_msec = static_cast<unsigned short>(packet->read_integer("client-rtt-msec", 12));
            player_network_metrics->client_rtt_deviation_msec = static_cast<unsigned short>(packet->read_integer("client_rtt_deviation_msec", 10));
            player_network_metrics->client_packet_rate = static_cast<unsigned short>(packet->read_integer("client-packet-rate", 5));
            player_network_metrics->client_bandwidth_kbps = static_cast<unsigned short>(packet->read_integer("client-bandwidth-kbps", 11));
            player_network_metrics->client_packet_loss = static_cast<unsigned short>(packet->read_integer("client-packet-loss", 7));
        }
    }
    decode_helper.finish_decoding_update(decode_data->update_mask);
    packet->pop_structure("debug-globals-update", NONE);
    return true;
}

bool c_simulation_debug_globals_entity_definition::entity_state_lossy_compare(void * state_a, void * state_b, long size)
{
    return true;
}

bool c_simulation_debug_globals_entity_definition::entity_creation_lossy_compare(void * creation_a, void * creation_b, long size)
{
    return true;
}

void c_simulation_debug_globals_entity_definition::build_creation_data(long simulation_object_glue_index, long creation_data_size, void * creation_data)
{
    assert_tag_debug_untracked_jul_11_2011(377, creation_data_size==0);
}

bool c_simulation_debug_globals_entity_definition::build_baseline_state_data(long creation_data_size, void const * creation_data, long baseline_state_data_size, void * baseline_state_data)
{
    s_simulation_debug_globals_state_data * state_data = static_cast<s_simulation_debug_globals_state_data *>(baseline_state_data);
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(409, creation_data_size == c_simulation_debug_globals_entity_definition::creation_data_size());
    assert_tag_debug_untracked_jul_11_2011(410, baseline_state_data_size == c_simulation_debug_globals_entity_definition::state_data_size());
    assert_tag_debug_untracked_jul_11_2011(411, baseline_state_data);
    memset(state_data, 0, sizeof(*state_data));
    success = true;
    return success;
}

bool c_simulation_debug_globals_entity_definition::build_updated_state_data(s_simulation_entity const * entity, t_simulation_entity_update_mask * update_mask, long update_state_data_size, void * update_state_data)
{
    s_simulation_debug_globals_state_data * state_data = static_cast<s_simulation_debug_globals_state_data *>(update_state_data);
    t_simulation_entity_update_mask update_mask_written;
    assert_tag_debug_untracked_jul_11_2011(432, entity);
    assert_tag_debug_untracked_jul_11_2011(433, update_mask);
    assert_tag_debug_untracked_jul_11_2011(434, update_state_data_size == state_data_size());
    assert_tag_debug_untracked_jul_11_2011(435, update_state_data);
    if (update_mask->test(_simulation_debug_globals_update_host_framerate_bit))
    {
        s_network_game_quality game_quality;
        simulation_debug_globals_get_game_network_quality(&game_quality);
        if (game_quality.local_framerate != state_data->host_framerate_quality)
        {
            state_data->host_framerate_quality = game_quality.local_framerate;
            update_mask_written.set(_simulation_debug_globals_update_host_framerate_bit, true);
        }
    }
    for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
    {
        long component_index = _simulation_debug_globals_update_player_basic_scoreboard_metrics_bit + absolute_player_index;
        if (update_mask->test(component_index))
        {
            if (memcmp(&state_data->player_basic_scoreboard_metrics[absolute_player_index], simulation_debug_globals_get_player_basic_scoreboard_metrics(absolute_player_index), sizeof(s_simulation_player_basic_scoreboard_metrics)) != 0)
            {
                state_data->player_basic_scoreboard_metrics[absolute_player_index] = *simulation_debug_globals_get_player_basic_scoreboard_metrics(absolute_player_index);
                state_data->player_basic_scoreboard_metrics[absolute_player_index].network_quality = real_pin(state_data->player_basic_scoreboard_metrics[absolute_player_index].network_quality, 0.0f, 1.0f);
                update_mask_written.set(component_index, true);
            }
        }
    }
    for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
    {
        long component_index = _simulation_debug_globals_update_player_network_metrics_bit + absolute_player_index;
        if (update_mask->test(component_index))
        {
            if (memcmp(&state_data->player_network_metrics[absolute_player_index], simulation_debug_globals_get_player_network_metrics(absolute_player_index), sizeof(s_simulation_player_network_metrics)) != 0)
            {
                s_simulation_player_network_metrics * player_network_metrics = &state_data->player_network_metrics[absolute_player_index];
                *player_network_metrics = *simulation_debug_globals_get_player_network_metrics(absolute_player_index);
                sanitize_player_network_metrics_for_encoding(player_network_metrics);
                update_mask_written.set(component_index, true);
            }
        }
    }
    *update_mask = update_mask_written;
    return true;
}

void sanitize_player_network_metrics_for_encoding(s_simulation_player_network_metrics * network_metrics)
{
    network_metrics->host_transmission_rate = PIN(network_metrics->host_transmission_rate, 0, 31);
    network_metrics->host_transmission_kbps = PIN(network_metrics->host_transmission_kbps, 0, 2047);
    network_metrics->client_rtt_msec = PIN(network_metrics->client_rtt_msec, 0, 4095);
    network_metrics->client_rtt_deviation_msec = PIN(network_metrics->client_rtt_deviation_msec, 0, 1023);
    network_metrics->client_packet_rate = PIN(network_metrics->client_packet_rate, 0, 31);
    network_metrics->client_bandwidth_kbps = PIN(network_metrics->client_bandwidth_kbps, 0, 2047);
    network_metrics->client_packet_loss = PIN(network_metrics->client_packet_loss, 0, 100);
}

void c_simulation_debug_globals_entity_definition::rotate_entity_indices(s_simulation_entity const * entity)
{
}

bool c_simulation_debug_globals_entity_definition::create_game_entity(long simulation_object_glue_index, long creation_data_size, void const * creation_data, t_simulation_entity_update_mask initial_update_mask, long initial_state_data_size, void const * initial_state_data)
{
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(524, simulation_object_glue_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(525, simulation_object_glue_get_object_index(simulation_object_glue_index) == NONE);
    simulation_debug_globals_set_simulation_object_glue_index(simulation_object_glue_index);
    assert_tag_debug_untracked_jul_11_2011(530, creation_data_size==0);
    if (!initial_update_mask.is_clear())
    {
        success = update_game_entity(simulation_object_glue_index, initial_update_mask, initial_state_data_size, initial_state_data);
    }
    return success;
}

bool c_simulation_debug_globals_entity_definition::update_game_entity(long simulation_object_glue_index, t_simulation_entity_update_mask update_mask, long update_state_data_size, void const * update_state_data)
{
    s_simulation_debug_globals_state_data const * state_data = static_cast<s_simulation_debug_globals_state_data const *>(update_state_data);
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(551, update_state_data);
    assert_tag_debug_untracked_jul_11_2011(552, simulation_object_glue_index != NONE);
    if (update_mask.test(_simulation_debug_globals_update_host_framerate_bit))
    {
        simulation_debug_globals_set_host_framerate_quality(state_data->host_framerate_quality);
    }
    for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
    {
        if (update_mask.test(_simulation_debug_globals_update_player_basic_scoreboard_metrics_bit + absolute_player_index))
        {
            simulation_debug_globals_set_player_basic_scoreboard_metrics(absolute_player_index, &state_data->player_basic_scoreboard_metrics[absolute_player_index]);
        }
    }
    for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
    {
        if (update_mask.test(_simulation_debug_globals_update_player_network_metrics_bit + absolute_player_index))
        {
            simulation_debug_globals_set_player_network_metrics(absolute_player_index, &state_data->player_network_metrics[absolute_player_index]);
        }
    }
    success = true;
    return success;
}

bool c_simulation_debug_globals_entity_definition::delete_game_entity(long simulation_object_glue_index)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(593, simulation_object_glue_index != NONE);
    if (!gameworld_attachment_valid(simulation_object_glue_index))
    {
        generate_event(_event_warning, "networking:simulation:debug-globals: deleting globals which is not attached to world (object_glue 0x%08X)", simulation_object_glue_index);
    }
    else
    {
        simulation_debug_globals_set_simulation_object_glue_index(NONE);
        success = true;
    }
    return success;
}

bool c_simulation_debug_globals_entity_definition::promote_game_entity_to_authority(long simulation_object_glue_index)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(615, simulation_object_glue_index != NONE);
    if (!gameworld_attachment_valid(simulation_object_glue_index))
    {
        generate_event(_event_warning, "networking:simulation:game:debug-globals: can't promote to authority (object_glue 0x%8X)", simulation_object_glue_index);
    }
    else
    {
        simulation_debug_globals_set_simulation_object_glue_index(simulation_object_glue_index);
        success = true;
    }
    return success;
}

/* ---------- private code */
