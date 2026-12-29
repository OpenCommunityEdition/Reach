/* ---------- headers */

#include "omaha\memory\bitstream.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\math\unit_vector_quantization.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\text\unicode.h"
#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <string.h>

extern bool compare_logarithmic_quantized_reals(float a, float b, float min_value, float max_value, long step_count);
extern long quantize_real(float value, float min_value, float max_value, long step_count, bool exact_zero, bool exact_endpoints);
extern long quantize_real_logarithmic(float value, float min_value, float max_value, long quantized_value_count);
extern float dequantize_real_logarithmic(long quantized_value, float min_value, float max_value, long step_count);
extern real real_min(real a, real b);
extern real real_max(real a, real b);
extern real real_pin(real value, real min_value, real max_value);
extern bool valid_real_normal3d(vector3d const * vector);
extern bool valid_real_vector3d_axes2(vector3d const * forward, vector3d const * up);
extern bool valid_real_vector3d_axes3(vector3d const * forward, vector3d const * left, vector3d const * up);
extern real normalize3d(vector3d * vector);
extern real dot_product3d(vector3d const * a, vector3d const * b);
extern vector3d * cross_product3d(vector3d const * a, vector3d const * b, vector3d * out);
extern real arctangent(real y, real x);
extern vector3d * rotate_vector_about_axis(vector3d * vector, vector3d const * axis, real sin_angle, real cos_angle);
extern real fabs(real value);
extern real sin(real value);
extern real cos(real value);

union int32_point3d
{
    struct { long x; long y; long z; };
    long n[3];
};

/* ---------- constants */

typedef unsigned long dword;
typedef unsigned __int64 qword;

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\bitstream.cpp"
#define SIZEOF_BITS(t) (sizeof(t) * 8)
#ifndef MASK
#define MASK(bits) ((1ULL << (bits)) - 1ULL)
#endif

static char const k_alphanumeric_ranges[6][2] =
{
    { '\0', '\0' },
    { '0', '9' },
    { 'a', 'z' },
    { 'A', 'Z' },
    { '(', ')' },
    { ' ', ' ' },
};

static long const k_bitstream_value_type_count = 15;
static long const k_bitstream_maximum_structure_description_count = 4096;
static bool g_bitstream_suppress_errors = false;

static char const * const k_bitstream_value_type_names[k_bitstream_value_type_count] =
{
    "none",
    "identifier",
    "integer",
    "signed-integer",
    "point3d",
    "boolean",
    "raw-data",
    "string",
    "wchar-string",
    "secure-address",
    "quantized-real",
    "logarithmic-quantized-real",
    "unit-vector",
    "vector",
    "axes",
};

/* ---------- macros */

#define BS(ptr) (reinterpret_cast<c_bitstream::s_bitstream_layout *>(ptr))
#define BSC(ptr) (reinterpret_cast<c_bitstream::s_bitstream_layout const *>(ptr))

/* ---------- globals */

bool const * c_bitstream::m_debug_print_errors = NULL;

/* ---------- templates */

template<typename t_type>
t_type left_shift_fast(t_type value, long shift_bits)
{
    t_type result = value << shift_bits;
#line 2763
    assert_tag_debug_untracked_jul_11_2011(2763, shift_bits < SIZEOF_BITS(t_type));
    return result;
}

template<typename t_type>
t_type right_shift_fast(t_type value, long shift_bits)
{
    t_type result = value >> shift_bits;
#line 2776
    assert_tag_debug_untracked_jul_11_2011(2776, shift_bits < SIZEOF_BITS(t_type));
    return result;
}

template<typename t_type>
t_type left_shift_safe(t_type value, long shift_bits)
{
    t_type result = value << shift_bits;
    if (shift_bits >= SIZEOF_BITS(t_type))
    {
        result = 0;
    }
    return result;
}

/* ---------- explicit template instantiations */

template long left_shift_fast<long>(long value, long shift_bits);
template unsigned __int64 left_shift_fast<unsigned __int64>(unsigned __int64 value, long shift_bits);
template int left_shift_fast<int>(int value, long shift_bits);
template unsigned char right_shift_fast<unsigned char>(unsigned char value, long shift_bits);
template unsigned __int64 right_shift_fast<unsigned __int64>(unsigned __int64 value, long shift_bits);
template unsigned __int64 left_shift_safe<unsigned __int64>(unsigned __int64 value, long shift_bits);

/* ---------- public code */

bool c_bitstream::would_overflow(long size_in_bits) const
{
#line 126
    assert_tag_debug_untracked_jul_11_2011(126, writing());
    return BSC(this)->bitstream_data.current_stream_bit_position + size_in_bits > BSC(this)->data_size_bytes * 8;
}

bool c_bitstream::error_occurred(void) const
{
    bool result = overflowed();
    if (BSC(this)->structure_error_occurred)
    {
        result = true;
    }
    if (BSC(this)->error_occurred)
    {
        result = true;
    }
    return result;
}

unsigned char const * c_bitstream::get_data(long * data_length) const
{
#line 164
    assert_tag_debug_untracked_jul_11_2011(164, !writing());
#line 165
    assert_tag_debug_untracked_jul_11_2011(165, data_length);
    *data_length = BSC(this)->data_size_bytes;
    return BSC(this)->data;
}

void c_bitstream::set_data(unsigned char * data, long data_length)
{
#line 176
    assert_tag_debug_untracked_jul_11_2011(176, data);
#line 177
    assert_tag_debug_untracked_jul_11_2011(177, data_length>0);
    BS(this)->data = data;
    BS(this)->data_max = data + data_length;
    BS(this)->data_size_bytes = data_length;
    reset(_bitstream_state_none);
}

void c_bitstream::write_identifier(char const * identifier)
{
#line 249
    assert_tag_debug_untracked_jul_11_2011(249, writing());
    push_structure_internal(identifier, 1, 0, static_cast<e_bitstream_value_type>(1));
    pop_structure_internal(identifier, 0, static_cast<e_bitstream_value_type>(1));
}

void c_bitstream::read_identifier(char const * identifier)
{
#line 261
    assert_tag_debug_untracked_jul_11_2011(261, reading());
    push_structure_internal(identifier, 1, 0, static_cast<e_bitstream_value_type>(1));
    pop_structure_internal(identifier, 0, static_cast<e_bitstream_value_type>(1));
}

void c_bitstream::writing_potential_bits(long potential_bits)
{
    BS(this)->potential_space_used_in_bits += potential_bits;
}

void c_bitstream::writing_potential_bits(long potential_bits, long count)
{
    writing_potential_bits(potential_bits * count);
}

void c_bitstream::writing_potential_bytes(long potential_bytes)
{
    writing_potential_bits(potential_bytes * 8);
}

void c_bitstream::writing_potential_bytes(long potential_bytes, long count)
{
    writing_potential_bytes(potential_bytes * count);
}

void c_bitstream::begin_writing(long data_size_alignment)
{
    switch (data_size_alignment)
    {
    case 1:
    case 2:
    case 4:
    case 8:
#line 301
        assert_tag_debug_untracked_jul_11_2011(301, m_data_size_bytes % data_size_alignment == 0);
        break;
    default:
#line 304
        halt_tag_debug_untracked_jul_11_2011(304, "c_bitstream::begin_writing: bad data alignment");
        break;
    }
    BS(this)->data_size_alignment = data_size_alignment;
    reset(_bitstream_state_writing);
}

void c_bitstream::begin_reading(void)
{
#line 325
    assert_tag_debug_untracked_jul_11_2011(325, !writing());
    reset(_bitstream_state_reading);
}

bool c_bitstream::begin_consistency_check(void)
{
#line 338
    assert_tag_debug_untracked_jul_11_2011(338, !writing());
    reset(_bitstream_state_read_consistency_check);
    return true;
}

void c_bitstream::finish_consistency_check(void)
{
    finish_reading();
}

void c_bitstream::data_is_untrusted(bool untrusted)
{
    BS(this)->data_is_untrusted = untrusted;
}

void c_bitstream::set_debug_parameters(bool const * display_errors)
{
    m_debug_print_errors = display_errors;
}

void c_bitstream::reset(long state)
{
#line 1643
    assert_tag_debug_untracked_jul_11_2011(1643, state>=0 && state<k_bitstream_state_count);
    BS(this)->state = state;
    BS(this)->bitstream_data.current_memory_bit_position = 0;
    BS(this)->bitstream_data.current_stream_bit_position = 0;
    BS(this)->position_stack_depth = 0;
    BS(this)->error_occurred = false;
    BS(this)->bitstream_data.next_data = BS(this)->data;
    BS(this)->potential_space_used_in_bits = 0;
    BS(this)->bitstream_data.accumulator = 0;
    BS(this)->bitstream_data.accumulator_bit_count = 0;
    if (writing())
    {
        BS(this)->writing_trailing_zero_bits = 0;
        BS(this)->writing_trailing_zero_bytes = 0;
    }
    else if (reading())
    {
        BS(this)->bitstream_data.accumulator = decode_qword_from_memory();
    }
    BS(this)->structure_error_occurred = false;
    BS(this)->structure_description_index = 0;
    if (!reading())
    {
        BS(this)->reading_structure_descriptions = false;
        BS(this)->structure_description_count = 0;
        BS(this)->structure_stack_depth = 0;
    }
    BS(this)->assume_next_structure_is_correct = false;
}

