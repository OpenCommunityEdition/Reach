#pragma once
#ifndef __INTEGER_MATH_H__
#define __INTEGER_MATH_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include <string.h>

/* ---------- constants */

#define LONG_BITS 32
#define BIT_VECTOR_SIZE_IN_LONGS(bit_count) (((bit_count) + (LONG_BITS - 1)) >> 5)

/* ---------- definitions */

struct s_event_properties
{
    long level;
    long flags;
    long category;
};

union int16_point2d
{
    short n[2];
    struct
    {
        short x;
        short y;
    };
};

union short_rectangle2d
{
    short n[4];
    struct
    {
        short y0;
        short x0;
        short y1;
        short x1;
    };
};

class c_bit_range
{
public:
    c_bit_range(long first_index, long one_past_last_index, long bit_count);
    long get_first_long_index(void) const;
    long get_first_long_bit_index(void) const;
    long get_one_past_last_long_index(void) const;
    long get_one_past_last_long_bit_index(void) const;

private:
    long m_first_long_index;
    long m_one_past_last_long_index;
    long m_first_long_bit_index;
    long m_one_past_last_long_bit_index;
};

/* ---------- prototypes */

template<typename t_type>
bool operator==(t_type const & lhs, e_none_sentinel const & rhs);

template<typename t_type>
bool operator!=(t_type const & lhs, e_none_sentinel const & rhs);

template<typename t_type>
unsigned long count_bits(t_type value);

long lowest_bit_set(unsigned long value);
long highest_bit_set(unsigned long value);

union short_rectangle2d * set_rectangle2d(union short_rectangle2d * rectangle, short x0, short x1, short y0, short y1);
union int16_point2d * set_point2d(union int16_point2d * point, short x, short y);
union int16_point2d * offset_point2d(union int16_point2d * point, short dx, short dy);
short rectangle2d_width(union short_rectangle2d const * rectangle);
short rectangle2d_height(union short_rectangle2d const * rectangle);
union short_rectangle2d * scale_rectangle2d(union short_rectangle2d const * bounds, union short_rectangle2d const * source, union short_rectangle2d * destination, short scale);
long short_fixed_to_long(short fixed);
union short_rectangle2d * inset_rectangle2d(union short_rectangle2d * rectangle, short dx, short dy);
union short_rectangle2d * offset_rectangle2d(union short_rectangle2d * rectangle, short dx, short dy);
union short_rectangle2d * adjust_rectangle2d(union short_rectangle2d const * bounds, union short_rectangle2d const * source, union short_rectangle2d * destination, short mode);
union short_rectangle2d * center_rectangle2d_horizontal(union short_rectangle2d * rectangle, union short_rectangle2d const * bounds);
union short_rectangle2d * center_rectangle2d_vertical(union short_rectangle2d * rectangle, union short_rectangle2d const * bounds);
union short_rectangle2d * center_rectangle2d(union short_rectangle2d * rectangle, union short_rectangle2d const * bounds);
bool intersect_rectangles2d(union short_rectangle2d const * r0, union short_rectangle2d const * r1, union short_rectangle2d * result);
union short_rectangle2d * rectangle2d_hull_from_rectangles2d(union short_rectangle2d const * r0, union short_rectangle2d const * r1, union short_rectangle2d * result);
bool point2d_in_rectangle2d(union short_rectangle2d const * rectangle, union int16_point2d const * point);
bool interior_rectangle2d(union short_rectangle2d const * r0, union short_rectangle2d const * r1);
bool equal_rectangle2d(union short_rectangle2d const * r0, union short_rectangle2d const * r1);
bool equal_point2d(union int16_point2d const * p0, union int16_point2d const * p1);
bool is_power_of_2(unsigned long value);
short floor_log2(unsigned long value);
short ceiling_log2(unsigned long value);
unsigned long floor_power2(unsigned long value);
unsigned long ceiling_power2(unsigned long value);
unsigned long integer_square_root(unsigned long value);
bool bit_vector_and(long count, unsigned long const * v0, unsigned long const * v1, unsigned long * result);
void bit_vector_or(long count, unsigned long const * v0, unsigned long const * v1, unsigned long * result);
void bit_vector_not_and(long count, unsigned long const * v0, unsigned long const * v1, unsigned long * result);
void bit_vector_not(long count, unsigned long const * vector, unsigned long * result);
long bit_vector_count_bits(unsigned long const * vector, long count);
long bit_vector_lowest_bit_set(unsigned long const * vector, long count);
long bit_vector_highest_bit_set(unsigned long const * vector, long count);
void bit_vector_set_range_to_true(long bit_count, unsigned long * bit_vector, long start_index, long set_count);
void bit_vector_set_range_to_false(long bit_count, unsigned long * bit_vector, long start_index, long set_count);
long required_encoding_bits_for_count(long count);
long required_encoding_bits_for_max_value(long max_value);

/* ---------- globals */

extern short direction_delta_x[8];
extern short direction_delta_y[8];
extern short reversed_directions[9];
extern union int16_point2d global_integer_origin2d;

/* ---------- public code */

#endif // __INTEGER_MATH_H__
