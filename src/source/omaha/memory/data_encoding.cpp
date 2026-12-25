#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\data_encoding.cpp"

/* ---------- headers */

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\memory\data_encoding.h"

/* ---------- constants */

enum
{
    UNSIGNED_CHAR_MAX = 0xFF,
    UNSIGNED_SHORT_MAX = 0xFFFF,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void data_encode_new(data_encoding_state * state, void * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(22, buffer);
    assert_tag_debug_untracked_jul_11_2011(23, buffer_size>=0);

    memset(state, 0, sizeof(*state));
    state->buffer = buffer;
    state->buffer_size = buffer_size;
}

unsigned char data_encode_memory(data_encoding_state * state, void const * buffer, short count, long code)
{
    long size;

    assert_tag_debug_untracked_jul_11_2011(40, state && state->buffer && state->offset>=0 && state->offset<state->buffer_size);

    switch (code)
    {
    case _1byte: size = count * sizeof(char); break;
    case _2byte: size = count * sizeof(short); break;
    case _4byte: size = count * sizeof(long); break;
    case _8byte: size = count * sizeof(__int64); break;
    default: halt_tag_debug_untracked_jul_11_2011(48, "halt()"); break;
    }

    if (state->offset + size <= state->buffer_size && !state->overflow_flag)
    {
        void * destination_buffer = static_cast<char *>(state->buffer) + state->offset;

        if (buffer != NULL)
        {
            memcpy(destination_buffer, buffer, static_cast<size_t>(size));
        }
        else
        {
            memset(destination_buffer, 0, static_cast<size_t>(size));
        }

        if (code != _1byte)
        {
            // byte_swap_memory(destination_buffer, count, code);
        }

        state->offset += size;
    }
    else
    {
        state->overflow_flag = true;
    }

    return state->overflow_flag == 0;
}

unsigned char data_encode_integer(data_encoding_state * state, long value, long maximum_value)
{
    assert_tag_debug_untracked_jul_11_2011(85, maximum_value>0);

    if (maximum_value <= UNSIGNED_CHAR_MAX)
    {
        unsigned char temp = static_cast<unsigned char>(value);

        data_encode_memory(state, &temp, 1, _1byte);
    }
    else if (maximum_value <= UNSIGNED_SHORT_MAX)
    {
        short temp = static_cast<short>(value);

        data_encode_memory(state, &temp, 1, _2byte);
    }
    else
    {
        long temp = value;

        data_encode_memory(state, &temp, 1, _4byte);
    }

    return state->overflow_flag == 0;
}

unsigned char data_encode_structures(data_encoding_state * state, void const * source_structures, short structure_count, byte_swap_definition * bs_definition)
{
    short structures_size;

    assert_tag_debug_untracked_jul_11_2011(111, state && state->buffer && state->offset>=0 && state->offset<state->buffer_size);
    assert_tag_debug_untracked_jul_11_2011(112, source_structures);
    assert_tag_debug_untracked_jul_11_2011(113, bs_definition);

    structures_size = static_cast<short>(structure_count * bs_definition->size);
    if (structures_size > 0)
    {
        if (state->offset + structures_size <= state->buffer_size && !state->overflow_flag)
        {
            void * destination_structures = static_cast<char *>(state->buffer) + state->offset;

            memcpy(destination_structures, source_structures, static_cast<size_t>(structures_size));
            state->offset += structures_size;
        }
        else
        {
            state->overflow_flag = true;
        }
    }

    return state->overflow_flag == 0;
}

unsigned char data_encode_array(data_encoding_state * state, long element_count_size, void const * source_array, long element_count, byte_swap_definition * bs_definition)
{
    assert_tag_debug_untracked_jul_11_2011(142, state && state->buffer && state->offset>=0 && state->offset<state->buffer_size);
    assert_tag_debug_untracked_jul_11_2011(143, source_array);
    assert_tag_debug_untracked_jul_11_2011(144, bs_definition);
    assert_tag_debug_untracked_jul_11_2011(145, element_count>=0);

    switch (element_count_size)
    {
    case _1byte:
        {
            assert_tag_debug_untracked_jul_11_2011(151, element_count<=UNSIGNED_CHAR_MAX);
            unsigned char temp = static_cast<unsigned char>(element_count);
            data_encode_memory(state, &temp, 1, _1byte);
        }
        break;
    case _2byte:
        {
            assert_tag_debug_untracked_jul_11_2011(155, element_count<=UNSIGNED_SHORT_MAX);
            short temp = static_cast<short>(element_count);
            data_encode_memory(state, &temp, 1, _2byte);
        }
        break;
    case _4byte:
        {
            long temp = element_count;
            data_encode_memory(state, &temp, 1, _4byte);
        }
        break;
    case _8byte:
        {
            unsigned __int64 temp = static_cast<unsigned __int64>(element_count);
            data_encode_memory(state, &temp, 1, _8byte);
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(166, "halt()");
        break;
    }

    data_encode_structures(state, source_array, static_cast<short>(element_count), bs_definition);

    return state->overflow_flag == 0;
}

unsigned char data_encode_string(data_encoding_state * state, char const * source_string, short maximum_string_length)
{
    short string_length = static_cast<short>(csstrnlen(source_string, static_cast<size_t>(maximum_string_length - 1)));
    char * destination_string = static_cast<char *>(state->buffer) + state->offset;

    assert_tag_debug_untracked_jul_11_2011(183, state->offset+string_length+1<=state->buffer_size);

    if (state->offset + string_length + 1 <= state->buffer_size && !state->overflow_flag)
    {
        csstrnzcpy(destination_string, source_string, static_cast<size_t>(string_length + 1));
        state->offset += string_length + 1;
    }
    else
    {
        state->overflow_flag = true;
    }

    return state->overflow_flag == 0;
}

void data_decode_new(data_encoding_state * state, void * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(204, buffer);
    assert_tag_debug_untracked_jul_11_2011(205, buffer_size>=0);

    memset(state, 0, sizeof(*state));
    state->buffer = buffer;
    state->buffer_size = buffer_size;
}

void * data_decode_structures(data_encoding_state * state, short structure_count, byte_swap_definition * bs_definition)
{
    void * result = NULL;
    short structures_size;

    assert_tag_debug_untracked_jul_11_2011(222, state && state->buffer && state->offset>=0 && state->offset<=state->buffer_size);
    assert_tag_debug_untracked_jul_11_2011(223, structure_count>=0);
    assert_tag_debug_untracked_jul_11_2011(224, bs_definition);

    structures_size = static_cast<short>(structure_count * bs_definition->size);
    if (state->offset + structures_size <= state->buffer_size && !state->overflow_flag)
    {
        void * structures = static_cast<char *>(state->buffer) + state->offset;

        if (structures_size != 0)
        {
            state->offset += structures_size;
        }

        result = structures;
    }
    else
    {
        state->overflow_flag = true;
    }

    return result;
}

void * data_decode_memory(data_encoding_state * state, short count, long code)
{
    void * result = NULL;
    long size;

    assert_tag_debug_untracked_jul_11_2011(256, state && state->buffer && state->offset>=0 && state->offset<=state->buffer_size);
    assert_tag_debug_untracked_jul_11_2011(257, count>=0);

    switch (code)
    {
    case _1byte: size = count * sizeof(char); break;
    case _2byte: size = count * sizeof(short); break;
    case _4byte: size = count * sizeof(long); break;
    case _8byte: size = count * sizeof(__int64); break;
    default: halt_tag_debug_untracked_jul_11_2011(265, "halt()"); break;
    }

    if (state->offset + size <= state->buffer_size && !state->overflow_flag)
    {
        result = static_cast<char *>(state->buffer) + state->offset;

        if (code != _1byte)
        {
            // byte_swap_memory(result, count, code);
        }

        state->offset += size;
    }
    else
    {
        state->overflow_flag = true;
    }

    return result;
}

unsigned char data_decode_byte(data_encoding_state * state)
{
    unsigned char * byte_reference = static_cast<unsigned char *>(data_decode_memory(state, 1, _1byte));

    return byte_reference != NULL ? *byte_reference : 0;
}

short data_decode_short(data_encoding_state * state)
{
    short * short_reference = static_cast<short *>(data_decode_memory(state, 1, _2byte));

    return short_reference != NULL ? *short_reference : 0;
}

long data_decode_long(data_encoding_state * state)
{
    long * long_reference = static_cast<long *>(data_decode_memory(state, 1, _4byte));

    return long_reference != NULL ? *long_reference : 0;
}

unsigned __int64 data_decode_int64(data_encoding_state * state)
{
    unsigned __int64 * int64_reference = static_cast<unsigned __int64 *>(data_decode_memory(state, 1, _8byte));

    return int64_reference != NULL ? *int64_reference : 0;
}

long data_decode_integer(data_encoding_state * state, long maximum_value)
{
    long result;

    assert_tag_debug_untracked_jul_11_2011(326, maximum_value>0);

    if (maximum_value <= UNSIGNED_CHAR_MAX)
    {
        result = data_decode_byte(state);
    }
    else if (maximum_value <= UNSIGNED_SHORT_MAX)
    {
        result = data_decode_short(state);
    }
    else
    {
        result = data_decode_long(state);
    }

    return result;
}

void * data_decode_array(data_encoding_state * state, long element_count_size, long * element_count_reference, long maximum_element_count, byte_swap_definition * bs_definition)
{
    long element_count;
    void * result;

    assert_tag_debug_untracked_jul_11_2011(353, state && state->buffer && state->offset>=0 && state->offset<state->buffer_size);
    assert_tag_debug_untracked_jul_11_2011(354, element_count_reference);
    assert_tag_debug_untracked_jul_11_2011(355, maximum_element_count>0);
    assert_tag_debug_untracked_jul_11_2011(356, bs_definition);

    switch (element_count_size)
    {
    case _1byte:
        element_count = data_decode_byte(state);
        break;
    case _2byte:
        element_count = data_decode_short(state);
        break;
    case _4byte:
        element_count = data_decode_long(state);
        break;
    case _8byte:
        element_count = static_cast<long>(data_decode_int64(state));
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(375, "halt()");
        break;
    }

    if (!state->overflow_flag && element_count >= 0 && element_count <= maximum_element_count)
    {
        *element_count_reference = element_count;
        result = data_decode_structures(state, static_cast<short>(element_count), bs_definition);
    }
    else
    {
        result = NULL;
    }

    return result;
}

char * data_decode_string(data_encoding_state * state, short maximum_string_length)
{
    char * string = static_cast<char *>(state->buffer) + state->offset;
    char * result = NULL;
    short string_length;

    for (string_length = 0; ; string_length++)
    {
        if (state->offset + string_length >= state->buffer_size)
        {
            state->overflow_flag = true;
            break;
        }

        if (string[string_length] == 0)
        {
            state->offset += string_length + 1;
            result = string;
            break;
        }
    }

    return result;
}

/* ---------- private code */
