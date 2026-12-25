#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_map_variant_blf.cpp"

/* ---------- headers */

#include "omaha\scenario\scenario_map_variant_blf.h"

#include <stddef.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool s_blffile_map_variant::copy_to_and_validate(c_map_variant * map_variant, bool * out_valid) const
{
    return extract_map_variant_from_blf_buffer(reinterpret_cast<char const *>(this), sizeof(*this), map_variant, out_valid);
}

bool s_blffile_hopper_map_variant::copy_to_and_validate(c_map_variant * map_variant, bool * out_valid) const
{
    return extract_map_variant_from_blf_buffer(reinterpret_cast<char const *>(this), sizeof(*this), map_variant, out_valid);
}

void s_blffile_hopper_map_variant::serialize(unsigned char * buffer, long * buffer_size) const
{
    long buffer_maximum_bytes = *buffer_size;
    long offset = 0;

    assert_tag_debug_untracked_jul_11_2011(65, buffer_maximum_bytes >= sizeof(*this));

    memcpy(buffer + offset, &start_of_file, sizeof(start_of_file));
    offset += sizeof(start_of_file);

    long variant_size = buffer_maximum_bytes - offset;
    variant.serialize(buffer + offset, &variant_size);
    offset += variant_size;

    memcpy(buffer + offset, &end_of_file, sizeof(end_of_file));
    s_blf_chunk_end_of_file * eof = reinterpret_cast<s_blf_chunk_end_of_file *>(buffer + offset);
    eof->authentication_data_size = offset;
    offset += sizeof(end_of_file);

    *buffer_size = offset;
}

bool s_blffile_hopper_map_variant::deserialize(unsigned char const * buffer, long buffer_size)
{
    bool success = true;

    if (buffer_size > sizeof(*this))
    {
        generate_event(_event_error, "map_variant: cannot deserialize a map variant from a buffer this large, we can't hold it.");
        success = false;
    }
    else
    {
        bool byte_swapped = false;
        if (network_blf_verify_start_of_file(reinterpret_cast<char const *>(buffer), buffer_size, &byte_swapped, NULL))
        {
            long chunk_size = 0;
            char const * chunk_data = NULL;

            if (success)
            {
                if (network_blf_find_chunk(reinterpret_cast<char const *>(buffer), buffer_size, byte_swapped, '_blf', 1, &chunk_size, &chunk_data, NULL, NULL, NULL))
                {
                    assert_tag_debug_untracked_jul_11_2011(127, chunk_size==sizeof(start_of_file));
                    memcpy(&start_of_file, chunk_data - sizeof(s_blf_header), sizeof(start_of_file));
                }
                else
                {
                    generate_event(_event_error, "map_variant: Failed to deserialize map variant on start of file chunk.");
                    success = false;
                }
            }

            if (success)
            {
                if (network_blf_find_chunk(reinterpret_cast<char const *>(buffer), buffer_size, byte_swapped, 'mvar', 31, &chunk_size, &chunk_data, NULL, NULL, NULL))
                {
                    variant.deserialize(reinterpret_cast<unsigned char const *>(chunk_data - sizeof(s_blf_header)), chunk_size);
                }
                else
                {
                    generate_event(_event_error, "map_variant: Failed to deserialize map variant on variant chunk.");
                    success = false;
                }
            }

            if (success)
            {
                if (network_blf_find_chunk(reinterpret_cast<char const *>(buffer), buffer_size, byte_swapped, '_eof', 1, &chunk_size, &chunk_data, NULL, NULL, NULL))
                {
                    assert_tag_debug_untracked_jul_11_2011(200, chunk_size==sizeof(end_of_file));
                    memcpy(&end_of_file, chunk_data - sizeof(s_blf_header), sizeof(end_of_file));
                }
                else
                {
                    generate_event(_event_error, "map_variant: Failed to deserialize map variant on eof chunk.");
                    success = false;
                }
            }
        }
        else
        {
            generate_event(_event_error, "map_variant: Failed to deserialize map variant on verifying start of file.");
            success = false;
        }
    }

    return success;
}

void s_blf_chunk_map_variant::serialize(unsigned char * buffer, long * buffer_size) const
{
    long buffer_maximum_bytes = *buffer_size;
    long copied_bytes = 0;
    s_blf_header blf_header = header;

    assert_tag_debug_untracked_jul_11_2011(230, buffer_maximum_bytes >= sizeof(*this));

    blf_header.chunk_size = encoded_size + offsetof(s_blf_chunk_map_variant, bitstream_encoded_map_variant);

    memcpy(buffer + copied_bytes, &blf_header, sizeof(blf_header));
    copied_bytes += sizeof(blf_header);

    memcpy(buffer + copied_bytes, &hash, sizeof(hash));
    copied_bytes += sizeof(hash);

    memcpy(buffer + copied_bytes, &encoded_size, sizeof(encoded_size));
    copied_bytes += sizeof(encoded_size);

    assert_tag_debug_untracked_jul_11_2011(245, encoded_size <= sizeof(bitstream_encoded_map_variant));
    assert_tag_debug_untracked_jul_11_2011(246, encoded_size <= buffer_maximum_bytes-copied_bytes);

    memcpy(buffer + copied_bytes, bitstream_encoded_map_variant, encoded_size);
    copied_bytes += encoded_size;

    *buffer_size = copied_bytes;
}

