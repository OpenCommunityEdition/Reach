/* ---------- headers */

#include "omaha\memory\ascii_encoder.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\math\integer_math.h"

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\ascii_encoder.cpp"
#define SIZEOF_BITS(type) (sizeof(type) * 8)
#define MASK(count) (static_cast<unsigned long>((1ULL << (count)) - 1))
#include "core\corelib\cseries\cseries_macros.h"

static s_ascii_encoder_character_range const k_default_character_ranges[] =
{
    { 'a', 'z' },
    { 'A', 'Z' },
    { '0', '9' },
    { '_', '_' },
    { '~', '~' }
};
static s_ascii_encoder_dictionary const k_default_dictionary =
{
    k_default_character_ranges,
    NUMBEROF(k_default_character_ranges)
};

/* ---------- prototypes */

char build_ascii_char_from_value(unsigned char value, s_ascii_encoder_dictionary const * const dictionary);
unsigned char build_value_from_ascii_char(char alphanumeric_character, s_ascii_encoder_dictionary const * const dictionary);
long count_bits_of_entropy_dictionary_can_represent(s_ascii_encoder_dictionary const * const dictionary);

/* ---------- public code */

bool encode_byte_array_to_ascii_string(unsigned char const * const byte_array, long byte_array_size, char * const string, long maximum_string_length, s_ascii_encoder_dictionary const * const dictionary)
{
    bool done = false;
    bool valid = false;
    long length = byte_array_size * 8;
    long position = 0;
    long end_index = 0;
    long bits_of_entropy_per_character = 0;
    s_ascii_encoder_dictionary const * definition = dictionary;
    if (!definition)
        definition = &k_default_dictionary;
    bits_of_entropy_per_character = count_bits_of_entropy_dictionary_can_represent(definition);

    string[0] = '\0';
    if (calculate_required_string_length_for_byte_array(byte_array_size, dictionary) <= maximum_string_length - 1)
        valid = true;
    else
        valid = false;

    if (valid)
    {
        while (position < length && end_index < maximum_string_length)
        {
            long bits_remaining = length - position;
            unsigned char next_value = 0;
            long bits_in_next_value = 0;
            while (bits_in_next_value < bits_of_entropy_per_character && bits_remaining > 0)
            {
                unsigned char current = byte_array[position / 8];
                long bit_index = position & 7;
                long count = 8 - bit_index;
                long size = CEILING(count, bits_of_entropy_per_character - bits_in_next_value);
                unsigned char chunk = static_cast<unsigned char>((current & (MASK(size) << bit_index)) >> bit_index);
                next_value |= chunk << bits_in_next_value;
                bits_in_next_value += size;
                bits_remaining -= size;
                position += size;
            }
            assert_tag_debug_untracked_jul_11_2011(134, IN_RANGE_INCLUSIVE(bits_in_next_value, 1, bits_of_entropy_per_character));
            assert_tag_debug_untracked_jul_11_2011(135, IN_RANGE_INCLUSIVE(next_value, 0, MASK(bits_of_entropy_per_character)));
            string[end_index] = build_ascii_char_from_value(next_value, definition);
            end_index++;
        }
        if (end_index < maximum_string_length)
        {
            string[end_index] = '\0';
            done = true;
        }
    }
    if (done)
    {
        long const k_check_buffer_size = 128;
        if (byte_array_size < k_check_buffer_size)
        {
            unsigned char check_buffer[k_check_buffer_size];
            decode_byte_array_from_ascii_string(check_buffer, k_check_buffer_size, NULL, string, end_index, definition);
            if (memcmp(byte_array, check_buffer, byte_array_size) != 0)
                generate_event(_event_error, "memory: ascii encoder failed consistency check!");
        }
    }
    return done;
}

bool decode_byte_array_from_ascii_string(unsigned char * const byte_array, long maximum_byte_array_size, long * const out_byte_array_size, char const * const string, long maximum_string_length, s_ascii_encoder_dictionary const * const dictionary)
{
    bool success = false;
    bool error = false; // The encoded data was invalid.
    long string_length = csstrnlen(string, maximum_string_length);
    long string_index = 0;
    long new_index = 0;
    bool failed = false; // The output buffer ran out of space.
    long bits_of_entropy_per_character = 0;
    s_ascii_encoder_dictionary const * ptr = dictionary;
    if (!ptr)
        ptr = &k_default_dictionary;
    bits_of_entropy_per_character = count_bits_of_entropy_dictionary_can_represent(ptr);
    assert_tag_debug_untracked_jul_11_2011(202, bits_of_entropy_per_character>=1 && bits_of_entropy_per_character<=SIZEOF_BITS(char));

    memset(byte_array, 0, maximum_byte_array_size);
    while (!error && string_index < string_length && !failed)
    {
        char current_character = string[string_index];
        unsigned char current_value = build_value_from_ascii_char(current_character, ptr);
        if (!IN_RANGE_INCLUSIVE(current_value, 0, MASK(bits_of_entropy_per_character)))
            error = true;

        bool last_character = string_index == string_length - 1;
        long bit_index = 0;
        while (!error && bit_index < bits_of_entropy_per_character && !failed)
        {
            long byte_index = new_index / 8;
            if (byte_index < maximum_byte_array_size)
            {
                unsigned char current = byte_array[byte_index];
                long bit = new_index & 7;
                long remaining = 8 - bit;
                long bits_we_can_handle = CEILING(remaining, bits_of_entropy_per_character - bit_index);
                if (last_character)
                {
                    if (!IN_RANGE_INCLUSIVE(remaining, 1, bits_of_entropy_per_character))
                        error = true;
                    if (!IN_RANGE_INCLUSIVE(current_value, 0, MASK(remaining)))
                        error = true;
                    bits_we_can_handle = remaining;
                }

                unsigned char value_for_current_byte = static_cast<unsigned char>((current_value & (MASK(bits_we_can_handle) << bit_index)) >> bit_index);
                assert_tag_debug_untracked_jul_11_2011(276, IN_RANGE_INCLUSIVE(value_for_current_byte, 0, MASK(bits_we_can_handle)));
                current = static_cast<unsigned char>(current | (value_for_current_byte << bit));
                byte_array[byte_index] = current;
                bit_index += bits_we_can_handle;
                new_index += bits_we_can_handle;
                if (last_character && !error)
                {
                    success = true;
                    break;
                }
            }
            else
                failed = true;
        }
        string_index++;
    }
    if (out_byte_array_size)
    {
        long bytes_written = new_index / 8;
        *out_byte_array_size = bytes_written;
    }
    return success;
}