long c_bitstream::get_current_stream_bit_position(void) const
{
    return BSC(this)->bitstream_data.current_stream_bit_position;
}

void c_bitstream::assume_next_structure_is_correct(void)
{
#line 2134
    assert_tag_debug_untracked_jul_11_2011(2134, reading());
    BS(this)->assume_next_structure_is_correct = true;
}

char const * c_bitstream::value_type_to_string(e_bitstream_value_type value_type)
{
    char const * result = "<unknown>";
    if (value_type >= 0 && value_type < k_bitstream_value_type_count)
    {
        result = k_bitstream_value_type_names[value_type];
    }
    return result;
}

unsigned long c_bitstream::convert_string_to_tag(char const * name)
{
    unsigned long output_tag;
    char const * source = name;
    unsigned long length = 0;
    while (source != NULL && *source != '\0')
    {
        if (isalnum(static_cast<unsigned char>(*source)))
        {
            reinterpret_cast<char *>(&output_tag)[length++] = *source;
            if (length >= 4)
            {
                break;
            }
        }
        source++;
    }
    while (length < 4)
    {
        reinterpret_cast<char *>(&output_tag)[length++] = '.';
    }
    return output_tag;
}

bool c_bitstream::compare_quantized_reals(float a, float b, float min_value, float max_value, long size_in_bits, bool exact_zero, bool exact_endpoints, bool unknown)
{
    return ::compare_quantized_reals(a, b, min_value, max_value, left_shift_fast<int>(1, size_in_bits), exact_zero, exact_endpoints, unknown);
}

void c_bitstream::encode_qword_to_memory(unsigned __int64 value, long size_in_bits)
{
    if (BS(this)->bitstream_data.next_data + 8 <= BS(this)->data_max)
    {
        *reinterpret_cast<unsigned __int64 *>(BS(this)->bitstream_data.next_data) = value;
        BS(this)->bitstream_data.next_data += 8;
    }
    else
    {
        while (BS(this)->bitstream_data.next_data < BS(this)->data_max)
        {
            *BS(this)->bitstream_data.next_data = static_cast<unsigned char>(right_shift_fast<unsigned __int64>(value, 56));
            value = left_shift_fast<unsigned __int64>(value, 8);
            BS(this)->bitstream_data.next_data++;
        }
    }
    BS(this)->bitstream_data.current_memory_bit_position += size_in_bits;
}

void c_bitstream::write_accumulator_to_memory(unsigned __int64 value, long size_in_bits)
{
    long free_bits = 64 - BS(this)->bitstream_data.accumulator_bit_count;
    unsigned __int64 prior_accumulator = BS(this)->bitstream_data.accumulator;
    BS(this)->bitstream_data.current_stream_bit_position += size_in_bits;
    BS(this)->bitstream_data.accumulator_bit_count = size_in_bits - free_bits;
    BS(this)->bitstream_data.accumulator = value;
    unsigned long bits_overflow = size_in_bits - free_bits;
    if (bits_overflow >= 64)
    {
    }
    else
    {
        prior_accumulator = left_shift_fast<unsigned __int64>(prior_accumulator, free_bits) | right_shift_fast<unsigned __int64>(value, bits_overflow);
    }
    encode_qword_to_memory(prior_accumulator, 64);
}

void c_bitstream::discard_remaining_data(void)
{
#line 464
    assert_tag_debug_untracked_jul_11_2011(464, reading());
    if (BS(this)->reading_structure_descriptions)
    {
        BS(this)->structure_description_index = BS(this)->structure_description_count;
    }
    BS(this)->bitstream_data.current_memory_bit_position = left_shift_fast<long>(BS(this)->data_size_bytes, 3);
    BS(this)->bitstream_data.accumulator = 0;
    BS(this)->bitstream_data.accumulator_bit_count = 0;
}

bool c_bitstream::is_alphanumeric(wchar_t character)
{
    bool result = false;
    for (long index = 0; index < NUMBEROF(k_alphanumeric_ranges); index++)
    {
        if (character >= k_alphanumeric_ranges[index][0] && character <= k_alphanumeric_ranges[index][1])
        {
            result = true;
            break;
        }
    }
    return result;
}

bool c_bitstream::is_alphanumeric(wchar_t const * string, long max_string_size)
{
    bool result = true;
    for (long index = 0; index < max_string_size; index++)
    {
        if (!is_alphanumeric(string[index]))
        {
            result = false;
        }
        if (string[index] == 0)
        {
            break;
        }
    }
    return result;
}

void c_bitstream::skip(long bits_to_skip)
{
#line 1821
    assert_tag_debug_untracked_jul_11_2011(1821, reading());
    while (bits_to_skip > 0)
    {
        unsigned char scratch_buffer[4];
        long chunk_bits = bits_to_skip > 32 ? 32 : bits_to_skip;
        read_bits_internal(scratch_buffer, chunk_bits);
        bits_to_skip -= chunk_bits;
    }
#line 1831
    assert_tag_debug_untracked_jul_11_2011(1831, bits_to_skip==0);
    assume_next_structure_is_correct();
}

unsigned __int64 c_bitstream::decode_qword_from_memory(void)
{
    unsigned __int64 value = 0;
    long bits_read;
    if (BS(this)->bitstream_data.next_data + 8 <= BS(this)->data_max)
    {
        value = *reinterpret_cast<unsigned __int64 *>(BS(this)->bitstream_data.next_data);
        BS(this)->bitstream_data.next_data += 8;
        bits_read = 64;
    }
    else if (BS(this)->bitstream_data.next_data < BS(this)->data_max)
    {
        bits_read = 0;
        while (BS(this)->bitstream_data.next_data < BS(this)->data_max)
        {
            value = left_shift_fast<unsigned __int64>(value, 8) | *BS(this)->bitstream_data.next_data;
            BS(this)->bitstream_data.next_data++;
            bits_read += 8;
        }
        value = left_shift_fast<unsigned __int64>(value, 64 - bits_read);
    }
#line 2319
    vassert_tag_debug_untracked_jul_11_2011(2319, BS(this)->bitstream_data.next_data <= BS(this)->data_max, "m_bitstream_data.next_data <= m_data_max");
    BS(this)->bitstream_data.current_memory_bit_position += bits_read;
    return value;
}

void c_bitstream::write_qword_internal(unsigned __int64 value, long size_in_bits)
{
#line 2438
    assert_tag_debug_untracked_jul_11_2011(2438, writing());
#line 2439
    assert_tag_debug_untracked_jul_11_2011(2439, size_in_bits <= SIZEOF_BITS(qword));
#line 2442
    assert_tag_debug_untracked_jul_11_2011(2442, value == (value & (right_shift_fast(~qword(0), (SIZEOF_BITS(qword)-size_in_bits)))));
    long available_bits = 64 - BS(this)->bitstream_data.accumulator_bit_count;
    if (size_in_bits <= available_bits)
    {
        BS(this)->bitstream_data.current_stream_bit_position += size_in_bits;
        BS(this)->bitstream_data.accumulator = left_shift_safe<unsigned __int64>(BS(this)->bitstream_data.accumulator, size_in_bits) | value;
        BS(this)->bitstream_data.accumulator_bit_count += size_in_bits;
    }
    else
    {
        write_accumulator_to_memory(value, size_in_bits);
    }
}

bool c_bitstream::read_bit_internal(void)
{
    bool result = false;
    if (static_cast<unsigned long>(BS(this)->bitstream_data.accumulator_bit_count) < 64)
    {
        result = right_shift_fast<unsigned __int64>(BS(this)->bitstream_data.accumulator, 63) != 0;
        BS(this)->bitstream_data.accumulator = left_shift_fast<unsigned __int64>(BS(this)->bitstream_data.accumulator, 1);
        BS(this)->bitstream_data.accumulator_bit_count++;
        BS(this)->bitstream_data.current_stream_bit_position++;
    }
    else
    {
        result = read_accumulator_from_memory(1) != 0;
    }
    return result;
}

unsigned __int64 c_bitstream::read_accumulator_from_memory(long size_in_bits)
{
    unsigned __int64 old_accumulator = BS(this)->bitstream_data.accumulator;
    unsigned __int64 next_accumulator = decode_qword_from_memory();
    long bits_free = 64 - BS(this)->bitstream_data.accumulator_bit_count;
    long bits_from_next_accumulator = size_in_bits - bits_free;
    BS(this)->bitstream_data.current_stream_bit_position += size_in_bits;
    if (static_cast<unsigned long>(bits_from_next_accumulator) >= 64)
    {
        BS(this)->bitstream_data.accumulator = 0;
    }
    else
    {
        BS(this)->bitstream_data.accumulator = left_shift_fast<unsigned __int64>(next_accumulator, bits_from_next_accumulator);
    }
    BS(this)->bitstream_data.accumulator_bit_count = bits_from_next_accumulator;
    unsigned __int64 value_portion_from_old_accumulator = right_shift_fast<unsigned __int64>(old_accumulator, 64 - size_in_bits);
    unsigned __int64 next_value_portion = right_shift_fast<unsigned __int64>(next_accumulator, 64 - bits_from_next_accumulator);
#line 2395
    vassert_tag_debug_untracked_jul_11_2011(2395, (value_portion_from_old_accumulator & static_cast<unsigned long>((1ULL << bits_from_next_accumulator) - 1)) == 0, "(value_portion_from_old_accumulator & MASK(bits_from_next_accumulator)) == 0");
    unsigned __int64 value = value_portion_from_old_accumulator | next_value_portion;
    return value;
}

