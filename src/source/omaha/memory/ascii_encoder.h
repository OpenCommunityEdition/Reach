#pragma once
#ifndef __ASCII_ENCODER_H__
#define __ASCII_ENCODER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_ascii_encoder_character_range
{
    char first_character;
    char last_character;
};

struct s_ascii_encoder_dictionary
{
    s_ascii_encoder_character_range const * character_ranges;
    long character_range_count;
};

/* ---------- prototypes */

extern bool encode_byte_array_to_ascii_string(unsigned char const * const byte_array, long byte_array_size, char * const string, long maximum_string_length, s_ascii_encoder_dictionary const * const dictionary);
extern bool decode_byte_array_from_ascii_string(unsigned char * const byte_array, long maximum_byte_array_size, long * const out_byte_array_size, char const * const string, long maximum_string_length, s_ascii_encoder_dictionary const * const dictionary);
extern long calculate_required_string_length_for_byte_array(long byte_array_size, s_ascii_encoder_dictionary const * const dictionary);
extern bool ascii_encoder_string_is_valid(char const * const string, long maximum_string_length, s_ascii_encoder_dictionary const * const dictionary);

/* ---------- globals */

/* ---------- public code */

#endif // __ASCII_ENCODER_H__

