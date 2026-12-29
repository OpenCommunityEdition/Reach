#ifndef __BITSTREAM_H__
#define __BITSTREAM_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"

// The original asserts used __FILE__, so the separators follow the spelling of each unit's #include.
#ifndef BITSTREAM_H_INCLUDE_PATH
#define BITSTREAM_H_INCLUDE_PATH "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\bitstream.h"
#endif

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ BITSTREAM_H_INCLUDE_PATH

/* ---------- constants */

#define BITSTREAM_BIT_COUNT_FOR_MAX(k_max) \
    ((k_max) <= 2 ? 1 : \
    ((k_max) <= 4 ? 2 : \
    ((k_max) <= 8 ? 3 : \
    ((k_max) <= 16 ? 4 : \
    ((k_max) <= 32 ? 5 : \
    ((k_max) <= 64 ? 6 : \
    ((k_max) <= 128 ? 7 : \
    ((k_max) <= 256 ? 8 : \
    ((k_max) <= 512 ? 9 : \
    ((k_max) <= 1024 ? 10 : \
    ((k_max) <= 2048 ? 11 : \
    ((k_max) <= 4096 ? 12 : \
    ((k_max) <= 8192 ? 13 : \
    ((k_max) <= 16384 ? 14 : \
    ((k_max) <= 32768 ? 15 : 16)))))))))))))))

/* ---------- definitions */

struct utf8;
struct s_transport_secure_address;
union vector3d;

template<long k_numerator, long k_denominator>
struct t_quantize_real_float;

template<long k_maximum_count>
long required_encoding_bits_for_index(void)
{
    return BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count + 1);
}

class c_bitstream
{
public:
    enum e_bitstream_value_type
    {
        _bitstream_value_type_2 = 2,
    };

    c_bitstream(unsigned char * data, long data_length) :
        m_state(1),
        m_error_occurred(false)
    {
        set_data(data, data_length);
    }

    c_bitstream(void) :
        m_data(NULL),
        m_data_max(NULL),
        m_data_size_bytes(0)
    {
        reset(0);
    }

    ~c_bitstream(void);

    static void set_debug_parameters(bool const * display_errors);
    long get_space_used_in_bits(void) const;
    long get_space_used_in_bytes(void) const;
    long get_space_left_in_bits(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(835, writing());
        return m_data_size_bytes * CHAR_BITS - get_space_used_in_bits();
    }
    long get_current_stream_bit_position(void) const;
    bool read_only_for_consistency(void) const
    {
        return m_read_mode == 4;
    }
    bool begin_consistency_check(void);
    void finish_consistency_check(void);
    void push_position(void);
    void pop_position(bool reset);
    bool error_occurred(void) const;
    void set_data(unsigned char * data, long data_length);
    unsigned char const * get_data(long * data_length) const;
    void begin_writing(long maximum_size);
    void begin_reading(void);
    void finish_writing(long * out_size);
    void finish_reading(void);
    bool reading(void) const;
    bool writing(void) const;
    bool would_overflow(long size_in_bits) const;
    bool overflowed(void) const;
    void data_is_untrusted(bool untrusted);

    void push_structure(char const * name, long count, unsigned long flags);
    void pop_structure(char const * name, long count);
private:
    void push_structure_internal(char const * name, long count, unsigned long flags, e_bitstream_value_type type);
    void pop_structure_internal(char const * name, long count, e_bitstream_value_type type);
    void write_dword_internal(unsigned long value, long size_in_bits);
    unsigned long read_dword_internal(long size_in_bits);
public:
    void writing_potential_bytes(long potential_bytes);
    void append(c_bitstream const * other);
    void write_identifier(char const * identifier);
    void read_identifier(char const * identifier);

