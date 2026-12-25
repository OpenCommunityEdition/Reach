#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\unit_vector_quantization.cpp"

/* ---------- headers */

#include "omaha\math\unit_vector_quantization.h"

#include <math.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    _face_pos_i = 0,
    _face_pos_j,
    _face_pos_k,
    _face_neg_i,
    _face_neg_j,
    _face_neg_k,
};

/* ---------- definitions */

#define GENERATE_ENCODING_CONSTANTS(bit_count) \
    { GET_ENCODING_PER_FACE_MAX_COUNT(bit_count), adjust_quantized_value_count_to_attain_exact_midpoint(static_cast<long>(sqrt(static_cast<real>(1 << (bit_count)) / k_unit_vector_face_count)), true) }

/* ---------- prototypes */

/* ---------- globals */

static real const k_icosahedron_outer_radius = k_golden_ratio;
static real const k_quantized_axis_min = -1.0f;
static real const k_quantized_axis_max = 1.0f;

s_encoding_constants const unit_vector_encoding_generated_encoding_constants[k_unit_vector_quantization_bit_count_count] =
{
    GENERATE_ENCODING_CONSTANTS(6),
    GENERATE_ENCODING_CONSTANTS(7),
    GENERATE_ENCODING_CONSTANTS(8),
    GENERATE_ENCODING_CONSTANTS(9),
    GENERATE_ENCODING_CONSTANTS(10),
    GENERATE_ENCODING_CONSTANTS(11),
    GENERATE_ENCODING_CONSTANTS(12),
    GENERATE_ENCODING_CONSTANTS(13),
    GENERATE_ENCODING_CONSTANTS(14),
    GENERATE_ENCODING_CONSTANTS(15),
    GENERATE_ENCODING_CONSTANTS(16),
    GENERATE_ENCODING_CONSTANTS(17),
    GENERATE_ENCODING_CONSTANTS(18),
    GENERATE_ENCODING_CONSTANTS(19),
    GENERATE_ENCODING_CONSTANTS(20),
    GENERATE_ENCODING_CONSTANTS(21),
    GENERATE_ENCODING_CONSTANTS(22),
    GENERATE_ENCODING_CONSTANTS(23),
    GENERATE_ENCODING_CONSTANTS(24),
    GENERATE_ENCODING_CONSTANTS(25),
    GENERATE_ENCODING_CONSTANTS(26),
    GENERATE_ENCODING_CONSTANTS(27),
    GENERATE_ENCODING_CONSTANTS(28),
    GENERATE_ENCODING_CONSTANTS(29),
    GENERATE_ENCODING_CONSTANTS(30),
};

/* ---------- public code */

long quantize_unit_vector3d(vector3d const * unit_vector, long bit_count)
{
    long result = -1;
    s_encoding_constants const * constants = &unit_vector_encoding_generated_encoding_constants[bit_count - k_unit_vector_quantization_minimum_bit_count];

    assert_tag_debug_untracked_jul_11_2011(47, bit_count>=k_unit_vector_quantization_minimum_bit_count && bit_count<=k_unit_vector_quantization_maximum_bit_count);
    vassert_tag_debug_untracked_jul_11_2011(48, valid_real_normal3d(unit_vector), c_string_builder("%s: assert_valid_real_normal3d(%f, %f, %f)", "unit_vector", unit_vector->i, unit_vector->j, unit_vector->k));

    real abs_i = abs(unit_vector->i);
    real abs_j = abs(unit_vector->j);
    real abs_k = abs(unit_vector->k);

    long face;
    real u;
    real v;
    if (abs_i > abs_j)
    {
        if (abs_i > abs_k)
        {
            face = (unit_vector->i > 0.0f) ? _face_pos_i : _face_neg_i;
            u = unit_vector->j / abs_i;
            v = unit_vector->k / abs_i;
        }
        else
        {
            face = (unit_vector->k > 0.0f) ? _face_pos_k : _face_neg_k;
            u = unit_vector->i / abs_k;
            v = unit_vector->j / abs_k;
        }
    }
    else if (abs_j > abs_k)
    {
        face = (unit_vector->j > 0.0f) ? _face_pos_j : _face_neg_j;
        u = unit_vector->i / abs_j;
        v = unit_vector->k / abs_j;
    }
    else
    {
        face = (unit_vector->k > 0.0f) ? _face_pos_k : _face_neg_k;
        u = unit_vector->i / abs_k;
        v = unit_vector->j / abs_k;
    }

    assert_tag_debug_untracked_jul_11_2011(87, face>=_face_pos_i && face<=_face_neg_k);
    assert_tag_debug_untracked_jul_11_2011(88, u>=-1.0f && u<=1.0f);
    assert_tag_debug_untracked_jul_11_2011(89, v>=-1.0f && v<=1.0f);

    {
        long u_axis = quantize_real_fast3<true, false>(u, k_quantized_axis_min, k_quantized_axis_max, constants->actual_per_axis_max_count);
        long v_axis = quantize_real_fast3<true, false>(v, k_quantized_axis_min, k_quantized_axis_max, constants->actual_per_axis_max_count);
        result = face * constants->per_face_max_count + (u_axis * constants->actual_per_axis_max_count + v_axis);
    }

    return result;
}

