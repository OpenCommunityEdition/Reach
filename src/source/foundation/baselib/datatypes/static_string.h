#ifndef __STATIC_STRING_H__
#define __STATIC_STRING_H__
#pragma once

/* ---------- headers */

#include <stdarg.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib/datatypes/static_string.h"

/* ---------- constants */

/* ---------- definitions */

extern long pointer_distance32(void const * p0, void const * p1);

template<typename t_type>
t_type int_min(t_type const & a, t_type const & b);

#ifndef __CSERIES_STRINGS_H__

template<long k_maximum_count>
class s_static_string
{
public:
    static long const k_index_not_found = -1;
    static long const k_element_count = k_maximum_count;

    char m_string[k_maximum_count];
    void clear(void)
    {
        m_string[0] = '\0';
    }
    void set(char const * string)
    {
        csstrnzcpy(m_string, string, k_maximum_count);
    }
    void set_wchar(wchar_t const * string);
    void set_bounded(char const * string, long length);
    void set_length(long length);
    void set_character(long index, char character)
    {
        long initial_length = length();
#line 252
        assert_tag_debug_untracked_jul_11_2011(252, VALID_INDEX(index, k_maximum_count-1));
        assert_tag_debug_untracked_jul_11_2011(253, VALID_COUNT(index, initial_length));
        if (index < initial_length)
        {
            m_string[index] = character;
        }
        else if (index == initial_length && index < k_maximum_count - 1)
        {
            m_string[index] = character;
            m_string[index + 1] = '\0';
        }
    }
    char const * append(char const * string)
    {
        csstrnzcat(m_string, string, k_maximum_count);
        return m_string;
    }
    void null_terminate(void);
    char * from_tag(unsigned long tag);
    char const * print(char const * format, ...);
    void print_va(char const * format, va_list list);
    char const * append_print(char const * format, ...);
    char const * append_print_va(char const * format, va_list list);
    char const * get_string(void) const
    {
        return m_string;
    }
    char * copy_to(char * buffer, unsigned int buffer_size) const;
    char const * get_offset(long offset) const
    {
        char const * result = "";
        if (offset >= 0 && offset < length())
        {
            result = &m_string[offset];
        }
        return result;
    }
    operator char const *(void) const
    {
        return m_string;
    }
    char (&get_buffer(void))[k_maximum_count]
    {
        return m_string;
    }
    static long max_length(void)
    {
        return k_maximum_count;
    }
    bool is_equal(char const * string) const
    {
        bool equal = (strncmp(m_string, string, k_maximum_count) == 0) ? true : false;
        return equal;
    }
    bool is_equal_case_insensitive(char const * string) const
    {
        bool equal = (csstrnicmp(m_string, string, k_maximum_count) == 0) ? true : false;
        return equal;
    }
    long length(void) const
    {
        return csstrnlen(m_string, k_maximum_count);
    }
    bool is_empty(void) const
    {
        bool empty = (m_string[0] == '\0') ? true : false;
        return empty;
    }
    void replace(char find, char replace_char);
    void to_lower(void);
    void strip_leading(char c);
    void strip_trailing(char c);
    long index_of(char const * string) const;
    long next_index_of(char const * string, long starting_index) const;
    bool starts_with(char const * string) const;
    bool substring(long starting_index, long length, s_static_string<k_maximum_count> * out_string) const;
};

template<long k_maximum_count>
char const * s_static_string<k_maximum_count>::print(char const * format, ...)
{
#line 140
    assert_tag_debug_untracked_jul_11_2011(140, format);
    va_list arglist;
    va_start(arglist, format);
    cvsnzprintf(m_string, k_maximum_count, format, arglist);
    va_end(arglist);
    return m_string;
}

template<long k_maximum_count>
char const * s_static_string<k_maximum_count>::append_print(char const * format, ...)
{
    long current_length = length();
#line 165
    assert_tag_debug_untracked_jul_11_2011(165, format);
    assert_tag_debug_untracked_jul_11_2011(166, current_length>=0 && current_length<NUMBEROF(m_string));
    va_list arglist;
    va_start(arglist, format);
    cvsnzprintf(m_string + current_length, k_maximum_count - current_length, format, arglist);
    va_end(arglist);
    return m_string;
}