    void write_bool(char const * name, bool value);
    bool read_bool(char const * name);
    void write_integer(char const * name, unsigned long value, long size_in_bits);
    unsigned long read_integer(char const * name, long size_in_bits);
    void write_signed_integer(char const * name, long value, long size_in_bits);
    long read_signed_integer(char const * name, long size_in_bits);
    void write_qword(char const * name, unsigned __int64 value, long size_in_bits);
    unsigned __int64 read_qword(char const * name, long size_in_bits);
    void write_raw_data(char const * name, void const * data, long size_in_bits);
    void read_raw_data(char const * name, void * data, long size_in_bits);
    void write_secure_address(char const * name, s_transport_secure_address const * address);
    void read_secure_address(char const * name, s_transport_secure_address * address);
    void write_string(char const * name, char const * string, long maximum_length);
    void read_string(char const * name, char * string, long maximum_length);
    void write_string_wchar(char const * name, wchar_t const * string, long maximum_length);
    void read_string_wchar(char const * name, wchar_t * string, long maximum_length);
    void write_string_id(char const * name, long string_id);
    void read_string_id(char const * name, long * out_string_id);
    void write_string_utf8(char const * name, utf8 const * string, long maximum_length);
    void read_string_utf8(char const * name, utf8 * string, long maximum_length);
    void write_quantized_real(char const * name, float value, float min_value, float max_value, long size_in_bits, bool exact_zero, bool exact_endpoints);
    float read_quantized_real(char const * name, float min_value, float max_value, long size_in_bits, bool exact_zero, bool exact_endpoints);
    static bool compare_quantized_reals(float a, float b, float min_value, float max_value, long size_in_bits, bool exact_zero, bool exact_endpoints, bool unknown);
    void write_vector(char const * name, vector3d const * vector, float minimum_magnitude, float maximum_magnitude, long magnitude_size_in_bits, long direction_size_in_bits);
    void read_vector(char const * name, vector3d * vector, float minimum_magnitude, float maximum_magnitude, long magnitude_size_in_bits, long direction_size_in_bits);
    static bool compare_vectors(vector3d const * a, vector3d const * b, float minimum_magnitude, float maximum_magnitude, long magnitude_size_in_bits, long direction_size_in_bits);

    template<typename t_minimum_value, typename t_maximum_value, long k_size_in_bits, bool k_exact_zero, bool k_exact_endpoints>
    void write_quantized_real_fast(char const * name, float value);

    template<typename t_enum>
    void write_enum(char const * name, t_enum enum_value)
    {
#line 186
        assert_tag_debug_untracked_jul_11_2011(186, enum_value.in_range());
        write_integer(name, enum_value - t_enum::k_minimum_value, required_encoding_bits_for_enum(enum_value));
    }

    template<typename t_enum>
    void read_enum(char const * name, t_enum * enum_value)
    {
        enum_value->set_raw_value(t_enum::cast_to_storage(
            read_integer(name, required_encoding_bits_for_enum(*enum_value)) + t_enum::cast_to_enum(t_enum::k_minimum_value)));
#line 327
        assert_tag_debug_untracked_jul_11_2011(327, enum_value->in_range());
    }

    template<typename t_enum>
    bool read_enum_with_default(char const * name, t_enum * enum_value, typename t_enum::t_enum_type default_value)
    {
        bool succeeded = true;
        long raw_value = read_integer(name, required_encoding_bits_for_enum(*enum_value)) + t_enum::cast_to_enum(t_enum::k_minimum_value);
        t_enum value(t_enum::cast_to_enum(raw_value));
        if (!value.in_range())
        {
            generate_event(_event_warning, "bitstream: decoding enum %s was out of range - value=%d, range=[%d,%d]",
                name, *enum_value, t_enum::k_minimum_value, t_enum::k_maximum_value_plus_one - 1);
            *enum_value = default_value;
            succeeded = false;
        }
        else
        {
            *enum_value = value;
        }
        return succeeded;
    }

    template<unsigned long k_maximum_count, typename t_value>
    void write_valid_index(char const * name, t_value value)
    {
        assert_tag_debug_untracked_jul_11_2011(266, value!=NONE);
        assert_tag_debug_untracked_jul_11_2011(267, VALID_INDEX(value, k_maximum_count));
        write_integer(name, value, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count));
    }

    template<unsigned long k_maximum_count, typename t_value>
    void write_non_zero_count(char const * name, t_value value)
    {
        assert_tag_debug_untracked_jul_11_2011(289, value>0);
        assert_tag_debug_untracked_jul_11_2011(290, VALID_COUNT(value, k_maximum_count));
        write_integer(name, value - 1, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count));
    }

    template<unsigned long k_maximum_count, typename t_value>
    void write_count(char const * name, t_value value)
    {
#line 277
        assert_tag_debug_untracked_jul_11_2011(277, VALID_COUNT(value, k_maximum_count));
        write_integer(name, value, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count + 1));
    }

    template<unsigned long k_maximum_count>
    long read_count(char const * name)
    {
        long value = read_integer(name, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count + 1));
