#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\data_packets.cpp"

/* ---------- headers */

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\memory\data_encoding.h"
#include "omaha\memory\data_packets.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void _data_packet_verify(data_packet_definition * packet_definition, short * byte_count_reference, data_packet_field * first_field, short * field_count_reference);
static void _data_packet_encode(data_packet_definition * packet_definition, data_encoding_state * encode_state, short version, void * original_buffer, short * byte_count_reference, data_packet_field * first_field, short * field_count_reference);
static void _data_packet_decode(data_packet_definition * packet_definition, data_encoding_state * decode_state, short version, void * original_buffer, short * byte_count_reference, data_packet_field * first_field, short * field_count_reference);

/* ---------- globals */

/* ---------- public code */

void data_packet_verify(data_packet_definition * packet_definition)
{
    assert_tag_debug_untracked_jul_11_2011(29, packet_definition);
    assert_tag_debug_untracked_jul_11_2011(30, packet_definition->size>=0);
    assert_tag_debug_untracked_jul_11_2011(31, packet_definition->version>=0);
    assert_tag_debug_untracked_jul_11_2011(32, packet_definition->name && packet_definition->fields);

    if (!packet_definition->initialized_flag)
    {
        short byte_count;
        short field_count;

        _data_packet_verify(packet_definition, &byte_count, packet_definition->fields, &field_count);

        vassert_tag_debug_untracked_jul_11_2011(
            40,
            byte_count == packet_definition->size,
            c_string_builder(
                "packet '%s' fields added up to #%d bytes but should have been #%d bytes.",
                packet_definition->name,
                byte_count,
                packet_definition->size));

        packet_definition->initialized_flag = true;
    }
}

unsigned char data_packet_encode(data_packet_definition * packet_definition, short version, void * packet, void * buffer, short * buffer_size, short maximum_buffer_size)
{
    data_encoding_state encode_state;

    assert_tag_debug_untracked_jul_11_2011(58, packet_definition);
    assert_tag_debug_untracked_jul_11_2011(59, buffer && buffer_size);
    assert_tag_debug_untracked_jul_11_2011(60, maximum_buffer_size>=0);

    data_packet_verify(packet_definition);

    data_encode_new(&encode_state, buffer, maximum_buffer_size);

    if (version == NONE)
    {
        version = packet_definition->version;
    }

    if (packet_definition->version > 0)
    {
        unsigned char version_byte = static_cast<unsigned char>(version);

        data_encode_memory(&encode_state, &version_byte, 1, 1);
    }

    _data_packet_encode(packet_definition, &encode_state, version, packet, NULL, packet_definition->fields, NULL);

    *buffer_size = static_cast<short>(encode_state.offset);

    return !encode_state.overflow_flag;
}

unsigned char data_packet_decode(data_packet_definition * packet_definition, void * encoded_packet, short encoded_packet_size, void * decoded_packet, short * version_reference, short * actual_encoded_packet_size_reference)
{
    data_encoding_state decode_state;
    short version;
    unsigned char success = false;

    assert_tag_debug_untracked_jul_11_2011(92, encoded_packet);
    assert_tag_debug_untracked_jul_11_2011(93, decoded_packet);
    assert_tag_debug_untracked_jul_11_2011(94, encoded_packet_size>=0);

    data_packet_verify(packet_definition);

    data_decode_new(&decode_state, encoded_packet, encoded_packet_size);

    version = packet_definition->version == 0 ? 0 : data_decode_byte(&decode_state);

    if (version <= packet_definition->version)
    {
        _data_packet_decode(packet_definition, &decode_state, version, decoded_packet, NULL, packet_definition->fields, NULL);

        if (decode_state.overflow_flag == 0)
        {
            success = true;
        }
    }

    if (version_reference != NULL)
    {
        *version_reference = version;
    }

    if (actual_encoded_packet_size_reference != NULL)
    {
        *actual_encoded_packet_size_reference = static_cast<short>(decode_state.offset);
    }

    return success;
}

/* ---------- private code */

