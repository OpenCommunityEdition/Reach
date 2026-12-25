/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_chunked.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void network_session_parameters_chunked_update_encode(c_bitstream * bitstream, void const * update, long update_size)
{
    s_network_session_parameter_chunked_update_chunk const * update_chunk = static_cast<s_network_session_parameter_chunked_update_chunk const *>(update);

    bitstream->push_structure("chunked-update", NONE, 0);
    bitstream->write_integer("index", update_chunk->index, k_network_session_parameter_chunked_update_chunk_count_bits);
    bitstream->write_bool("payload_is_full_size", update_chunk->full_payload);
    if (!update_chunk->full_payload)
    {
        bitstream->write_integer("partial_payload_size", update_chunk->payload_size, k_network_session_parameter_chunked_update_payload_size_bits);
    }

    long payload_size_in_bits = 0;
    if (update_chunk->full_payload)
    {
        payload_size_in_bits = sizeof(update_chunk->payload) * 8;
    }
    else
    {
        payload_size_in_bits = update_chunk->payload_size * 8;
    }
    bitstream->write_raw_data("payload", update_chunk->payload, payload_size_in_bits);

    if (update_chunk->index == 0)
    {
        bitstream->write_integer("count", update_chunk->count, k_network_session_parameter_chunked_update_chunk_count_bits);
        bitstream->write_integer("encoded-size", update_chunk->encoded_size, k_network_session_parameter_chunked_update_encoded_size_bits);
        bitstream->write_integer("encoded-checksum", update_chunk->encoded_checksum, k_network_session_parameter_chunked_update_encoded_checksum_bits);
    }
    bitstream->pop_structure("chunked-update", NONE);
}

bool network_session_parameters_chunked_update_decode(c_bitstream * bitstream, void * update, long update_size)
{
    bool success = true;
    s_network_session_parameter_chunked_update_chunk * update_chunk = static_cast<s_network_session_parameter_chunked_update_chunk *>(update);

    bitstream->push_structure("chunked-update", NONE, 0);
    update_chunk->index = bitstream->read_integer("index", k_network_session_parameter_chunked_update_chunk_count_bits);
    update_chunk->full_payload = bitstream->read_bool("payload_is_full_size");
    if (!update_chunk->full_payload)
    {
        update_chunk->payload_size = bitstream->read_integer("partial_payload_size", k_network_session_parameter_chunked_update_payload_size_bits);
    }

    long payload_size_in_bits = 0;
    if (update_chunk->full_payload)
    {
        payload_size_in_bits = sizeof(update_chunk->payload) * 8;
    }
    else
    {
        payload_size_in_bits = update_chunk->payload_size * 8;
    }
    bitstream->read_raw_data("payload", update_chunk->payload, payload_size_in_bits);

    if (update_chunk->index == 0)
    {
        update_chunk->count = bitstream->read_integer("count", k_network_session_parameter_chunked_update_chunk_count_bits);
        update_chunk->encoded_size = bitstream->read_integer("encoded-size", k_network_session_parameter_chunked_update_encoded_size_bits);
        update_chunk->encoded_checksum = bitstream->read_integer("encoded-checksum", k_network_session_parameter_chunked_update_encoded_checksum_bits);
    }

    success = success && update_chunk->index >= 0;
    if (update_chunk->index == 0)
    {
        success = success && update_chunk->count > 0;
        success = success && update_chunk->encoded_size > 0;
    }
    success = success && !bitstream->error_occurred();
    bitstream->pop_structure("chunked-update", 0);

    return success;
}

void network_session_parameters_chunked_change_request_encode(c_bitstream * bitstream, void const * change_request, long change_request_size)
{
    bitstream->push_structure("chunked-request", NONE, 0);
    network_session_parameters_chunked_update_encode(bitstream, change_request, change_request_size);
    bitstream->pop_structure("chunked-request", NONE);
}

bool network_session_parameters_chunked_change_request_decode(c_bitstream * bitstream, void * change_request, long change_request_size)
{
    bool success = true;

    bitstream->push_structure("chunked-request", NONE, 0);
    success = network_session_parameters_chunked_update_decode(bitstream, change_request, change_request_size);
    bitstream->pop_structure("chunked-request", NONE);

    return success;
}

/* ---------- private code */
