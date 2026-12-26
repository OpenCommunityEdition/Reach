#pragma once
#ifndef __CSERIES_MACROS_H__
#define __CSERIES_MACROS_H__

/* ---------- headers */

/* ---------- constants */

#define NUMBEROF(_array) (sizeof(_array) / sizeof(_array[0]))
#define IN_RANGE_INCLUSIVE(value, begin, end) ((value) >= (begin) && (value) <= (end))
#define IN_RANGE_EXCLUSIVE(value, begin, end) ((value) > (begin) && (value) < (end))
#define ITERATOR_IN_RANGE(iterator, begin, end) ((iterator) >= (begin) && (iterator) < (end))
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#define VALID_COUNT(index, count) ((index) >= 0 && (index) <= (count))
#define FLAG(bit) (1 << (bit))
#define SUFFICIENT_INDEX_BITS(index, bits) ((index) <= (FLAG(bits) - 1))
#define SUFFICIENT_UNSIGNED_BIT_COUNT(value, bit_count) ((value) < FLAG(bit_count))
#define FLAG_RANGE(first_bit, last_bit) (((1 << ((last_bit) - (first_bit) + 1)) - 1) << (first_bit))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define SIGN(x) ((x) ? ((x) < 0 ? -1 : 1) : 0)
#define CEILING(value, ceiling) ((value) > (ceiling) ? (ceiling) : (value))
#define FLOOR(value, floor) ((value) < (floor) ? (floor) : (value))
#ifndef SQR
#define SQR(x) ((x) * (x))
#endif
#define PIN(value, min_value, max_value) MIN(MAX((value), (min_value)), (max_value))
#ifndef BYTE_MAX
#define BYTE_MAX 255
#endif
#ifndef MASK
#define MASK(count) ((1 << (count)) - 1)
#endif
#ifndef MAX_COUNT_WITH_BITS
#define MAX_COUNT_WITH_BITS(bits) (1 << (bits))
#endif
#ifndef SHORT_BITS
#define SHORT_BITS 16
#endif

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename t_type, long k_count>
t_type * array_begin(t_type (&elements)[k_count])
{
    return elements;
}

template<typename t_type, long k_count>
t_type * array_end(t_type (&elements)[k_count])
{
    return elements + k_count;
}

#endif // __CSERIES_MACROS_H__