static void _data_packet_verify(data_packet_definition * packet_definition, short * byte_count_reference, data_packet_field * first_field, short * field_count_reference)
{
    data_packet_field * field = first_field;
    short byte_count = 0;

    while (field->type != __pack_end)
    {
        short size = 0;

        vassert_tag_debug_untracked_jul_11_2011(
            139,
            field->type >= 0 && field->type < NUMBER_OF_PACKET_FIELD_TYPES,
            c_string_builder(
                "unknown field type in packet '%s' (probably missing '__pack_pack_end')",
                packet_definition->name));

        vassert_tag_debug_untracked_jul_11_2011(
            141,
            field->count > 0,
            c_string_builder(
                "field has negative or zero count in packet '%s'",
                packet_definition->name));

        if (packet_definition->version >= field->first_version &&
            (packet_definition->version <= field->last_version || field->last_version == 0))
        {
            switch (field->type)
            {
            case __pack_pad:
            case __pack_char:
                size = field->count;
                break;

            case __pack_short:
                size = sizeof(short) * field->count;
                break;

            case __pack_long:
                size = sizeof(long) * field->count;
                break;

            case __pack_int64:
                size = sizeof(__int64) * field->count;
                break;

            case __pack_string:
                size = field->count;
                break;

            case __pack_data:
                size = field->count + sizeof(short);
                break;

            case __pack_fixed_data:
                size = field->count;
                break;

            case __pack_array:
            {
                short packet_byte_count;
                short field_count;

                _data_packet_verify(packet_definition, &packet_byte_count, field + 1, &field_count);

                size = packet_byte_count * field->count + sizeof(short);
                field += field_count;
            }
            break;

            case __pack_end:
                size = 0;
                break;

            default:
                halt_tag_debug_untracked_jul_11_2011(190, "halt()");
                break;
            }
        }

        field->size = size;
        byte_count += size;
        field++;
    }

    if (field_count_reference != NULL)
    {
        *field_count_reference = static_cast<short>(field - first_field + 1);
    }

    if (byte_count_reference != NULL)
    {
        *byte_count_reference = byte_count;
    }
}

static void _data_packet_encode(data_packet_definition * packet_definition, data_encoding_state * encode_state, short version, void * original_buffer, short * byte_count_reference, data_packet_field * first_field, short * field_count_reference)
{
    data_packet_field * field = first_field;
    void * buffer = original_buffer;

    while (field->type != __pack_end)
    {
        if (version >= field->first_version &&
            (version <= field->last_version || field->last_version == 0))
        {
            switch (field->type)
            {
            case __pack_pad:
                break;

            case __pack_char:
                data_encode_memory(encode_state, buffer, field->count, 1);
                break;

            case __pack_short:
                data_encode_memory(encode_state, buffer, field->count, _2byte);
                break;

            case __pack_long:
                data_encode_memory(encode_state, buffer, field->count, _4byte);
                break;

            case __pack_int64:
                data_encode_memory(encode_state, buffer, field->count, _8byte);
                break;

            case __pack_string:
                data_encode_string(encode_state, static_cast<char const *>(buffer), field->count);
                break;

            case __pack_data:
            {
                short * data_buffer = static_cast<short *>(buffer);
                short data_size = *data_buffer;
                data_buffer++;

                assert_tag_debug_untracked_jul_11_2011(252, data_size>=0 && data_size<=field->count);

                if (data_size < 0 || data_size > field->count)
                {
                    data_size = 0;
                }

                data_encode_integer(encode_state, data_size, field->count);
                data_encode_memory(encode_state, data_buffer, data_size, 1);
            }
            break;

            case __pack_fixed_data:
                data_encode_memory(encode_state, buffer, field->count, 1);
                break;

            case __pack_array:
            {
                short element_count = *static_cast<short *>(buffer);
                short element_index;
                short field_count;
                void * array_buffer = static_cast<short *>(buffer) + 1;

                _data_packet_verify(packet_definition, NULL, field + 1, &field_count);

                assert_tag_debug_untracked_jul_11_2011(280, element_count>=0 && element_count<=field->count);

                if (element_count < 0 || element_count > field->count)
                {
                    element_count = 0;
                }

                data_encode_integer(encode_state, element_count, field->count);

                for (element_index = 0; element_index < element_count; element_index++)
                {
                    short byte_count;

                    _data_packet_encode(packet_definition, encode_state, version, array_buffer, &byte_count, field + 1, NULL);

                    array_buffer = static_cast<char *>(array_buffer) + byte_count;
                }

                field += field_count;
            }
            break;

            default:
                halt_tag_debug_untracked_jul_11_2011(296, "halt()");
                break;
            }
        }
        else
        {
            switch (field->type)
            {
            case __pack_pad:
                break;

            case __pack_char:
            case __pack_short:
            case __pack_long:
            case __pack_int64:
            case __pack_fixed_data:
                data_encode_memory(encode_state, NULL, field->count, 1);
                break;

            case __pack_string:
            {
                unsigned char zero_byte = 0;

                data_encode_memory(encode_state, &zero_byte, 1, 1);
            }
            break;

            case __pack_data:
            case __pack_array:
                data_encode_integer(encode_state, 0, field->count);
                break;

            default:
                halt_tag_debug_untracked_jul_11_2011(323, "halt()");
                break;
            }
        }

        buffer = offset_pointer(buffer, field->size);
        field++;
    }

    if (field_count_reference != NULL)
    {
        *field_count_reference = static_cast<short>(field - first_field + 1);
    }

    if (byte_count_reference != NULL)
    {
        *byte_count_reference = static_cast<short>(static_cast<char *>(buffer) - static_cast<char *>(original_buffer));
    }
}