void unit_vector_validate_compile_time_constants(void)
{
    assert_tag_debug_untracked_jul_11_2011(114, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(6) == unit_vector_encoding_generated_encoding_constants[ 6-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(115, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(7) == unit_vector_encoding_generated_encoding_constants[ 7-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(116, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(8) == unit_vector_encoding_generated_encoding_constants[ 8-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(117, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(9) == unit_vector_encoding_generated_encoding_constants[ 9-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(118, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(10) == unit_vector_encoding_generated_encoding_constants[ 10-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(119, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(11) == unit_vector_encoding_generated_encoding_constants[ 11-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(120, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(12) == unit_vector_encoding_generated_encoding_constants[ 12-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(121, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(13) == unit_vector_encoding_generated_encoding_constants[ 13-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(122, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(14) == unit_vector_encoding_generated_encoding_constants[ 14-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(123, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(15) == unit_vector_encoding_generated_encoding_constants[ 15-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(124, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(16) == unit_vector_encoding_generated_encoding_constants[ 16-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(125, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(17) == unit_vector_encoding_generated_encoding_constants[ 17-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(126, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(18) == unit_vector_encoding_generated_encoding_constants[ 18-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(127, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(19) == unit_vector_encoding_generated_encoding_constants[ 19-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(128, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(20) == unit_vector_encoding_generated_encoding_constants[ 20-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(129, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(21) == unit_vector_encoding_generated_encoding_constants[ 21-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(130, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(22) == unit_vector_encoding_generated_encoding_constants[ 22-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(131, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(23) == unit_vector_encoding_generated_encoding_constants[ 23-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(132, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(24) == unit_vector_encoding_generated_encoding_constants[ 24-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(133, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(25) == unit_vector_encoding_generated_encoding_constants[ 25-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(134, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(26) == unit_vector_encoding_generated_encoding_constants[ 26-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(135, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(27) == unit_vector_encoding_generated_encoding_constants[ 27-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(136, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(28) == unit_vector_encoding_generated_encoding_constants[ 28-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(137, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(29) == unit_vector_encoding_generated_encoding_constants[ 29-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
    assert_tag_debug_untracked_jul_11_2011(138, GET_ENCODING_ACTUAL_PER_AXIS_MAX_COUNT(30) == unit_vector_encoding_generated_encoding_constants[ 30-k_unit_vector_quantization_minimum_bit_count].actual_per_axis_max_count);
}

void dequantize_unit_vector3d(long quantization, vector3d * unit_vector, long bit_count)
{
    s_encoding_constants const * quantization_constants = &unit_vector_encoding_generated_encoding_constants[bit_count - k_unit_vector_quantization_minimum_bit_count];

    long face = quantization / quantization_constants->per_face_max_count;
    quantization -= face * quantization_constants->per_face_max_count;
    long u_axis = quantization / quantization_constants->actual_per_axis_max_count;
    quantization -= u_axis * quantization_constants->actual_per_axis_max_count;
    long v_axis = quantization;

    real u = dequantize_real(u_axis, k_quantized_axis_min, k_quantized_axis_max, quantization_constants->actual_per_axis_max_count, true, false);
    real v = dequantize_real(v_axis, k_quantized_axis_min, k_quantized_axis_max, quantization_constants->actual_per_axis_max_count, true, false);

    switch (face)
    {
    case _face_pos_i:
        unit_vector->j = u;
        unit_vector->k = v;
        unit_vector->i = 1.0f;
        break;
    case _face_neg_i:
        unit_vector->j = u;
        unit_vector->k = v;
        unit_vector->i = -1.0f;
        break;
    case _face_pos_j:
        unit_vector->i = u;
        unit_vector->k = v;
        unit_vector->j = 1.0f;
        break;
    case _face_neg_j:
        unit_vector->i = u;
        unit_vector->k = v;
        unit_vector->j = -1.0f;
        break;
    case _face_pos_k:
        unit_vector->i = u;
        unit_vector->j = v;
        unit_vector->k = 1.0f;
        break;
    case _face_neg_k:
        unit_vector->i = u;
        unit_vector->j = v;
        unit_vector->k = -1.0f;
        break;
    default:
        *unit_vector = *global_up3d;
        generate_event(_event_error, "dequantize_unit_vector3d: bad face value '%d' when reading unit vector", face);
        break;
    }

    normalize3d(unit_vector);
}

bool compare_quantized_unit_vectors3d(vector3d const * value1, vector3d const * value2, long bit_count)
{
    bool vectors_equal = false;
    s_encoding_constants const * constants = &unit_vector_encoding_generated_encoding_constants[bit_count - k_unit_vector_quantization_minimum_bit_count];

    real abs_i1 = abs(value1->i);
    real abs_j1 = abs(value1->j);
    real abs_k1 = abs(value1->k);
    real abs_i2 = abs(value2->i);
    real abs_j2 = abs(value2->j);
    real abs_k2 = abs(value2->k);

    real max1 = (abs_i1 > abs_j1) ? abs_i1 : abs_j1;
    real max2 = (abs_i2 > abs_j2) ? abs_i2 : abs_j2;
    max1 = (max1 > abs_k1) ? max1 : abs_k1;
    max2 = (max2 > abs_k2) ? max2 : abs_k2;

    vectors_equal = compare_quantized_reals(value1->i / max1, value2->i / max2, k_quantized_axis_min, k_quantized_axis_max, constants->actual_per_axis_max_count, true, false, false);
    vectors_equal = vectors_equal && compare_quantized_reals(value1->j / max1, value2->j / max2, k_quantized_axis_min, k_quantized_axis_max, constants->actual_per_axis_max_count, true, false, false);
    vectors_equal = vectors_equal && compare_quantized_reals(value1->k / max1, value2->k / max2, k_quantized_axis_min, k_quantized_axis_max, constants->actual_per_axis_max_count, true, false, false);

    return vectors_equal;
}

/* ---------- private code */