unsigned long c_bitstream::read_dword_internal(long size_in_bits)
{
#line 2493
    assert_tag_debug_untracked_jul_11_2011(2493, reading());
#line 2494
    assert_tag_debug_untracked_jul_11_2011(2494, size_in_bits <= SIZEOF_BITS(dword));
    unsigned long value = 0;
    long bits_available = 64 - BS(this)->bitstream_data.accumulator_bit_count;
    if (size_in_bits <= bits_available)
    {
        value = static_cast<unsigned long>(right_shift_fast<unsigned __int64>(BS(this)->bitstream_data.accumulator, 64 - size_in_bits));
        BS(this)->bitstream_data.current_stream_bit_position += size_in_bits;
        BS(this)->bitstream_data.accumulator = left_shift_fast<unsigned __int64>(BS(this)->bitstream_data.accumulator, size_in_bits);
        BS(this)->bitstream_data.accumulator_bit_count += size_in_bits;
    }
    else
    {
        value = static_cast<unsigned long>(read_accumulator_from_memory(size_in_bits));
    }
    return value;
}

unsigned __int64 c_bitstream::read_qword_internal(long size_in_bits)
{
#line 2523
    assert_tag_debug_untracked_jul_11_2011(2523, reading());
#line 2524
    assert_tag_debug_untracked_jul_11_2011(2524, size_in_bits <= SIZEOF_BITS(qword));
    unsigned __int64 value = 0;
    long bits_available = 64 - BS(this)->bitstream_data.accumulator_bit_count;
    if (size_in_bits <= bits_available)
    {
        value = right_shift_fast<unsigned __int64>(BS(this)->bitstream_data.accumulator, 64 - size_in_bits);
#line 2534
        assert_tag_debug_untracked_jul_11_2011(2534, size_in_bits>0);
        BS(this)->bitstream_data.current_stream_bit_position += size_in_bits;
        BS(this)->bitstream_data.accumulator = left_shift_safe<unsigned __int64>(BS(this)->bitstream_data.accumulator, size_in_bits);
        BS(this)->bitstream_data.accumulator_bit_count += size_in_bits;
    }
    else
    {
        value = read_accumulator_from_memory(size_in_bits);
    }
    return value;
}

void c_bitstream::finish_writing(long * bits_wasted)
{
#line 350
    assert_tag_debug_untracked_jul_11_2011(350, writing());
#line 355
    vassert_tag_debug_untracked_jul_11_2011(355, !overflowed(), c_string_builder("bitstream overflowed (%d bits > %d max-size), cannot be written successfully", BS(this)->bitstream_data.current_stream_bit_position, left_shift_fast<long>(BS(this)->data_size_bytes, 3)));
    if (static_cast<unsigned long>(BS(this)->bitstream_data.accumulator_bit_count) != 64)
    {
        BS(this)->bitstream_data.accumulator = left_shift_fast<unsigned __int64>(BS(this)->bitstream_data.accumulator, 64 - BS(this)->bitstream_data.accumulator_bit_count);
    }
    encode_qword_to_memory(BS(this)->bitstream_data.accumulator, BS(this)->bitstream_data.accumulator_bit_count);
    BS(this)->bitstream_data.accumulator = 0;
    BS(this)->bitstream_data.accumulator_bit_count = 0;
    BS(this)->data_size_bytes = (BS(this)->bitstream_data.current_memory_bit_position + 8 - 1) / 8;
    BS(this)->data_max = BS(this)->data + BS(this)->data_size_bytes;
    if (BS(this)->data_size_bytes % BS(this)->data_size_alignment != 0)
    {
        BS(this)->data_size_bytes += BS(this)->data_size_alignment - (BS(this)->data_size_bytes % BS(this)->data_size_alignment);
    }
    BS(this)->reading_structure_descriptions = true;
    BS(this)->state = _bitstream_state_write_finished;
    if (bits_wasted != NULL)
    {
        *bits_wasted = (BS(this)->data_size_bytes * 8) - BS(this)->bitstream_data.current_memory_bit_position;
    }
}

void c_bitstream::finish_reading(void)
{
#line 399
    assert_tag_debug_untracked_jul_11_2011(399, reading());
    if (overflowed())
    {
        generate_read_error("finish_reading: bitstream read off the end of the stream (%d bits > %d max-size)",
            BS(this)->bitstream_data.current_memory_bit_position,
            left_shift_fast<long>(BS(this)->data_size_bytes, 3));
    }
    if (BS(this)->bitstream_data.accumulator != 0)
    {
        generate_read_error("finish_reading: bitstream has nonzero data remaining in it (read %d bits of %d max-size)",
            BS(this)->bitstream_data.current_memory_bit_position,
            left_shift_fast<long>(BS(this)->data_size_bytes, 3));
    }
#line 420
    vassert_tag_debug_untracked_jul_11_2011(420, BS(this)->structure_stack_depth==0, "m_structure_stack_depth==0");
    if (BS(this)->reading_structure_descriptions && BS(this)->structure_description_index != BS(this)->structure_description_count)
    {
        generate_read_error("finish_reading: there is still structure not read from the stream (read %d of %d total)",
            BS(this)->structure_description_index,
            BS(this)->structure_description_count);
    }
    BS(this)->state = _bitstream_state_read_finished;
}

void c_bitstream::write_bits_internal(unsigned char const * data, long size_in_bits, e_should_verify_trailing_bits_are_zeroes verify_trailing_zeroes)
{
#line 1696
    assert_tag_debug_untracked_jul_11_2011(1696, writing());
    long bits_remaining = size_in_bits;
    while (static_cast<unsigned long>(bits_remaining) >= 64)
    {
        unsigned __int64 chunk = *reinterpret_cast<unsigned __int64 const *>(data);
        data += 8;
        write_qword_internal(chunk, 64);
        bits_remaining -= 64;
    }
    if (bits_remaining != 0)
    {
        unsigned __int64 value = 0;
        long remaining_chunk_bits = bits_remaining;
        while (remaining_chunk_bits >= 8)
        {
            value = left_shift_fast<unsigned __int64>(value, 8) | *data;
            remaining_chunk_bits -= 8;
            data++;
        }
        if (remaining_chunk_bits != 0)
        {
            if (verify_trailing_zeroes == _verify_trailing_bits_are_zeroes)
            {
            }
            value = left_shift_fast<unsigned __int64>(value, remaining_chunk_bits) | right_shift_fast<unsigned char>(*data, 8 - remaining_chunk_bits);
        }
        write_qword_internal(value, bits_remaining);
    }
}

void c_bitstream::read_bits_internal(unsigned char * data, long size_in_bits)
{
#line 1750
    assert_tag_debug_untracked_jul_11_2011(1750, reading());
    long bits_remaining = size_in_bits;
    while (static_cast<unsigned long>(bits_remaining) >= 64)
    {
        unsigned __int64 chunk = read_qword_internal(64);
        *reinterpret_cast<unsigned __int64 *>(data) = chunk;
        data += 8;
        bits_remaining -= 64;
    }
    if (bits_remaining != 0)
    {
        unsigned __int64 value = left_shift_fast<unsigned __int64>(read_qword_internal(bits_remaining), 64 - bits_remaining);
        while (bits_remaining >= 8)
        {
            *data = static_cast<unsigned char>(right_shift_fast<unsigned __int64>(value, 56));
            value = left_shift_fast<unsigned __int64>(value, 8);
            bits_remaining -= 8;
            data++;
        }
        if (bits_remaining != 0)
        {
            *data = static_cast<unsigned char>(right_shift_fast<unsigned __int64>(value, 56));
        }
    }
}

void c_bitstream::append(c_bitstream const * stream)
{
#line 1795
    vassert_tag_debug_untracked_jul_11_2011(1795, BSC(stream)->state==_bitstream_state_write_finished, "stream->m_state==_bitstream_state_write_finished");
#line 1796
    assert_tag_debug_untracked_jul_11_2011(1796, writing());
    append_structure_descriptions(stream);
    write_bits_internal(BSC(stream)->data, BSC(stream)->bitstream_data.current_memory_bit_position, _verify_trailing_bits_are_zeroes);
    writing_potential_bits(BSC(stream)->bitstream_data.current_memory_bit_position);
    BS(this)->writing_trailing_zero_bits += BSC(stream)->writing_trailing_zero_bits;
    BS(this)->writing_trailing_zero_bytes += BSC(stream)->writing_trailing_zero_bytes;
}

void c_bitstream::dump_structure(void)
{
#line 2142
    vassert_tag_debug_untracked_jul_11_2011(2142, VALID_COUNT(BS(this)->structure_description_count, NUMBEROF(BS(this)->structure_descriptions)), "VALID_COUNT(m_structure_description_count, NUMBEROF(m_structure_descriptions))");
    for (long index = 0; index < BS(this)->structure_description_count; index++)
    {
        generate_event(_event_warning, "networking: %d%s%s %d",
            BS(this)->structure_descriptions[index].depth * 4,
            "",
            BS(this)->structure_descriptions[index].tag,
            BS(this)->structure_descriptions[index].value);
    }
}