static void _data_packet_decode(data_packet_definition * packet_definition, data_encoding_state * decode_state, short version, void * original_buffer, short * byte_count_reference, data_packet_field * first_field, short * field_count_reference)
{
    data_packet_field * field = first_field;
    void * buffer = original_buffer;

    while (field->type != __pack_end)
    {
        if (version >= field->first_version &&
            (version <= field->last_version || field->last_version == 0))
        {
            switch (field->type)
            {
            case __pack_pad:
                break;

            case __pack_char:
            {
                void * result = data_decode_memory(decode_state, field->count, 1);

                if (result != NULL)
                {
                    memcpy(buffer, result, field->count);
                }
            }
            break;

            case __pack_short:
            {
                void * result = data_decode_memory(decode_state, field->count, _2byte);

                if (result != NULL)
                {
                    memcpy(buffer, result, sizeof(short) * field->count);
                }
            }
            break;

            case __pack_long:
            {
                void * result = data_decode_memory(decode_state, field->count, _4byte);

                if (result != NULL)
                {
                    memcpy(buffer, result, sizeof(long) * field->count);
                }
            }
            break;

            case __pack_int64:
            {
                void * result = data_decode_memory(decode_state, field->count, _8byte);

                if (result != NULL)
                {
                    memcpy(buffer, result, sizeof(__int64) * field->count);
                }
            }
            break;

            case __pack_string:
            {
                char * result = data_decode_string(decode_state, field->count);

                if (result != NULL)
                {
                    csstrnzcpy(static_cast<char *>(buffer), result, field->count);
                }
            }
            break;

            case __pack_data:
            {
                short * data_header = static_cast<short *>(buffer);
                short data_size = static_cast<short>(data_decode_integer(decode_state, field->count));

                *data_header = data_size;
                data_header++;

                void * result = data_decode_memory(decode_state, data_size, 1);

                if (result != NULL)
                {
                    memcpy(data_header, result, data_size);
                }
            }
            break;

            case __pack_fixed_data:
            {
                void * result = data_decode_memory(decode_state, field->count, 1);

                if (result != NULL)
                {
                    memcpy(buffer, result, field->count);
                }
            }
            break;

            case __pack_array:
            {
                short element_count = static_cast<short>(data_decode_integer(decode_state, field->count));
                short field_count;
                short element_bytes_decoded;
                short index;

                _data_packet_verify(packet_definition, NULL, field + 1, &field_count);

                if (element_count < 0 || element_count > field->count)
                {
                    element_count = 0;
                }

                *static_cast<short *>(buffer) = element_count;

                {
                    void * array_buffer = static_cast<short *>(buffer) + 1;

                    for (index = 0; index < element_count; index++)
                    {
                        _data_packet_decode(packet_definition, decode_state, version, array_buffer, &element_bytes_decoded, field + 1, NULL);

                        array_buffer = offset_pointer(array_buffer, element_bytes_decoded);
                    }
                }

                field += field_count;
            }
            break;

            default:
                break;
            }
        }
        else
        {
            memset(buffer, 0, field->size);
        }

        buffer = offset_pointer(buffer, field->size);
        field++;
    }

    if (field_count_reference != NULL)
    {
        *field_count_reference = static_cast<short>(field - first_field + 1);
    }

    if (byte_count_reference != NULL)
    {
        *byte_count_reference = static_cast<short>(static_cast<char *>(buffer) - static_cast<char *>(original_buffer));
    }
}