template<long k_maximum_count>
char const * s_static_string<k_maximum_count>::append_print_va(char const * format, va_list list)
{
    long current_length = length();
#line 182
    assert_tag_debug_untracked_jul_11_2011(182, format);
    assert_tag_debug_untracked_jul_11_2011(183, current_length>=0 && current_length<NUMBEROF(m_string));
    cvsnzprintf(m_string + current_length, k_maximum_count - current_length, format, list);
    return m_string;
}

template<long k_maximum_count>
void s_static_string<k_maximum_count>::print_va(char const * format, va_list list)
{
    cvsnzprintf(m_string, k_maximum_count, format, list);
}

template<long k_maximum_count>
void s_static_string<k_maximum_count>::set_bounded(char const * string, long length)
{
    long min_length = int_min<long>(k_maximum_count, length + 1);
    csstrnzcpy(m_string, string, min_length);
}

template<long k_maximum_count>
void s_static_string<k_maximum_count>::set_length(long length)
{
    if (length >= 0 && length < k_maximum_count - 1)
    {
        m_string[length] = '\0';
    }
}

template<long k_maximum_count>
void s_static_string<k_maximum_count>::null_terminate(void)
{
    m_string[k_maximum_count - 1] = '\0';
}

template<long k_maximum_count>
char * s_static_string<k_maximum_count>::copy_to(char * buffer, unsigned int buffer_size) const
{
    long max_length = int_min<long>(buffer_size, k_maximum_count);
    return csstrnzcpy(buffer, m_string, max_length);
}

template<long k_maximum_count>
void s_static_string<k_maximum_count>::to_lower(void)
{
    long string_length = length();
    char buffer[k_maximum_count];
    copy_to(buffer, string_length + 1);
    for (long index = 0; index < string_length; index++)
    {
        m_string[index] = static_cast<char>(ascii_tolower(buffer[index]));
    }
}

template<long k_maximum_count>
long s_static_string<k_maximum_count>::index_of(char const * string) const
{
    return next_index_of(string, 0);
}

template<long k_maximum_count>
long s_static_string<k_maximum_count>::next_index_of(char const * string, long starting_index) const
{
    long index = -1;
#line 396
    assert_tag_debug_untracked_jul_11_2011(396, string);
    if (starting_index < length())
    {
        char const * found = strstr(m_string + starting_index, string);
        if (found)
        {
            index = pointer_distance32(m_string, found);
#line 405
            assert_tag_debug_untracked_jul_11_2011(405, VALID_INDEX(index, k_maximum_count));
        }
    }
    return index;
}

template<long k_maximum_count>
bool s_static_string<k_maximum_count>::starts_with(char const * string) const
{
#line 416
    assert_tag_debug_untracked_jul_11_2011(416, string);
    return strncmp(string, m_string, csstrnlen(string, k_maximum_count)) == 0;
}

template<long k_maximum_count>
bool s_static_string<k_maximum_count>::substring(long starting_index, long length, s_static_string<k_maximum_count> * out_string) const
{
    bool success = false;
    if (starting_index >= 0 && length > 0 && starting_index + length <= this->length())
    {
        csstrnzcpy(out_string->m_string, m_string + starting_index, int_min<long>(length + 1, k_maximum_count));
        success = true;
    }
    return success;
}

template<long k_maximum_count>
class c_static_string : public s_static_string<k_maximum_count>
{
public:
    c_static_string(void)
    {
        clear();
    }
    c_static_string(char const * string)
    {
        set(string);
    }
    c_static_string(wchar_t const * string);
};

class c_string_builder : public s_static_string<256>
{
public:
    c_string_builder(char const * format, ...);
    ~c_string_builder(void);
};

#endif // __CSERIES_STRINGS_H__

class c_static_string_utilities
{
public:
    static char * wchar_string_to_ascii_string(wchar_t const * source, char * dest, long dest_length);
    static char * tag_to_string(unsigned long source, char * dest, long dest_length);
    static unsigned long string_to_tag(char const * string);
};

#ifndef __CSERIES_STRINGS_H__
template<long k_maximum_count>
void s_static_string<k_maximum_count>::set_wchar(wchar_t const * string)
{
    c_static_string_utilities::wchar_string_to_ascii_string(string, m_string, k_maximum_count);
}
#endif // __CSERIES_STRINGS_H__

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

extern void wchar_string_to_ascii_string(wchar_t const * source, char * dest, long dest_length, long * out_length);

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_STRING_H__