void c_bitstream::append_structure_descriptions(c_bitstream const * stream)
{
    long available_count = k_bitstream_maximum_structure_description_count - BS(this)->structure_description_count;
#line 2161
    assert_tag_debug_untracked_jul_11_2011(2161, writing());
    long number_of_descriptions_to_append = BSC(stream)->structure_description_count > available_count ? available_count : BSC(stream)->structure_description_count;
#line 2165
    vassert_tag_debug_untracked_jul_11_2011(2165, VALID_COUNT(BS(this)->structure_description_count + number_of_descriptions_to_append, k_bitstream_maximum_structure_description_count), "VALID_COUNT(m_structure_description_count + number_of_descriptions_to_append, k_bitstream_maximum_structure_count)");
#line 2168
    vassert_tag_debug_untracked_jul_11_2011(2168, BSC(stream)->structure_stack_depth==0, "stream->m_structure_stack_depth==0");
    memcpy(
        &BS(this)->structure_descriptions[BS(this)->structure_description_count],
        BSC(stream)->structure_descriptions,
        number_of_descriptions_to_append * sizeof(s_structure_description));
    for (long index = BS(this)->structure_description_count; index < BS(this)->structure_description_count + number_of_descriptions_to_append; index++)
    {
        BS(this)->structure_descriptions[index].depth += BS(this)->structure_stack_depth;
    }
    BS(this)->structure_description_count += number_of_descriptions_to_append;
    BS(this)->structure_description_index = BS(this)->structure_description_count;
}

void c_bitstream::generate_read_error(char const * format, ...)
{
    char error_message[4096];
    bool should_print = false;
    bool should_halt = false;
    va_list arg_list;
    va_start(arg_list, format);
    cvsnzprintf(error_message, sizeof(error_message), format, arg_list);
    va_end(arg_list);
    if (reading() && read_only_for_consistency())
    {
        should_print = true;
        should_halt = true;
    }
    else if (m_debug_print_errors != NULL)
    {
        should_print = *m_debug_print_errors;
    }
    if (should_print && !g_bitstream_suppress_errors)
    {
        if (should_halt)
        {
#line 2279
            halt_tag_debug_untracked_jul_11_2011(2279, error_message);
        }
        else
        {
            generate_event(_event_warning, "### BITSTREAM ERROR: %s", error_message);
        }
    }
}

void c_bitstream::write_point3d(char const * name, int32_point3d const * point, long axis_encoding_size_in_bits)
{
#line 524
    assert_tag_debug_untracked_jul_11_2011(524, axis_encoding_size_in_bits>=0&&axis_encoding_size_in_bits<=SIZEOF_BITS(point->n[0]));
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(4));
    for (long axis = 0; axis < 3; axis++)
    {
        if (axis_encoding_size_in_bits < 32)
        {
#line 532
            assert_tag_debug_untracked_jul_11_2011(532, point->n[axis] < left_shift_fast(1, axis_encoding_size_in_bits));
        }
        write_dword_internal(point->n[axis], axis_encoding_size_in_bits);
        writing_potential_bits(axis_encoding_size_in_bits);
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(4));
}

void c_bitstream::write_point3d_efficient(char const * name, int32_point3d const * point, int32_point3d const * per_axis_encoding_size_in_bits)
{
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(4));
    for (long axis = 0; axis < 3; axis++)
    {
#line 554
        assert_tag_debug_untracked_jul_11_2011(554, per_axis_encoding_size_in_bits->n[axis]>=0 && per_axis_encoding_size_in_bits->n[axis]<=SIZEOF_BITS(point->n[axis]));
        if (per_axis_encoding_size_in_bits->n[axis] < 32)
        {
#line 558
            assert_tag_debug_untracked_jul_11_2011(558, point->n[axis] < left_shift_fast(1, per_axis_encoding_size_in_bits->n[axis]));
        }
        write_dword_internal(point->n[axis], per_axis_encoding_size_in_bits->n[axis]);
        writing_potential_bits(per_axis_encoding_size_in_bits->n[axis]);
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(4));
}

void c_bitstream::write_string_id(char const * name, long string_id)
{
    write_integer(name, string_id, 32);
}

void c_bitstream::write_secure_address(char const * name, s_transport_secure_address const * address)
{
    long const size_in_bits = SIZEOF_BITS(*address);
#line 1040
    assert_tag_debug_untracked_jul_11_2011(1040, writing());
#line 1041
    assert_tag_debug_untracked_jul_11_2011(1041, address);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(9));
    write_bits_internal(address->data, size_in_bits, _do_not_verify_trailing_bits_are_zeroes);
    writing_potential_bits(size_in_bits);
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(9));
}

void c_bitstream::read_point3d(char const * name, int32_point3d * point, long axis_encoding_size_in_bits)
{
#line 1056
    assert_tag_debug_untracked_jul_11_2011(1056, reading());
#line 1057
    assert_tag_debug_untracked_jul_11_2011(1057, axis_encoding_size_in_bits>=0&&axis_encoding_size_in_bits<=SIZEOF_BITS(point->n[0]));
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(4));
    for (long axis = 0; axis < 3; axis++)
    {
        point->n[axis] = read_dword_internal(axis_encoding_size_in_bits);
        if (axis_encoding_size_in_bits < 32)
        {
#line 1067
            assert_tag_debug_untracked_jul_11_2011(1067, point->n[axis] < left_shift_fast(1, axis_encoding_size_in_bits));
        }
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(4));
}

void c_bitstream::read_point3d_efficient(char const * name, int32_point3d * point, int32_point3d const * per_axis_encoding_size_in_bits)
{
#line 1081
    assert_tag_debug_untracked_jul_11_2011(1081, reading());
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(4));
    for (long axis = 0; axis < 3; axis++)
    {
#line 1089
        assert_tag_debug_untracked_jul_11_2011(1089, per_axis_encoding_size_in_bits->n[axis]>=0 && per_axis_encoding_size_in_bits->n[axis]<=SIZEOF_BITS(point->n[axis]));
        point->n[axis] = read_dword_internal(per_axis_encoding_size_in_bits->n[axis]);
        if (per_axis_encoding_size_in_bits->n[axis] < 32)
        {
#line 1095
            assert_tag_debug_untracked_jul_11_2011(1095, point->n[axis] < left_shift_fast(1, per_axis_encoding_size_in_bits->n[axis]));
        }
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(4));
}

void c_bitstream::read_string_id(char const * name, long * out_string_id)
{
    *out_string_id = read_integer(name, 32);
}

void c_bitstream::read_unit_vector(char const * name, vector3d * value, long size_in_bits)
{
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(12));
    long quantized = read_integer("unit-vector", size_in_bits);
    dequantize_unit_vector3d(quantized, value, size_in_bits);
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(12));
}

void c_bitstream::read_vector(char const * name, vector3d * value, float minimum_magnitude, float maximum_magnitude, long magnitude_size_in_bits, long direction_size_in_bits)
{
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(13));
    if (!read_bool("vector-is-zero"))
    {
        vector3d direction;
        read_unit_vector("direction", &direction, direction_size_in_bits);
        float magnitude = read_logarithmic_quantized_real("magnitude", minimum_magnitude, maximum_magnitude, magnitude_size_in_bits);
        scale_vector3d(&direction, magnitude, value);
    }
    else
    {
        *value = *global_zero_vector3d;
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(13));
}

void c_bitstream::read_secure_address(char const * name, s_transport_secure_address * address)
{
    long const size_in_bits = SIZEOF_BITS(*address);
#line 1463
    assert_tag_debug_untracked_jul_11_2011(1463, reading());
#line 1464
    assert_tag_debug_untracked_jul_11_2011(1464, address);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(9));
    read_bits_internal(address->data, size_in_bits);
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(9));
}

bool c_bitstream::compare_logarithmic_quantized_reals(float a, float b, float min_value, float max_value, long size_in_bits)
{
    return ::compare_logarithmic_quantized_reals(a, b, min_value, max_value, left_shift_fast<int>(1, size_in_bits));
}

bool c_bitstream::compare_unit_vectors(vector3d const * a, vector3d const * b, long size_in_bits)
{
    return compare_quantized_unit_vectors3d(a, b, size_in_bits);
}

void c_bitstream::write_string(char const * name, char const * string, long max_string_size)
{
#line 579
    assert_tag_debug_untracked_jul_11_2011(579, writing());
#line 580
    assert_tag_debug_untracked_jul_11_2011(580, string);
#line 581
    assert_tag_debug_untracked_jul_11_2011(581, max_string_size>0);
#line 582
    vassert_tag_debug_untracked_jul_11_2011(582, csstrnlen(string, max_string_size) < static_cast<unsigned int>(max_string_size), "strnlen(string, max_string_size)<max_string_size");
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(7));
    writing_potential_bytes(1, csstrnlen(string, max_string_size) != 0 ? max_string_size : 1);
    long index;
    for (index = 0; index < max_string_size; index++)
    {
        unsigned char character = string[index];
        write_dword_internal(character, 8);
        if (character == 0)
        {
            break;
        }
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(7));
#line 604
    vassert_tag_debug_untracked_jul_11_2011(604, index < max_string_size, "bitstream::write_string: string was not NULL-terminated!");
}

