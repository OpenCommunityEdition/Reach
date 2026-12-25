#pragma once
#ifndef __DATA_ENCODING_H__
#define __DATA_ENCODING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct byte_swap_definition;

struct data_encoding_state
{
    void * buffer;
    long offset;
    long buffer_size;
    unsigned char overflow_flag;
};

/* ---------- prototypes */

extern void data_encode_new(data_encoding_state * state, void * buffer, long buffer_size);
extern unsigned char data_encode_memory(data_encoding_state * state, void const * buffer, short count, long code);
extern unsigned char data_encode_integer(data_encoding_state * state, long value, long maximum_value);
extern unsigned char data_encode_structures(data_encoding_state * state, void const * source_structures, short structure_count, byte_swap_definition * bs_definition);
extern unsigned char data_encode_array(data_encoding_state * state, long element_count_size, void const * source_array, long element_count, byte_swap_definition * bs_definition);
extern unsigned char data_encode_string(data_encoding_state * state, char const * source_string, short maximum_string_length);
extern void data_decode_new(data_encoding_state * state, void * buffer, long buffer_size);
extern void * data_decode_structures(data_encoding_state * state, short structure_count, byte_swap_definition * bs_definition);
extern void * data_decode_memory(data_encoding_state * state, short count, long code);
extern unsigned char data_decode_byte(data_encoding_state * state);
extern short data_decode_short(data_encoding_state * state);
extern long data_decode_long(data_encoding_state * state);
extern unsigned __int64 data_decode_int64(data_encoding_state * state);
extern long data_decode_integer(data_encoding_state * state, long maximum_value);
extern void * data_decode_array(data_encoding_state * state, long element_count_size, long * element_count_reference, long maximum_element_count, byte_swap_definition * bs_definition);
extern char * data_decode_string(data_encoding_state * state, short maximum_string_length);

/* ---------- globals */

/* ---------- public code */

#endif // __DATA_ENCODING_H__