#line 442
        assert_tag_debug_untracked_jul_11_2011(442, VALID_COUNT(value, k_maximum_count));
        return value;
    }

    template<long k_forward_bits, long k_up_bits>
    void write_axes(char const * name, vector3d const * forward, vector3d const * up);

    template<long k_forward_bits, long k_up_bits>
    void read_axes(char const * name, vector3d * forward, vector3d * up);

    template<typename t_flags>
    void write_flags(char const * name, t_flags value)
    {
        write_integer(name, value.get_unsafe(), t_flags::k_maximum_flag_count);
    }

    template<unsigned long k_maximum_count>
    long read_valid_index(char const * name)
    {
        long value = read_integer(name, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count));
        assert_tag_debug_untracked_jul_11_2011(428, value!=NONE);
        assert_tag_debug_untracked_jul_11_2011(429, VALID_INDEX(value, k_maximum_count));
        return value;
    }

    template<unsigned long k_maximum_count>
    long read_non_zero_count(char const * name)
    {
        long value = read_integer(name, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count)) + 1;
        assert_tag_debug_untracked_jul_11_2011(452, value>0);
        assert_tag_debug_untracked_jul_11_2011(453, VALID_COUNT(value, k_maximum_count));
        return value;
    }

    template<typename t_flags>
    void read_flags(char const * name, t_flags * out_value)
    {
        out_value->set_unsafe(read_integer(name, t_flags::k_maximum_flag_count));
    }

    template<unsigned long k_maximum_count, typename t_value>
    void write_index(char const * name, t_value value)
    {
#line 234
        assert_tag_debug_untracked_jul_11_2011(234, value==NONE || VALID_INDEX(value, k_maximum_count));
        if (BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count + 1) > BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count))
        {
            bool none = (value == NONE);
            write_bool(name, none);
            if (!none)
            {
                write_integer(name, value, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count));
            }
        }
        else
        {
            write_integer(name, static_cast<t_value>(value + 1), required_encoding_bits_for_index<k_maximum_count>());
        }
    }

    template<unsigned long k_maximum_count>
    long read_index(char const * name)
    {
        long value;
        if (BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count + 1) > BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count))
        {
            bool none = read_bool(name);
            if (none)
            {
                value = NONE;
            }
            else
            {
                value = read_integer(name, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_count));
            }
        }
        else
        {
            value = read_integer(name, required_encoding_bits_for_index<k_maximum_count>()) - 1;
        }
#line 418
        assert_tag_debug_untracked_jul_11_2011(418, value==NONE || VALID_INDEX(value, k_maximum_count));
        return value;
    }

    template<typename t_big_flags>
    void write_big_flags(char const * name, t_big_flags const * flags)
    {
        unsigned long const * current = flags->get_bits_direct();
        unsigned long const * end = reinterpret_cast<unsigned long const *>(reinterpret_cast<unsigned char const *>(current) + (t_big_flags::k_flag_chunk_count * 4));
        push_structure_internal(name, NONE, 0, _bitstream_value_type_2);
        while (current != end)
        {
            write_dword_internal(*current, 32);
            current++;
        }
        writing_potential_bytes(t_big_flags::k_flag_chunk_count * 4);
        pop_structure_internal(name, NONE, _bitstream_value_type_2);
    }

    template<typename t_big_flags>
    void read_big_flags(char const * name, t_big_flags * flags)
    {
        unsigned long * current = flags->get_writeable_bits_direct();
        unsigned long * end = reinterpret_cast<unsigned long *>(reinterpret_cast<unsigned char *>(current) + (t_big_flags::k_flag_chunk_count * 4));
        push_structure_internal(name, NONE, 0, _bitstream_value_type_2);
        while (current != end)
        {
            *current = read_dword_internal(32);
            current++;
        }
        pop_structure_internal(name, NONE, _bitstream_value_type_2);
    }
    bool potentially_overflowed(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(860, writing());
        return m_potential_space_used_in_bits > m_data_size_bytes * CHAR_BITS;
    }
    long get_potential_space_used_in_bits(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(852, writing());
        return m_potential_space_used_in_bits;
    }