long calculate_required_string_length_for_byte_array(long byte_array_size, s_ascii_encoder_dictionary const * const dictionary)
{
    long required_string_length = 0;
    long bits_of_entropy_per_character = count_bits_of_entropy_dictionary_can_represent(dictionary);
    long total_bits = byte_array_size * 8;
    required_string_length = (total_bits + bits_of_entropy_per_character - 1) / bits_of_entropy_per_character;
    return required_string_length;
}

char build_ascii_char_from_value(unsigned char value, s_ascii_encoder_dictionary const * const dictionary)
{
    char symbol = '\0';
    long total_count = 0;
    bool found_char = false;
    for (long range_index = 0; range_index < dictionary->character_range_count; range_index++)
    {
        char first_char_of_range = dictionary->character_ranges[range_index].first_character;
        char last_char_of_range = dictionary->character_ranges[range_index].last_character;
        long range_size = last_char_of_range - first_char_of_range + 1;
        long base = total_count;
        long last_value_of_range = total_count + range_size - 1;
        assert_tag_debug_untracked_jul_11_2011(349, last_char_of_range>=first_char_of_range);
        if (IN_RANGE_INCLUSIVE(value, base, last_value_of_range))
        {
            long offset = value - base;
            symbol = static_cast<char>(first_char_of_range + offset);
            found_char = true;
            break;
        }
        total_count += range_size;
    }
    assert_tag_debug_untracked_jul_11_2011(363, found_char);
    vassert_tag_debug_untracked_jul_11_2011(364, symbol != '\0', "alphanumeric_character != '\\0'");
    return symbol;
}

unsigned char build_value_from_ascii_char(char alphanumeric_character, s_ascii_encoder_dictionary const * const dictionary)
{
    unsigned char value = 0;
    long total = 0;
    bool found_value = false;
    for (long range_index = 0; range_index < dictionary->character_range_count; range_index++)
    {
        char first_char_of_range = dictionary->character_ranges[range_index].first_character;
        char last_char_of_range = dictionary->character_ranges[range_index].last_character;
        long range_size = last_char_of_range - first_char_of_range + 1;
        if (IN_RANGE_INCLUSIVE(alphanumeric_character, first_char_of_range, last_char_of_range))
        {
            long first_value_of_range = total;
            value = static_cast<unsigned char>(first_value_of_range + (alphanumeric_character - first_char_of_range));
            found_value = true;
            break;
        }
        total += range_size;
    }
    assert_tag_debug_untracked_jul_11_2011(395, found_value);
    return value;
}

long count_bits_of_entropy_dictionary_can_represent(s_ascii_encoder_dictionary const * const dictionary)
{
    long total = 0;
    long bits = 0;
    for (long range_index = 0; range_index < dictionary->character_range_count; range_index++)
    {
        s_ascii_encoder_character_range const * range = &dictionary->character_ranges[range_index];
        vassert_tag_debug_untracked_jul_11_2011(411, range->last_character >= range->first_character, "range->last >= range->first");
        total += range->last_character - range->first_character + 1;
    }
    bits = highest_bit_set(total);
    return bits;
}

bool ascii_encoder_string_is_valid(char const * const string, long maximum_string_length, s_ascii_encoder_dictionary const * const dictionary)
{
    long string_length = csstrnlen(string, maximum_string_length);
    long character_index = 0;
    bool valid = true;
    while (character_index < string_length)
    {
        char current = string[character_index];
        bool match = false;
        for (long range_index = 0; range_index < dictionary->character_range_count; range_index++)
        {
            char first_char_of_range = dictionary->character_ranges[range_index].first_character;
            char last_char_of_range = dictionary->character_ranges[range_index].last_character;
            if (IN_RANGE_INCLUSIVE(current, first_char_of_range, last_char_of_range))
            {
                match = true;
                break;
            }
        }
        if (!match)
        {
            valid = false;
            break;
        }
        character_index++;
    }
    return valid;
}
