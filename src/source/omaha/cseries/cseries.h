#ifndef __CSERIES_H__
#define __CSERIES_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_none_sentinel
{
    NONE = -1,
};

template<typename t_type>
bool operator==(t_type const & lhs, e_none_sentinel const & rhs)
{
    return static_cast<t_type>(NONE) == lhs;
}
template<typename t_type>
bool operator!=(t_type const & lhs, e_none_sentinel const & rhs)
{
    return !(lhs == rhs);
}
template<typename t_type>
extern bool operator==(e_none_sentinel const & lhs, t_type const & rhs);
template<typename t_type>
bool operator!=(e_none_sentinel const & lhs, t_type const & rhs)
{
    return !(lhs == rhs);
}

#ifndef TEST_BIT
#define TEST_BIT(flags, bit) ((flags) & FLAG(bit))
#endif

#ifndef SET_FLAG
#define SET_FLAG(flags, bit, value) ((value) ? ((flags) |= FLAG(bit)) : ((flags) &= ~FLAG(bit)))
#endif

#ifndef FLAG_64
#define FLAG_64(bit) (1ULL << (bit))
#endif

#ifndef TEST_BIT_64
#define TEST_BIT_64(flags, bit) (((flags) & FLAG_64(bit)) != 0)
#endif

#ifndef SET_BIT_64
#define SET_BIT_64(flags, bit, value) ((value) ? ((flags) |= FLAG_64(bit)) : ((flags) &= ~FLAG_64(bit)))
#endif

/* ---------- definitions */

template<typename t_type>
bool operator==(e_none_sentinel const & lhs, t_type const & rhs)
{
    return static_cast<t_type>(NONE) == rhs;
}

/* ---------- prototypes */

extern __int64 make_int64(long low, long high);
extern long extract_high_long(__int64 value);
extern long extract_low_long(__int64 value);
extern unsigned long align_up(unsigned long size, long alignment_bits);
extern unsigned long align_down(unsigned long size, long alignment_bits);
extern void * align_pointer(void * pointer, long alignment_bits);
extern void * offset_pointer(void * pointer, long offset);
extern void const * offset_pointer(void const * pointer, long offset);
extern long pointer_distance(void const * p1, void const * p2);
extern long pointer_distance32(void const * p1, void const * p2);
extern void debug_notify_out_of_memory(char const * file, long line);
extern void status_printf(char const * format, ...);

extern "C"
{
    void * csmemcpy(void * destination, void const * source, unsigned int size);
    void * csmemmove(void * destination, void const * source, unsigned int size);
    void * csmemset(void * buffer, int c, unsigned int size);
}

extern long abs(long value);

template<typename t_type, typename t_min>
extern t_type int_floor(t_type const & value, t_min const & min_value);

template<typename t_type>
t_type int_min(t_type const & a, t_type const & b)
{
    return a > b ? b : a;
}

template<typename t_type>
bool struct_is_zeroed(t_type const * structure)
{
    return memory_is_zeroed(structure, sizeof(t_type));
}

template<typename t_type>
struct s_void_cast_check;

template<typename t_type>
struct s_void_cast_check<t_type *>
{
    static t_type * convert(void const * pointer)
    {
        return static_cast<t_type *>(pointer);
    }
};

template<typename t_type>
t_type void_cast(void const * pointer)
{
    return s_void_cast_check<t_type>::convert(pointer);
}

template<typename t_type>
void xchg(t_type & a, t_type & b)
{
    t_type temp = a;
    a = b;
    b = temp;
}

template<typename t_type>
unsigned long count_bits(t_type value)
{
    unsigned long result = 0;
    while (value != 0)
    {
        value &= value - 1;
        result++;
    }
    return result;
}
extern bool memory_is_zeroed(void const * source, unsigned int size);

/* ---------- globals */

extern char const g_zero_buffer[];
extern union argb_color const * global_real_argb_white;
extern union argb_color const * global_real_argb_grey;
extern union argb_color const * global_real_argb_black;
extern union argb_color const * global_real_argb_red;
extern union argb_color const * global_real_argb_green;
extern union argb_color const * global_real_argb_blue;
extern union argb_color const * global_real_argb_cyan;
extern union argb_color const * global_real_argb_yellow;
extern union argb_color const * global_real_argb_magenta;
extern union argb_color const * global_real_argb_pink;
extern union argb_color const * global_real_argb_lightblue;
extern union argb_color const * global_real_argb_orange;
extern union argb_color const * global_real_argb_purple;
extern union argb_color const * global_real_argb_aqua;
extern union argb_color const * global_real_argb_darkgreen;
extern union argb_color const * global_real_argb_salmon;

extern union rgb_color const * global_real_rgb_white;
extern union rgb_color const * global_real_rgb_red;
extern union rgb_color const * global_real_rgb_green;
extern union rgb_color const * global_real_rgb_pink;

/* ---------- public code */

enum { CHAR_BITS = 8 };
enum { k_char_max = 127 };

template<typename t_type, typename t_min, typename t_max>
inline t_type int_pin(t_type const & value, t_min const & min_value, t_max const & max_value)
{
    return value < min_value ? static_cast<t_type>(min_value) : (value > max_value ? static_cast<t_type>(max_value) : value);
}

#endif // __CSERIES_H__