void c_bitstream::write_string_utf8(char const * name, utf8 const * string, long max_string_size)
{
    char const * char_string = reinterpret_cast<char const *>(string);
#line 618
    assert_tag_debug_untracked_jul_11_2011(618, writing());
#line 619
    assert_tag_debug_untracked_jul_11_2011(619, char_string);
#line 620
    assert_tag_debug_untracked_jul_11_2011(620, max_string_size>0);
#line 621
    vassert_tag_debug_untracked_jul_11_2011(621, csstrnlen(char_string, max_string_size) < static_cast<unsigned int>(max_string_size), "strnlen(char_string, max_string_size)<max_string_size");
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(7));
    writing_potential_bits(8, csstrnlen(char_string, max_string_size) != 0 ? max_string_size : 1);
    long index;
    for (index = 0; index < max_string_size; index++)
    {
        unsigned char character = char_string[index];
        write_dword_internal(character, 8);
        if (character == 0)
        {
            break;
        }
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(7));
#line 643
    vassert_tag_debug_untracked_jul_11_2011(643, index < max_string_size, "bitstream::write_string_utf8: string was not NULL-terminated!");
}

void c_bitstream::write_string_wchar(char const * name, wchar_t const * string, long max_string_size)
{
#line 656
    assert_tag_debug_untracked_jul_11_2011(656, writing());
#line 657
    assert_tag_debug_untracked_jul_11_2011(657, string);
#line 658
    assert_tag_debug_untracked_jul_11_2011(658, max_string_size>0);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(8));
    writing_potential_bytes(2, ustrnlen(string, max_string_size) != 0 ? max_string_size : 1);
    long index;
    for (index = 0; index < max_string_size; index++)
    {
        wchar_t character = string[index];
        write_dword_internal(character, 16);
        if (character == 0)
        {
            break;
        }
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(8));
#line 680
    vassert_tag_debug_untracked_jul_11_2011(680, index < max_string_size, "bitstream::write_string_wchar: string was not NULL-terminated!");
}

void c_bitstream::write_quantized_real(char const * name, float value, float min_value, float max_value, long size_in_bits, bool exact_midpoint, bool exact_endpoints)
{
#line 886
    assert_tag_debug_untracked_jul_11_2011(886, writing());
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(10));
    if (exact_midpoint)
    {
        push_structure_internal("exact_midpoint_real", NONE, 0, static_cast<e_bitstream_value_type>(10));
    }
    if (exact_endpoints)
    {
        push_structure_internal("exact_endpoints_real", NONE, 0, static_cast<e_bitstream_value_type>(10));
    }
    long quantized_value = quantize_real(value, min_value, max_value, left_shift_fast<int>(1, size_in_bits), exact_midpoint, exact_endpoints);
    write_dword_internal(quantized_value, size_in_bits);
    writing_potential_bits(size_in_bits);
    if (exact_endpoints)
    {
        pop_structure_internal("exact_endpoints_real", NONE, static_cast<e_bitstream_value_type>(10));
    }
    if (exact_midpoint)
    {
        pop_structure_internal("exact_midpoint_real", NONE, static_cast<e_bitstream_value_type>(10));
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(10));
}

void c_bitstream::write_logarithmic_quantized_real(char const * name, float value, float min_value, float max_value, long size_in_bits)
{
#line 932
    assert_tag_debug_untracked_jul_11_2011(932, writing());
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(11));
    long quantized_value = quantize_real_logarithmic(value, min_value, max_value, left_shift_fast<int>(1, size_in_bits));
    write_dword_internal(quantized_value, size_in_bits);
    writing_potential_bits(size_in_bits);
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(11));
}

void c_bitstream::write_unit_vector(char const * name, vector3d const * value, long size_in_bits)
{
#line 952
    vassert_tag_debug_untracked_jul_11_2011(952, valid_real_normal3d(value), c_string_builder("%s: assert_valid_real_normal3d(%f, %f, %f)", "value", value->i, value->j, value->k));
    long quantized = quantize_unit_vector3d(value, size_in_bits);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(12));
    write_integer("unit-vector", quantized, size_in_bits);
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(12));
}

void c_bitstream::write_vector(char const * name, vector3d const * vector, float minimum_magnitude, float maximum_magnitude, long magnitude_size_in_bits, long direction_size_in_bits)
{
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(13));
#line 976
    assert_tag_debug_untracked_jul_11_2011(976, magnitude_size_in_bits>0);
    vector3d direction = *vector;
    real magnitude = normalize3d(&direction);
    real min_bound = minimum_magnitude * (1.0f - k_real_epsilon);
    real maximum_bound = maximum_magnitude * (1.0f + k_real_epsilon);
#line 991
    vassert_tag_debug_untracked_jul_11_2011(991, magnitude < maximum_bound, "magnitude<generous_magnitude_bounds.max");
    magnitude = real_min(magnitude, maximum_magnitude);
    if (magnitude >= min_bound)
    {
        magnitude = real_max(magnitude, minimum_magnitude);
    }
    if (magnitude >= minimum_magnitude)
    {
        write_bool("vector-is-zero", false);
        write_unit_vector("direction", &direction, direction_size_in_bits);
        write_logarithmic_quantized_real("magnitude", magnitude, minimum_magnitude, maximum_magnitude, magnitude_size_in_bits);
    }
    else
    {
        write_bool("vector-is-zero", true);
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(13));
}

void c_bitstream::read_string(char const * name, char * string, long max_string_size)
{
#line 1112
    assert_tag_debug_untracked_jul_11_2011(1112, reading());
#line 1113
    assert_tag_debug_untracked_jul_11_2011(1113, string);
#line 1114
    assert_tag_debug_untracked_jul_11_2011(1114, max_string_size>0);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(7));
    long index;
    for (index = 0; index < max_string_size; index++)
    {
        string[index] = static_cast<char>(read_dword_internal(8));
        if (string[index] == '\0')
        {
            break;
        }
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(7));
    if (index >= max_string_size)
    {
        string[max_string_size - 1] = '\0';
        if (BS(this)->data_is_untrusted)
        {
        }
        else if (error_occurred())
        {
        }
        else
        {
            generate_read_error("reading string '%s': string appears to be corrupt (size > %d)", name, max_string_size);
        }
        BS(this)->error_occurred = true;
    }
}

void c_bitstream::read_string_utf8(char const * name, utf8 * string, long max_string_size)
{
    char * char_string = reinterpret_cast<char *>(string);
#line 1167
    assert_tag_debug_untracked_jul_11_2011(1167, reading());
#line 1168
    assert_tag_debug_untracked_jul_11_2011(1168, char_string);
#line 1169
    assert_tag_debug_untracked_jul_11_2011(1169, max_string_size>0);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(7));
    long index;
    for (index = 0; index < max_string_size; index++)
    {
        char_string[index] = static_cast<char>(read_dword_internal(8));
        if (char_string[index] == '\0')
        {
            break;
        }
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(7));
    if (index >= max_string_size)
    {
        char_string[max_string_size - 1] = '\0';
        if (BS(this)->data_is_untrusted)
        {
        }
        else if (error_occurred())
        {
        }
        else
        {
            generate_read_error("reading utf8 string '%s': string appears to be corrupt (size > %d)", name, max_string_size);
        }
        BS(this)->error_occurred = true;
    }
}

void c_bitstream::read_string_wchar(char const * name, wchar_t * string, long max_string_size)
{
#line 1220
    assert_tag_debug_untracked_jul_11_2011(1220, reading());
#line 1221
    assert_tag_debug_untracked_jul_11_2011(1221, string);
#line 1222
    assert_tag_debug_untracked_jul_11_2011(1222, max_string_size>0);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(8));
    long index;
    for (index = 0; index < max_string_size; index++)
    {
        string[index] = static_cast<wchar_t>(read_dword_internal(16));
        if (string[index] == 0)
        {
            break;
        }
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(8));
    if (index >= max_string_size)
    {
        string[max_string_size - 1] = 0;
        if (BS(this)->data_is_untrusted)
        {
        }
        else if (error_occurred())
        {
        }
        else
        {
            generate_read_error("reading wchar string '%s': string appears to be corrupt (size > %d)", name, max_string_size);
        }
        BS(this)->error_occurred = true;
    }
}

float c_bitstream::read_quantized_real(char const * name, float min_value, float max_value, long size_in_bits, bool exact_midpoint, bool exact_endpoints)
{
#line 1353
    assert_tag_debug_untracked_jul_11_2011(1353, reading());
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(10));
    if (exact_midpoint)
    {
        push_structure_internal("exact_midpoint_real", NONE, 0, static_cast<e_bitstream_value_type>(10));
    }
    if (exact_endpoints)
    {
        push_structure_internal("exact_endpoints_real", NONE, 0, static_cast<e_bitstream_value_type>(10));
    }
    long quantized_value = read_dword_internal(size_in_bits);
    float decoded_value = dequantize_real(quantized_value, min_value, max_value, left_shift_fast<int>(1, size_in_bits), exact_midpoint, exact_endpoints);