private:
    enum
    {
        k_bitstream_maximum_position_stack_size = 4,
    };

    struct s_bitstream_position
    {
        unsigned char m_pad_00[0x08]; // 0x00
        unsigned __int64 accumulator; // 0x08
        unsigned char m_pad_10[0x08]; // 0x10
        long potential_bit_count; // 0x18
        long value_count; // 0x1C
    };

    void reset(long state);

    unsigned char * m_data; // 0x0
    unsigned char * m_data_max; // 0x4
    long m_data_size_bytes; // 0x8
    long m_state; // 0xC
    union
    {
        long m_read_mode;
        unsigned char m_data10[0x08];
    };
    s_bitstream_position m_position; // 0x18
    long m_potential_space_used_in_bits; // 0x38
    bool m_error_occurred; // 0x3C
    unsigned char m_data3D[0x44 - 0x3D];
    long m_potential_bit_count; // 0x44
    unsigned char m_data48[0x10048 - 0x48];
    long m_value_count; // 0x10048
    unsigned char m_data1004C[0x100D0 - 0x1004C];
    long m_position_stack_depth; // 0x100D0
    unsigned char m_data100D4[0x100D8 - 0x100D4];
    s_bitstream_position m_position_stack[k_bitstream_maximum_position_stack_size]; // 0x100D8
    unsigned char m_data10158[0x10160 - 0x10158];