void s_blf_chunk_map_variant::deserialize(unsigned char const * buffer, long buffer_size)
{
    if (buffer_size > sizeof(*this))
    {
        generate_event(_event_error, "map_variant: cannot deserialize a map variant CHUNK from a buffer this large, we can't hold it.");
    }
    else
    {
        long copied_bytes = 0;

        memcpy(&header, buffer + copied_bytes, sizeof(header));
        copied_bytes += sizeof(header);

        memcpy(&hash, buffer + copied_bytes, sizeof(hash));
        copied_bytes += sizeof(hash);

        memcpy(&encoded_size, buffer + copied_bytes, sizeof(encoded_size));
        copied_bytes += sizeof(encoded_size);

        memset(bitstream_encoded_map_variant, 0, sizeof(*bitstream_encoded_map_variant));
        if (encoded_size <= sizeof(bitstream_encoded_map_variant))
        {
            memcpy(bitstream_encoded_map_variant, buffer + copied_bytes, encoded_size);
        }

        header.setup('mvar', sizeof(*this), 31, 1);
    }
}

void s_blf_chunk_map_variant::encode_from(c_map_variant const * variant)
{
    encoded_size = 0;
    memset(bitstream_encoded_map_variant, 0, sizeof(*bitstream_encoded_map_variant));

    c_bitstream bitstream(bitstream_encoded_map_variant, sizeof(bitstream_encoded_map_variant));
    bitstream.begin_writing(1);
    variant->encode(&bitstream);
    bitstream.finish_writing(NULL);
    encoded_size = bitstream.get_space_used_in_bytes();

    {
        c_map_variant decoded_variant;
        bitstream.begin_reading();
        decoded_variant.decode(&bitstream);
        bitstream.finish_reading();
        assert_tag_debug_untracked_jul_11_2011(309, !bitstream.error_occurred());
    }

    header.setup('mvar', sizeof(*this), 31, 1);

    unsigned char working_memory[0x58];
    bool hash_started = security_incremental_hash_begin(working_memory, sizeof(working_memory), true, NULL, 0);
    if (hash_started)
    {
        security_incremental_hash_update(working_memory, sizeof(working_memory), &encoded_size, sizeof(encoded_size));
        assert_tag_debug_untracked_jul_11_2011(329, encoded_size <= sizeof(bitstream_encoded_map_variant));
        security_incremental_hash_update(working_memory, sizeof(working_memory), bitstream_encoded_map_variant, encoded_size);
        security_incremental_hash_finish(working_memory, sizeof(working_memory), &hash);
    }
    else
    {
        memset(&hash, 0, sizeof(hash));
    }
}

bool s_blf_chunk_map_variant::decode_to(c_map_variant * variant) const
{
    bool success = false;

    unsigned char working_memory[0x58];
    bool hash_started = security_incremental_hash_begin(working_memory, sizeof(working_memory), true, NULL, 0);
    if (hash_started && encoded_size <= sizeof(bitstream_encoded_map_variant))
    {
        s_network_http_request_hash computed_hash;
        security_incremental_hash_update(working_memory, sizeof(working_memory), &encoded_size, sizeof(encoded_size));
        security_incremental_hash_update(working_memory, sizeof(working_memory), bitstream_encoded_map_variant, encoded_size);
        security_incremental_hash_finish(working_memory, sizeof(working_memory), &computed_hash);

        bool hash_match = security_hash_compare(&hash, &computed_hash);
        if (!g_require_secure_variants && !hash_match)
        {
            generate_event(_event_error, "map_variant: map variant's signature doesn't match.  inspection_enabled: allowing map variant to be used anyway.");
            hash_match = true;
        }

        if (hash_match)
        {
            c_bitstream bitstream(const_cast<unsigned char *>(bitstream_encoded_map_variant), sizeof(bitstream_encoded_map_variant));
            bitstream.begin_reading();
            success = variant->decode(&bitstream);
            bitstream.finish_reading();
        }
    }

    return success;
}

bool extract_map_variant_from_blf_buffer(char const * buffer, long buffer_size, c_map_variant * map_variant, bool * out_valid)
{
    bool success = false;
    char const * original_buffer = buffer;
    long chunk_size = 0;
    bool must_byte_swap;

    if (network_blf_verify_start_of_file(buffer, buffer_size, &must_byte_swap, &chunk_size))
    {
        char const * chunk_data = NULL;
        bool eof_found = false;

        buffer += chunk_size;
        while (network_blf_read_for_known_chunk(buffer, buffer_size - (buffer - original_buffer), must_byte_swap, 'mvar', 31, &chunk_size, &chunk_data, NULL, NULL, &eof_found) && !eof_found)
        {
            if (chunk_data)
            {
                bool valid = false;
                s_blf_chunk_map_variant const * chunk = reinterpret_cast<s_blf_chunk_map_variant const *>(chunk_data - sizeof(s_blf_header));
                c_map_variant decoded_variant;

                valid = chunk->decode_to(&decoded_variant);
                if (valid)
                {
                    map_variant->rebuild_from(&decoded_variant);
                }
                else
                {
                    map_variant->create_default(decoded_variant.get_map_id());
                }

                if (out_valid)
                {
                    *out_valid = valid;
                }

                success = valid;
                break;
            }

            buffer += chunk_size;
        }
    }

    return success;
}

/* ---------- private code */