#line 1375
    assert_tag_debug_untracked_jul_11_2011(1375, decoded_value>=min_value && decoded_value<=max_value);
    if (exact_endpoints)
    {
        pop_structure_internal("exact_endpoints_real", NONE, static_cast<e_bitstream_value_type>(10));
    }
    if (exact_midpoint)
    {
        pop_structure_internal("exact_midpoint_real", NONE, static_cast<e_bitstream_value_type>(10));
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(10));
    return decoded_value;
}

float c_bitstream::read_logarithmic_quantized_real(char const * name, float min_value, float max_value, long size_in_bits)
{
#line 1400
    assert_tag_debug_untracked_jul_11_2011(1400, reading());
#line 1401
    assert_tag_debug_untracked_jul_11_2011(1401, size_in_bits>0);
#line 1402
    assert_tag_debug_untracked_jul_11_2011(1402, max_value>min_value);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(11));
    long quantized_value = read_dword_internal(size_in_bits);
    float decoded_value = dequantize_real_logarithmic(quantized_value, min_value, max_value, left_shift_fast<int>(1, size_in_bits));
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(11));
    return decoded_value;
}

void c_bitstream::pop_position(bool reset_to_popped_position)
{
#line 201
    assert_tag_debug_untracked_jul_11_2011(201, reading() || writing());
#line 204
    vassert_tag_debug_untracked_jul_11_2011(204, BS(this)->position_stack_depth > 0, "m_position_stack_depth>0");
    BS(this)->position_stack_depth--;
    long stored_memory_bit_position = BS(this)->position_stack[BS(this)->position_stack_depth].current_memory_bit_position;
    long stored_structure_description_position = BS(this)->position_stack[BS(this)->position_stack_depth].potential_bit_count;
    long stored_structure_stack_position = BS(this)->position_stack[BS(this)->position_stack_depth].value_count;
    if (reset_to_popped_position)
    {
        if (writing())
        {
#line 222
            vassert_tag_debug_untracked_jul_11_2011(222, stored_structure_description_position <= BS(this)->structure_description_count, "stored_structure_description_position<=m_structure_description_count");
            BS(this)->structure_description_count = stored_structure_description_position;
#line 227
            vassert_tag_debug_untracked_jul_11_2011(227, stored_memory_bit_position <= BS(this)->bitstream_data.current_memory_bit_position, "stored_memory_bit_position<=m_bitstream_data.current_memory_bit_position");
        }
        BS(this)->bitstream_data = BS(this)->position_stack[BS(this)->position_stack_depth];
#line 234
        vassert_tag_debug_untracked_jul_11_2011(234, stored_structure_description_position <= BS(this)->structure_description_index, "stored_structure_description_position<=m_structure_description_position");
        BS(this)->structure_description_index = stored_structure_description_position;
#line 237
        vassert_tag_debug_untracked_jul_11_2011(237, stored_structure_stack_position <= BS(this)->structure_stack_depth, "stored_structure_stack_position<=m_structure_stack_depth");
        BS(this)->structure_stack_depth = stored_structure_stack_position;
    }
}

void c_bitstream::axes_compute_reference_internal(vector3d const * up, vector3d * forward_reference, vector3d * left_reference)
{
#line 764
    assert_tag_debug_untracked_jul_11_2011(764, up);
#line 765
    assert_tag_debug_untracked_jul_11_2011(765, forward_reference);
#line 766
    assert_tag_debug_untracked_jul_11_2011(766, left_reference);
#line 767
    vassert_tag_debug_untracked_jul_11_2011(767, valid_real_normal3d(up), c_string_builder("%s: assert_valid_real_normal3d(%f, %f, %f)", "up", up->i, up->j, up->k));
    float forward_dot = dot_product3d(up, global_forward3d);
    float dot_left = dot_product3d(up, global_left3d);
    if (fabs(forward_dot) < fabs(dot_left))
    {
        cross_product3d(up, global_forward3d, forward_reference);
    }
    else
    {
        cross_product3d(global_left3d, up, forward_reference);
    }
    float forward_magnitude = normalize3d(forward_reference);
#line 793
    assert_tag_debug_untracked_jul_11_2011(793, forward_magnitude>k_real_epsilon);
    cross_product3d(up, forward_reference, left_reference);
    float left_magnitude = normalize3d(left_reference);
#line 797
    assert_tag_debug_untracked_jul_11_2011(797, left_magnitude>k_real_epsilon);
#line 800
    vassert_tag_debug_untracked_jul_11_2011(800, valid_real_vector3d_axes3(forward_reference, left_reference, up),
        c_string_builder("%s, %s, %s: assert_valid_real_vector3d_axes3(%f, %f, %f / %f, %f, %f / %f, %f, %f)",
            "forward_reference", "left_reference", "up",
            forward_reference->i, forward_reference->j, forward_reference->k,
            up->i, up->j, up->k,
            left_reference->i, left_reference->j, left_reference->k));
}

float c_bitstream::axes_to_angle_internal(vector3d const * forward, vector3d const * up)
{
    vector3d forward_reference;
    vector3d left_reference;
    axes_compute_reference_internal(up, &forward_reference, &left_reference);
    float forward_projection = dot_product3d(&forward_reference, forward);
    float left_projection = dot_product3d(&left_reference, forward);
    float result = arctangent(left_projection, forward_projection);
    return result;
}

void c_bitstream::angle_to_axes_internal(vector3d const * up, float angle, vector3d * forward)
{
#line 838
    assert_tag_debug_untracked_jul_11_2011(838, up);
#line 839
    assert_tag_debug_untracked_jul_11_2011(839, forward);
    vector3d forward_reference;
    vector3d left_reference;
    axes_compute_reference_internal(up, &forward_reference, &left_reference);
    *forward = forward_reference;
    float sine = 0.0f;
    float cosine = 0.0f;
    if (angle == k_pi || angle == -k_pi)
    {
        sine = 0.0f;
        cosine = -1.0f;
    }
    else
    {
        sine = sin(angle);
        cosine = cos(angle);
    }
    rotate_vector_about_axis(forward, up, sine, cosine);
    normalize3d(forward);
#line 869
    assert_tag_debug_untracked_jul_11_2011(869, valid_real_vector3d_axes2(forward, up));
}

bool c_bitstream::compare_vectors(vector3d const * vector1, vector3d const * vector2, float min_magnitude, float max_magnitude, long magnitude_size_in_bits, long direction_size_in_bits)
{
    bool comparison_equal = false;
#line 1520
    assert_tag_debug_untracked_jul_11_2011(1520, vector1);
#line 1521
    assert_tag_debug_untracked_jul_11_2011(1521, vector2);
    vector3d unit_vector1 = *vector1;
    vector3d dir2 = *vector2;
    float magnitude1 = normalize3d(&unit_vector1);
    float magnitude2 = normalize3d(&dir2);
    bool is_zero_vector1 = (magnitude1 == 0.0f);
    bool is_zero2 = (magnitude2 == 0.0f);
    if (is_zero_vector1 && is_zero2)
    {
        comparison_equal = true;
    }
    else
    {
#line 1544
        vassert_tag_debug_untracked_jul_11_2011(1544, magnitude1 >= min_magnitude - 0.0001f && magnitude1 <= max_magnitude + 0.0001f, "IN_RANGE_INCLUSIVE(magnitude1, min_magnitude-k_real_epsilon, max_magnitude+k_real_epsilon)");
#line 1545
        vassert_tag_debug_untracked_jul_11_2011(1545, magnitude2 >= min_magnitude - 0.0001f && magnitude2 <= max_magnitude + 0.0001f, "IN_RANGE_INCLUSIVE(magnitude2, min_magnitude-k_real_epsilon, max_magnitude+k_real_epsilon)");
        magnitude1 = real_pin(magnitude1, min_magnitude, max_magnitude);
        magnitude2 = real_pin(magnitude2, min_magnitude, max_magnitude);
        bool pin_zero1 = (!is_zero_vector1 && compare_logarithmic_quantized_reals(magnitude1, min_magnitude, min_magnitude, max_magnitude, magnitude_size_in_bits));
        bool zero_pin2 = (!is_zero2 && compare_logarithmic_quantized_reals(magnitude2, min_magnitude, min_magnitude, max_magnitude, magnitude_size_in_bits));
        if ((is_zero_vector1 && !zero_pin2) || (is_zero2 && !pin_zero1))
        {
        }
        else
        {
            comparison_equal = compare_unit_vectors(&unit_vector1, &dir2, direction_size_in_bits);
            comparison_equal = comparison_equal && compare_logarithmic_quantized_reals(magnitude1, magnitude2, min_magnitude, max_magnitude, magnitude_size_in_bits);
        }
    }
    return comparison_equal;
}