public:
    enum e_bitstream_state
    {
        _bitstream_state_none = 0,
        _bitstream_state_writing,
        _bitstream_state_write_finished,
        _bitstream_state_reading,
        _bitstream_state_read_consistency_check,
        _bitstream_state_read_finished,
        k_bitstream_state_count,
    };

    enum e_should_verify_trailing_bits_are_zeroes
    {
        _do_not_verify_trailing_bits_are_zeroes = 0,
        _verify_trailing_bits_are_zeroes = 1,
    };

    struct s_bitstream_data
    {
        long current_memory_bit_position; // 0x00
        long current_stream_bit_position; // 0x04
        unsigned __int64 accumulator; // 0x08
        long accumulator_bit_count; // 0x10
        unsigned char * next_data; // 0x14
        long potential_bit_count; // 0x18
        long value_count; // 0x1C
    };

    struct s_structure_description
    {
        unsigned long tag; // 0x00
        unsigned long flags; // 0x04
        unsigned short value_count_or_bits : 8; // 0x08
        unsigned short depth : 4;
        unsigned short type : 4;
        short bit_position_delta; // 0x0A
        long value; // 0x0C
    };

    struct s_structure_stack_entry
    {
        long bit_position; // 0x00
        long structure_description_index; // 0x04
    };

    struct s_bitstream_layout
    {
        unsigned char * data; // 0x00
        unsigned char * data_max; // 0x04
        long data_size_bytes; // 0x08
        long data_size_alignment; // 0x0C
        long state; // 0x10
        bool error_occurred; // 0x14
        unsigned char pad_15[3]; // 0x15
        s_bitstream_data bitstream_data; // 0x18
        long potential_space_used_in_bits; // 0x38
        bool data_is_untrusted; // 0x3C
        bool reading_structure_descriptions; // 0x3D
        bool structure_error_occurred; // 0x3E
        unsigned char pad_3F; // 0x3F
        long structure_description_count; // 0x40
        long structure_description_index; // 0x44
        s_structure_description structure_descriptions[4096]; // 0x48
        long structure_stack_depth; // 0x10048
        s_structure_stack_entry structure_stack[16]; // 0x1004C
        bool assume_next_structure_is_correct; // 0x100CC
        unsigned char pad_100CD[3]; // 0x100CD
        long position_stack_depth; // 0x100D0
        unsigned char pad_100D4[4]; // 0x100D4
        s_bitstream_data position_stack[k_bitstream_maximum_position_stack_size]; // 0x100D8
        long writing_trailing_zero_bits; // 0x10158
        long writing_trailing_zero_bytes; // 0x1015C
    };

    void writing_potential_bits(long potential_bits);
    void writing_potential_bits(long potential_bits, long count);
    void writing_potential_bytes(long potential_bytes, long count);
    void discard_remaining_data(void);
    bool is_alphanumeric(wchar_t character);
    bool is_alphanumeric(wchar_t const * string, long max_string_size);
    void write_point3d(char const * name, union int32_point3d const * point, long axis_encoding_size_in_bits);
    void write_point3d_efficient(char const * name, union int32_point3d const * point, union int32_point3d const * per_axis_encoding_size_in_bits);
    void write_string_alphanumeric(char const * name, wchar_t const * string, long max_string_size);
    static void axes_compute_reference_internal(vector3d const * up, vector3d * forward_reference, vector3d * left_reference);
    static float axes_to_angle_internal(vector3d const * forward, vector3d const * up);
    static void angle_to_axes_internal(vector3d const * up, float angle, vector3d * forward);
    void write_logarithmic_quantized_real(char const * name, float value, float min_value, float max_value, long size_in_bits);
    void write_unit_vector(char const * name, vector3d const * value, long size_in_bits);
    void read_point3d(char const * name, union int32_point3d * point, long axis_encoding_size_in_bits);
    void read_point3d_efficient(char const * name, union int32_point3d * point, union int32_point3d const * per_axis_encoding_size_in_bits);
    void read_string_alphanumeric(char const * name, wchar_t * string, long max_string_size);
    float read_logarithmic_quantized_real(char const * name, float min_value, float max_value, long size_in_bits);
    void read_unit_vector(char const * name, vector3d * value, long size_in_bits);
    static bool compare_logarithmic_quantized_reals(float a, float b, float min_value, float max_value, long size_in_bits);
    static bool compare_unit_vectors(vector3d const * a, vector3d const * b, long size_in_bits);
    static bool compare_axes(long forward_bits, long up_bits, vector3d const * forward1, vector3d const * up1, vector3d const * forward2, vector3d const * up2);
    void skip(long bits_to_skip);
    void dump_structure(void);

private:
    static bool const * m_debug_print_errors;
    void write_bits_internal(unsigned char const * data, long size_in_bits, e_should_verify_trailing_bits_are_zeroes verify_trailing_zeroes);
    void read_bits_internal(unsigned char * data, long size_in_bits);
    void assume_next_structure_is_correct(void);
    void append_structure_descriptions(c_bitstream const * stream);
    static char const * value_type_to_string(e_bitstream_value_type value_type);
    static unsigned long convert_string_to_tag(char const * name);
    void generate_read_error(char const * format, ...);
    unsigned __int64 decode_qword_from_memory(void);
    void encode_qword_to_memory(unsigned __int64 value, long size_in_bits);
    void write_accumulator_to_memory(unsigned __int64 value, long size_in_bits);
    void write_qword_internal(unsigned __int64 value, long size_in_bits);
    bool read_bit_internal(void);
    unsigned __int64 read_accumulator_from_memory(long size_in_bits);
    unsigned __int64 read_qword_internal(long size_in_bits);
};

class c_scoped_bitstream_structure
{
public:
    c_scoped_bitstream_structure(c_bitstream * bitstream, char const * structure_name) :
        m_bitstream(bitstream),
        m_structure_name(structure_name)
    {
#line 1378
        assert_tag_debug_untracked_jul_11_2011(1378, m_bitstream);
#line 1379
        assert_tag_debug_untracked_jul_11_2011(1379, m_structure_name);
        m_bitstream->push_structure(m_structure_name, NONE, 0);
    }

    ~c_scoped_bitstream_structure(void)
    {
        m_bitstream->pop_structure(m_structure_name, NONE);
    }

private:
    c_bitstream * m_bitstream; // 0x0
    char const * m_structure_name; // 0x4
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __BITSTREAM_H__
