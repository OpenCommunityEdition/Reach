#pragma once
#ifndef __UNIT_VECTOR_QUANTIZATION_H__
#define __UNIT_VECTOR_QUANTIZATION_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_unit_vector_quantization_minimum_bit_count = 6,
    k_unit_vector_quantization_maximum_bit_count = 30,
    k_unit_vector_quantization_bit_count_count = k_unit_vector_quantization_maximum_bit_count - k_unit_vector_quantization_minimum_bit_count + 1,

    k_unit_vector_face_count = 6,
};

real const k_golden_ratio = 0.5f * (1.0f + k_root_5);

/* ---------- definitions */

template<long value, long low = 0, long high = 0x10000>
struct t_integer_square_root
{
    enum
    {
        k_middle = (low + high + 1) / 2,
        k_value = t_integer_square_root<value, (k_middle * k_middle > value) ? low : k_middle, (k_middle * k_middle > value) ? k_middle - 1 : high>::k_value,
    };
};

template<long value, long result>
struct t_integer_square_root<value, result, result>
{
    enum
    {
        k_value = result,
    };
};

#define GET_ENCODING_PER_FACE_MAX_COUNT(bit_count) ((1 << (bit_count)) / k_unit_vector_face_count)
#define GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(bit_count) (t_integer_square_root<GET_ENCODING_PER_FACE_MAX_COUNT(bit_count)>::k_value - 1)

struct s_encoding_constants
{
    long per_face_max_count;
    long actual_per_axis_max_count;
};

/* ---------- prototypes */

extern real abs(real value);

extern void quantize_real_asserts(real value, real min_value, real max_value, long step_count, bool exact_midpoint, bool exact_endpoints);
extern long adjust_quantized_value_count_to_attain_exact_midpoint(long step_count, bool exact_midpoint);
extern real dequantize_real(long quantized, real min_value, real max_value, long step_count, bool exact_midpoint, bool exact_endpoints);
extern bool compare_quantized_reals(real value1, real value2, real min_value, real max_value, long step_count, bool exact_midpoint, bool exact_endpoints, bool exact_zero);

template<bool exact_midpoint, bool exact_endpoints>
long quantize_real_fast_guts(real value, real min_value, real max_value, long step_count);

template<bool exact_midpoint, bool exact_endpoints>
long quantize_real_fast3(real value, real min_value, real max_value, long step_count)
{
    quantize_real_asserts(value, min_value, max_value, step_count, exact_midpoint, exact_endpoints);
    long adjusted_count = adjust_quantized_value_count_to_attain_exact_midpoint(step_count, exact_midpoint);
    long quantized_value = quantize_real_fast_guts<exact_midpoint, exact_endpoints>(value, min_value, max_value, adjusted_count);
    return quantized_value;
}

extern long quantize_unit_vector3d(vector3d const * unit_vector, long bit_count);
extern void unit_vector_validate_compile_time_constants(void);
extern void dequantize_unit_vector3d(long quantization, vector3d * unit_vector, long bit_count);
extern bool compare_quantized_unit_vectors3d(vector3d const * value1, vector3d const * value2, long bit_count);

/* ---------- globals */

extern s_encoding_constants const unit_vector_encoding_generated_encoding_constants[k_unit_vector_quantization_bit_count_count];

/* ---------- public code */

#endif // __UNIT_VECTOR_QUANTIZATION_H__