bool c_bitstream::compare_axes(long forward_bits, long up_bits, vector3d const * forward1, vector3d const * up1, vector3d const * forward2, vector3d const * up2)
{
    bool equal = false;
    if (compare_quantized_unit_vectors3d(up1, up2, up_bits))
    {
        vector3d quantized_up;
        if (realcmp(up1->i, global_up3d->i) &&
            realcmp(up1->j, global_up3d->j) &&
            realcmp(up1->k, global_up3d->k))
        {
            quantized_up = *global_up3d;
        }
        else
        {
            long quantized_up_index = quantize_unit_vector3d(up1, up_bits);
            dequantize_unit_vector3d(quantized_up_index, &quantized_up, up_bits);
        }
        float angle1 = axes_to_angle_internal(forward1, &quantized_up);
        float angle2 = axes_to_angle_internal(forward2, &quantized_up);
        equal = compare_quantized_reals(angle1, angle2, -k_pi, k_pi, forward_bits, false, false, true);
    }
    return equal;
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\math\\real_math.inl"

long quantize_real_logarithmic(float value, float min_value, float max_value, long quantized_value_count)
{
#line 2716
    assert_tag_debug_untracked_jul_11_2011(2716, quantized_value_count>=2);
#line 2717
    assert_tag_debug_untracked_jul_11_2011(2717, max_value>min_value);
#line 2718
    assert_tag_debug_untracked_jul_11_2011(2718, value<=max_value);
#line 2719
    assert_tag_debug_untracked_jul_11_2011(2719, value>=min_value);
    float offset = 1.0f - min_value;
    float log_max = logf(max_value + offset);
    float log_min = 0.0f;
    float log_value = logf(value + offset);
    long quantized_value = quantize_real_fast3<false, false>(log_value, log_min, log_max, quantized_value_count);
    return quantized_value;
}

float dequantize_real_logarithmic(long quantized_value, float min_value, float max_value, long step_count)
{
    long step_max = step_count - 1;
    float log_offset = 1.0f - min_value;
#line 2790
    vassert_tag_debug_untracked_jul_11_2011(2790, step_max > 0, "step_count>0");
    float result;
    if (quantized_value == 0)
    {
        result = min_value;
    }
    else if (quantized_value >= step_max)
    {
        result = max_value;
    }
    else
    {
        float log_min = 0.0f;
        float log_max = logf(max_value + log_offset);
        float log_value = dequantize_real(quantized_value, log_min, log_max, step_count, false, false);
        result = expf(log_value) - log_offset;
    }
#line 2812
    vassert_tag_debug_untracked_jul_11_2011(2812, result>=min_value && result<=max_value, "decoded_value>=min_value && decoded_value<=max_value");
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

void c_bitstream::write_string_alphanumeric(char const * name, wchar_t const * string, long max_string_size)
{
    enum { k_alphanumeric_packed_bits = 7 };
#line 695
    assert_tag_debug_untracked_jul_11_2011(695, writing());
#line 696
    assert_tag_debug_untracked_jul_11_2011(696, string);
#line 697
    assert_tag_debug_untracked_jul_11_2011(697, max_string_size>0);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(8));
    writing_potential_bits(k_alphanumeric_packed_bits, ustrnlen(string, max_string_size) != 0 ? max_string_size : 1);
    long index;
    long base_offset;
    unsigned long range_index;
    if (is_alphanumeric(string, max_string_size))
    {
        for (index = 0; index < max_string_size; index++)
        {
            wchar_t character = string[index];
            base_offset = 0;
            for (range_index = 0; range_index < NUMBEROF(k_alphanumeric_ranges); range_index++)
            {
                if (character >= k_alphanumeric_ranges[range_index][0] && character <= k_alphanumeric_ranges[range_index][1])
                {
                    character = static_cast<wchar_t>(base_offset + character - k_alphanumeric_ranges[range_index][0]);
                    break;
                }
                base_offset += (k_alphanumeric_ranges[range_index][1] - k_alphanumeric_ranges[range_index][0]) + 1;
            }
#line 726
            assert_tag_debug_untracked_jul_11_2011(726, character < left_shift_fast(1, k_alphanumeric_packed_bits));
            write_dword_internal(character, k_alphanumeric_packed_bits);
            if (character == 0)
            {
                break;
            }
        }
    }
    else
    {
        generate_event(_event_warning, "bitstream::write_string_alphanumeric: string contains unhandled characters [%ls]", string);
        index = 0;
        write_dword_internal(0, k_alphanumeric_packed_bits);
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(8));
#line 744
    vassert_tag_debug_untracked_jul_11_2011(744, index < max_string_size, "bitstream::write_string_alphanumeric: string was not NULL-terminated!");
}

void c_bitstream::read_string_alphanumeric(char const * name, wchar_t * string, long max_string_size)
{
    enum { k_alphanumeric_packed_bits = 7 };
#line 1275
    assert_tag_debug_untracked_jul_11_2011(1275, reading());
#line 1276
    assert_tag_debug_untracked_jul_11_2011(1276, string);
#line 1277
    assert_tag_debug_untracked_jul_11_2011(1277, max_string_size>0);
    push_structure_internal(name, NONE, 0, static_cast<e_bitstream_value_type>(8));
    long index;
    long base_offset;
    unsigned long range_index;
    for (index = 0; index < max_string_size; index++)
    {
        wchar_t character = static_cast<wchar_t>(read_dword_internal(k_alphanumeric_packed_bits));
        base_offset = 0;
        for (range_index = 0; range_index < NUMBEROF(k_alphanumeric_ranges); range_index++)
        {
            if (character - base_offset < (k_alphanumeric_ranges[range_index][1] - k_alphanumeric_ranges[range_index][0]) + 1)
            {
                character = static_cast<wchar_t>((character - base_offset) + k_alphanumeric_ranges[range_index][0]);
                break;
            }
            base_offset += (k_alphanumeric_ranges[range_index][1] - k_alphanumeric_ranges[range_index][0]) + 1;
        }
        string[index] = character;
        if (string[index] == 0)
        {
            break;
        }
    }
    pop_structure_internal(name, NONE, static_cast<e_bitstream_value_type>(8));
    if (index >= max_string_size)
    {
        string[max_string_size - 1] = 0;
        if (BS(this)->data_is_untrusted)
        {
        }
        else if (error_occurred())
        {
        }
        else
        {
            generate_read_error("reading alphanumeric string '%s': string appears to be corrupt (size > %d)", name, max_string_size);
        }
        BS(this)->error_occurred = true;
    }
}

void bitstream_test(void)
{
    unsigned char input_header[32];
    unsigned char footer_input[32];
    c_bitstream bitstream;
    unsigned char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    for (long header_bits = 0; header_bits <= 64; header_bits++)
    {
        for (long footer_bits = 0; footer_bits <= 64; footer_bits++)
        {
            for (long header_byte = 0xF0; header_byte < 0x100; header_byte++)
            {
                for (long footer_byte = 0xF0; footer_byte < 0x100; footer_byte++)
                {
                    for (long payload_value = 0; payload_value < 64; payload_value++)
                    {
                        bitstream.set_data(buffer, sizeof(buffer));
                        bitstream.begin_writing(1);
                        memset(input_header, header_byte, sizeof(input_header));
                        memset(footer_input, footer_byte, sizeof(footer_input));
                        bitstream.write_raw_data("raw_data_header", input_header, header_bits);
                        bitstream.write_integer("payload", payload_value, 6);
                        bitstream.write_raw_data("raw_data_footer", footer_input, footer_bits);
                        bitstream.finish_writing(NULL);
                        bitstream.begin_consistency_check();
                        unsigned char header_out[32];
                        bitstream.read_raw_data("raw_data_header", header_out, header_bits);
                        long payload_value_check = bitstream.read_integer("payload", 6);
                        unsigned char ftr_out[32];
                        bitstream.read_raw_data("raw_data_footer", ftr_out, footer_bits);
#line 2745
                        assert_tag_debug_untracked_jul_11_2011(2745, payload_value==payload_value_check);
                        bitstream.finish_consistency_check();
                    }
                }
            }
        }
    }
}

void c_bitstream::push_structure_internal(char const * block_name, long value, unsigned long flags, e_bitstream_value_type value_type)
{
    if (writing())
    {
#line 1849
        vassert_tag_debug_untracked_jul_11_2011(1849, VALID_INDEX(BS(this)->structure_stack_depth, 16), "VALID_INDEX(m_structure_stack_depth, k_bitstream_maximum_structure_stack_size)");
        BS(this)->structure_stack[BS(this)->structure_stack_depth].structure_description_index = BS(this)->structure_description_count;
        BS(this)->structure_stack[BS(this)->structure_stack_depth].bit_position = BS(this)->bitstream_data.current_stream_bit_position;
        if (BS(this)->structure_description_count < k_bitstream_maximum_structure_description_count)
        {
#line 1856
            vassert_tag_debug_untracked_jul_11_2011(1856, BS(this)->structure_description_count >= 0, "m_structure_description_count >= 0");
            BS(this)->structure_descriptions[BS(this)->structure_description_count].tag = reinterpret_cast<unsigned long>(block_name);
            BS(this)->structure_descriptions[BS(this)->structure_description_count].flags = value;
            BS(this)->structure_descriptions[BS(this)->structure_description_count].value_count_or_bits = static_cast<unsigned short>(flags);
            BS(this)->structure_descriptions[BS(this)->structure_description_count].type = static_cast<unsigned short>(value_type);
            BS(this)->structure_descriptions[BS(this)->structure_description_count].depth = static_cast<unsigned short>(BS(this)->structure_stack_depth);
            BS(this)->structure_description_count++;
            if (BS(this)->structure_description_count == k_bitstream_maximum_structure_description_count)
            {
                static long warning_count = 0;
                if (warning_count++ < 1)
                {
                    generate_event(_event_warning, "### BITSTREAM WARNING: structure description limit reached (it should be increased)");
                }
            }
        }
        BS(this)->structure_description_index = BS(this)->structure_description_count;
        BS(this)->structure_stack_depth++;
    }
    else if (reading() && BS(this)->reading_structure_descriptions)
    {
        bool has_error = error_occurred();
        char message[1024];
        if (!has_error)
        {
            if (BS(this)->assume_next_structure_is_correct && BS(this)->structure_description_index < BS(this)->structure_description_count)
            {
                BS(this)->assume_next_structure_is_correct = false;
                do
                {
                    bool matches = (reinterpret_cast<char const *>(BS(this)->structure_descriptions[BS(this)->structure_description_index].tag) == block_name ||
                        strcmp(reinterpret_cast<char const *>(BS(this)->structure_descriptions[BS(this)->structure_description_index].tag), block_name) == 0);
                    if (BS(this)->structure_description_index == BS(this)->structure_description_count || matches)
                    {
                        break;
                    }
                    BS(this)->structure_description_index++;
                } while (true);
            }
            if (BS(this)->structure_description_index == BS(this)->structure_description_count &&
                BS(this)->structure_description_count < k_bitstream_maximum_structure_description_count)
            {
                csnzprintf(message, sizeof(message), "structure mismatch: pushing '%s' but no more structure in stream exists", block_name);
                has_error = true;
            }
            if (BS(this)->structure_description_index < BS(this)->structure_description_count)
            {
#line 1915
                vassert_tag_debug_untracked_jul_11_2011(1915, VALID_INDEX(BS(this)->structure_description_index, NUMBEROF(BS(this)->structure_descriptions)), "VALID_INDEX(m_structure_description_position, NUMBEROF(m_structure_descriptions))");
                if (reinterpret_cast<char const *>(BS(this)->structure_descriptions[BS(this)->structure_description_index].tag) != block_name &&
                    strcmp(reinterpret_cast<char const *>(BS(this)->structure_descriptions[BS(this)->structure_description_index].tag), block_name) != 0)
                {
                    csnzprintf(message, sizeof(message), "structure mismatch: pushing '%s' but expected '%s'",
                        block_name,
                        reinterpret_cast<char const *>(BS(this)->structure_descriptions[BS(this)->structure_description_index].tag));
                    has_error = true;
                }
                if (static_cast<e_bitstream_value_type>(BS(this)->structure_descriptions[BS(this)->structure_description_index].type) != value_type)
                {
                    csnzprintf(message, sizeof(message), "reading '%s' %s: value type mismatch (actually '%s' %s)",
                        block_name,
                        value_type_to_string(value_type),
                        reinterpret_cast<char const *>(BS(this)->structure_descriptions[BS(this)->structure_description_index].tag),
                        value_type_to_string(static_cast<e_bitstream_value_type>(BS(this)->structure_descriptions[BS(this)->structure_description_index].type)));
                    has_error = true;
                }
            }
        }
        if (has_error)
        {
            if (error_occurred())
            {
            }
            else
            {
                generate_read_error("read-back error: %s", message);
            }
            BS(this)->structure_error_occurred = true;
        }
#line 1954
        vassert_tag_debug_untracked_jul_11_2011(1954, BS(this)->structure_stack_depth < 16, "m_structure_stack_depth<k_bitstream_maximum_structure_stack_size");
        BS(this)->structure_stack[BS(this)->structure_stack_depth].structure_description_index = BS(this)->structure_description_index;
        BS(this)->structure_stack[BS(this)->structure_stack_depth].bit_position = BS(this)->bitstream_data.current_stream_bit_position;
        BS(this)->structure_stack_depth++;
        if (BS(this)->structure_description_index < BS(this)->structure_description_count)
        {
            BS(this)->structure_description_index++;
        }
    }
}

void c_bitstream::pop_structure_internal(char const * block_name, long value, e_bitstream_value_type value_type)
{
    if (writing())
    {
#line 1978
        vassert_tag_debug_untracked_jul_11_2011(1978, BS(this)->structure_stack_depth > 0 && BS(this)->structure_stack_depth <= NUMBEROF(BS(this)->structure_stack), "m_structure_stack_depth>0 && m_structure_stack_depth <= NUMBEROF(m_structure_stack)");
        BS(this)->structure_stack_depth--;
        long structure_description_index = BS(this)->structure_stack[BS(this)->structure_stack_depth].structure_description_index;
        long start_bit_position = BS(this)->structure_stack[BS(this)->structure_stack_depth].bit_position;
#line 1983
        vassert_tag_debug_untracked_jul_11_2011(1983, structure_description_index <= k_bitstream_maximum_structure_description_count, "structure_description_index<=k_bitstream_maximum_structure_count");
        unsigned long size_bits = BS(this)->bitstream_data.current_stream_bit_position >= start_bit_position
            ? BS(this)->bitstream_data.current_stream_bit_position - start_bit_position
            : 0;
        if (structure_description_index < k_bitstream_maximum_structure_description_count)
        {
#line 1989
            vassert_tag_debug_untracked_jul_11_2011(1989, BS(this)->bitstream_data.current_stream_bit_position >= start_bit_position, "m_bitstream_data.current_stream_bit_position>=start_bit_position");
#line 1990
            vassert_tag_debug_untracked_jul_11_2011(1990, structure_description_index >= 0, "structure_description_index >= 0");
#line 1994
            vassert_tag_debug_untracked_jul_11_2011(1994, reinterpret_cast<char const *>(BS(this)->structure_descriptions[structure_description_index].tag) == block_name || strcmp(reinterpret_cast<char const *>(BS(this)->structure_descriptions[structure_description_index].tag), block_name) == 0, "m_structure_descriptions[structure_description_index].block_name==block_name || strcmp(m_structure_descriptions[structure_description_index].block_name, block_name)==0");
#line 1997
            vassert_tag_debug_untracked_jul_11_2011(1997, static_cast<e_bitstream_value_type>(BS(this)->structure_descriptions[structure_description_index].type) == value_type, "(e_bitstream_value_type) m_structure_descriptions[structure_description_index].value_type==value_type");
#line 1999
            vassert_tag_debug_untracked_jul_11_2011(1999, size_bits < left_shift_fast<int>(1, 20), "size_bits<left_shift_fast(1, k_bitstream_structure_description_size_bits)");
            BS(this)->structure_descriptions[structure_description_index].value = size_bits;
        }
    }
    else if (reading() && BS(this)->reading_structure_descriptions)
    {
        bool error_state = error_occurred();
        char error_message[1024];
#line 2019
        vassert_tag_debug_untracked_jul_11_2011(2019, BS(this)->structure_stack_depth > 0, "m_structure_stack_depth>0");
        BS(this)->structure_stack_depth--;
        long entry_index = BS(this)->structure_stack[BS(this)->structure_stack_depth].structure_description_index;
        long start_bit_position = BS(this)->structure_stack[BS(this)->structure_stack_depth].bit_position;
#line 2024
        vassert_tag_debug_untracked_jul_11_2011(2024, entry_index <= k_bitstream_maximum_structure_description_count, "structure_description_index<=k_bitstream_maximum_structure_count");
        unsigned long structure_bits = BS(this)->bitstream_data.current_stream_bit_position >= start_bit_position
            ? BS(this)->bitstream_data.current_stream_bit_position - start_bit_position
            : 0;
        if (!error_state && entry_index < k_bitstream_maximum_structure_description_count)
        {
#line 2032
            vassert_tag_debug_untracked_jul_11_2011(2032, BS(this)->bitstream_data.current_stream_bit_position >= start_bit_position, "m_bitstream_data.current_stream_bit_position>=start_bit_position");
#line 2036
            vassert_tag_debug_untracked_jul_11_2011(2036, reinterpret_cast<char const *>(BS(this)->structure_descriptions[entry_index].tag) == block_name || strcmp(reinterpret_cast<char const *>(BS(this)->structure_descriptions[entry_index].tag), block_name) == 0, "m_structure_descriptions[structure_description_index].block_name == block_name || strcmp(m_structure_descriptions[structure_description_index].block_name, block_name)==0");
#line 2039
            vassert_tag_debug_untracked_jul_11_2011(2039, static_cast<e_bitstream_value_type>(BS(this)->structure_descriptions[entry_index].type) == value_type, "(e_bitstream_value_type) m_structure_descriptions[structure_description_index].value_type==value_type");
#line 2041
            vassert_tag_debug_untracked_jul_11_2011(2041, structure_bits < left_shift_fast<int>(1, 20), "size_bits<left_shift_fast(1, k_bitstream_structure_description_size_bits)");
            if (BS(this)->structure_descriptions[entry_index].value != structure_bits)
            {
                csnzprintf(error_message, sizeof(error_message), "structure mismatch: popping '%s' with %d bits used but expected %d bits used",
                    block_name,
                    structure_bits,
                    BS(this)->structure_descriptions[entry_index].value);
                error_state = true;
            }
        }
        if (error_state)
        {
            if (error_occurred())
            {
            }
            else
            {
                generate_read_error("read-back error: %s", error_message);
            }
        }
    }
}
