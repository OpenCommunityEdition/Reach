#pragma once
#ifndef __DATA_ARRAY_INTERNAL_H__
#define __DATA_ARRAY_INTERNAL_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

#define DATUM_INDEX_TO_IDENTIFIER(datum_index) ((datum_index) >> 16)
#define DATUM_IS_FREE(datum_header) ((datum_header)->identifier == 0)
#define DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data) (*static_cast<unsigned long * const *>(offset_pointer((data), 72)))

enum e_data_array_flags
{
    _data_array_can_disconnect_bit = 0,
    _data_array_disconnected_bit = 1,
    _data_array_protection_bit = 2,
    _data_array_verify_data_pattern_bit = 3,
    k_data_array_flags_count = 4,
};

enum e_datum_salt
{
    _datum_salt_normal = 0,
    _datum_salt_isolated = 1,
    k_datum_salt_count = 2,
};

enum
{
    k_data_array_signature = 'd@t@',
    k_data_iterator_signature = 'iter',
    k_uint16_max = 0xFFFF,
    k_int8_max = 127,
    k_int16_min = -32768,
    k_free_datum_fill_byte = 0xBA,
};

unsigned long const k_free_datum_fill_word = k_free_datum_fill_byte * 0x01010101UL;

/* ---------- definitions */

struct s_data_array_internal
{
    s_static_string<32> name;
    unsigned int size;
    unsigned long signature;
    long maximum_count;
    char alignment_bits;
    bool valid;
    unsigned short flags;
    c_allocation_interface * allocation;
    long first_possibly_free_absolute_index;
    long active_count;
    long actual_count;
    short next_identifier;
    short isolated_next_identifier;
    void * data;
    unsigned long * in_use_bit_vector;
    long offset_to_data;
    long offset_to_bit_vector;
};

/* ---------- prototypes */

extern unsigned long align_address(unsigned long address, long alignment_bits);
extern void * memset_big_crossplatform_internal(void * destination, int c, unsigned int size);
extern bool memory_is_bad_read_pointer(void const * pointer, unsigned int size);

extern s_data_array * data_new_disconnected(char const * name, long maximum_count, unsigned int size, long alignment_bits, char const * file, long line, c_allocation_interface * allocation);
extern void data_initialize_disconnected(s_data_array * data, char const * name, long maximum_count, unsigned int size, long alignment_bits, c_allocation_interface * allocation, unsigned long * in_use_bit_vector);
extern void data_connect(s_data_array * data, long maximum_count, void * datums);
extern void data_disconnect(s_data_array * data);
extern long datum_new_at_absolute_index(s_data_array * data, long absolute_index);
extern long datum_new_in_range(s_data_array * data, long minimum_index, long count_indices, e_datum_salt salt_type);
extern void datum_clear(void * datum, unsigned int size);
extern void * datum_try_and_get_unsafe(s_data_array * data, long index);
extern long data_last_index(s_data_array const * data);
extern void data_unprotect_all(s_data_array const * data);
extern void data_update_protection(s_data_array const * data);
extern short data_make_first_identifier(s_data_array const * data);
extern void datum_initialize(s_data_array * data, s_datum_header * header, short * next_identifier);
extern long data_next_absolute_index(s_data_array const * data, long absolute_index);
extern bool data_should_verify_data_pattern(s_data_array const * data);
extern void data_set_protection(s_data_array const * data, long unprotected_element_count);

/* ---------- inline helpers */

#define DATA_ARRAY_SET_FLAG(flags, bit, enable) \
    do \
    { \
        unsigned short flags_on; \
        unsigned short result_flags; \
        unsigned short disabled_flags; \
        if (enable) \
        { \
            flags_on = static_cast<unsigned short>((flags) | FLAG(bit)); \
            (flags) = flags_on; \
            result_flags = flags_on; \
        } \
        else \
        { \
            disabled_flags = static_cast<unsigned short>((flags) & ~FLAG(bit)); \
            (flags) = disabled_flags; \
            result_flags = disabled_flags; \
        } \
    } \
    while (0)

#define DATA_BIT_VECTOR_SET(bit_vector, index, enable) \
    ((enable) ? ((bit_vector)[(index) >> 5] |= FLAG((index) & 0x1F)) : ((bit_vector)[(index) >> 5] &= ~FLAG((index) & 0x1F)))

#define DATA_BIT_VECTOR_TEST(bit_vector, index) \
    (((bit_vector)[(index) >> 5] & FLAG((index) & 0x1F)) != 0)

#define BIT_VECTOR_SIZE_IN_LONGS(count) (((count) + 31) >> 5)
#define BIT_VECTOR_SIZE_IN_BYTES(count) (BIT_VECTOR_SIZE_IN_LONGS(count) * sizeof(unsigned long))

#define DATA_ARRAY_INTERNAL(data) (reinterpret_cast<s_data_array_internal *>(data))
#define DATA_ARRAY_INTERNAL_CONST(data) (reinterpret_cast<s_data_array_internal const *>(data))

#define DATA_SET_MEMORY(destination, value, size) \
    do \
    { \
        if ((size) > 32) \
        { \
            memset_big_crossplatform_internal((destination), (value), (size)); \
        } \
        else if (!pointer_is_aligned((destination), 2) || (((size) & 3) != 0)) \
        { \
            memset_big_crossplatform_internal((destination), (value), (size)); \
        } \
        else \
        { \
            unsigned int const _word_count = (size) >> 2; \
            unsigned long const byte_value = (value); \
            unsigned long const word_value = ((byte_value << 24) | (byte_value << 16) | (byte_value << 8) | byte_value); \
            for (unsigned int _word_index = 0; _word_index < _word_count; _word_index++) \
            { \
                reinterpret_cast<unsigned long *>(destination)[_word_index] = word_value; \
            } \
        } \
    } \
    while (0)

#endif // __DATA_ARRAY_INTERNAL_H__
