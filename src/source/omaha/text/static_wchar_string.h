#pragma once
#ifndef __STATIC_WCHAR_STRING_H__
#define __STATIC_WCHAR_STRING_H__

/* ---------- headers */

#include <stdarg.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count>
class c_static_wchar_string
{
public:
    c_static_wchar_string(void);
    explicit c_static_wchar_string(char const * string)
    {
        set_char(string);
    }
    c_static_wchar_string(wchar_t const * string)
    {
        set(string);
    }
    void clear(void);
    void set_bounded(wchar_t const * string, long length);
    wchar_t const * get_string(void) const;
    wchar_t * copy_to(wchar_t * buffer, unsigned int buffer_size) const;
    operator wchar_t const *(void) const;
    unsigned int max_length(void) const
    {
        return k_maximum_count;
    }
    void set(wchar_t const * string);
    wchar_t const * append(wchar_t const * string);
    void set_char(char const * string);
    void set_utf8(utf8 const * string);
    wchar_t (&get_buffer(void))[k_maximum_count]
    {
        return m_string;
    }
    bool is_empty(void) const;
    wchar_t const * print(wchar_t const * format, ...);
    wchar_t const * append_print(wchar_t const * format, ...);
    void trim(void);
    void trim_start(void);
    void trim_end(void);
    long index_of(wchar_t const * string) const;
    long next_index_of(wchar_t const * string, long starting_index) const;
    bool substring(long starting_index, long length, c_static_wchar_string<k_maximum_count> * out_string) const;
    long length(void) const;
    bool is_equal(wchar_t const * string) const;
    bool is_equal(wchar_t const * string, bool case_sensitive) const;

private:
    wchar_t m_string[k_maximum_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<long k_maximum_count>
void c_static_wchar_string<k_maximum_count>::set_bounded(wchar_t const * string, long length)
{
    long bounded_count = MIN(length + 1, NUMBEROF(m_string));
    ustrnzcpy(m_string, string, bounded_count);
}

// the retail asserts of these members name omaha\memory\static_arrays.h
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\static_arrays.h"

template<long k_maximum_count>
c_static_wchar_string<k_maximum_count>::c_static_wchar_string(void)
{
    m_string[0] = 0;
}

template<long k_maximum_count>
void c_static_wchar_string<k_maximum_count>::set(wchar_t const * string)
{
    ustrnzcpy(m_string, string, k_maximum_count);
}

template<long k_maximum_count>
void c_static_wchar_string<k_maximum_count>::clear(void)
{
    m_string[0] = 0;
}

template<long k_maximum_count>
void c_static_wchar_string<k_maximum_count>::set_utf8(utf8 const * string)
{
    utf8_string_to_wchar_string(string, m_string, k_maximum_count, NULL);
}

template<long k_maximum_count>
bool c_static_wchar_string<k_maximum_count>::is_empty(void) const
{
    // only the unreachable halt path of this constant assert is left in the target
    assert_tag_debug_untracked_jul_11_2011(1650, k_maximum_count > 0);
    return m_string[0] == 0;
}

template<long k_maximum_count>
wchar_t const * c_static_wchar_string<k_maximum_count>::print(wchar_t const * format, ...)
{
    assert_tag_debug_untracked_jul_11_2011(1530, format);
    va_list arglist;
    va_start(arglist, format);
    uvsnzprintf(m_string, k_maximum_count, format, arglist);
    va_end(arglist);
    return m_string;
}

template<long k_maximum_count>
wchar_t const * c_static_wchar_string<k_maximum_count>::append_print(wchar_t const * format, ...)
{
    long current_length = length();
    assert_tag_debug_untracked_jul_11_2011(1426, format);
    assert_tag_debug_untracked_jul_11_2011(1427, current_length>=0 && current_length<NUMBEROF(m_string));
    va_list arglist;
    va_start(arglist, format);
    uvsnzprintf(m_string + current_length, k_maximum_count - current_length, format, arglist);
    va_end(arglist);
    return m_string;
}

template<long k_maximum_count>
void c_static_wchar_string<k_maximum_count>::set_char(char const * string)
{
    ascii_string_to_wchar_string(string, m_string, k_maximum_count, NULL);
}

template<long k_maximum_count>
void c_static_wchar_string<k_maximum_count>::trim(void)
{
    trim_start();
    trim_end();
}

template<long k_maximum_count>
long c_static_wchar_string<k_maximum_count>::index_of(wchar_t const * string) const
{
    return next_index_of(string, 0);
}

template<long k_maximum_count>
long c_static_wchar_string<k_maximum_count>::next_index_of(wchar_t const * string, long starting_index) const
{
    long index = -1;
    assert_tag_debug_untracked_jul_11_2011(1587, string);
    if (starting_index < length())
    {
        wchar_t const * found = wcsstr(m_string + starting_index, string);
        if (found)
        {
            index = found - get_string();
        }
    }
    return index;
}

template<long k_maximum_count>
bool c_static_wchar_string<k_maximum_count>::substring(long starting_index, long length, c_static_wchar_string<k_maximum_count> * out_string) const
{
    bool success = false;
    if (starting_index >= 0 && length > 0 && starting_index + length <= this->length())
    {
        ustrnzcpy(out_string->m_string, get_string() + starting_index, MIN(k_maximum_count, length + 1));
        success = true;
    }
    return success;
}

template<long k_maximum_count>
long c_static_wchar_string<k_maximum_count>::length(void) const
{
    return ustrnlen(m_string, k_maximum_count);
}

template<long k_maximum_count>
c_static_wchar_string<k_maximum_count>::operator wchar_t const *(void) const
{
    return m_string;
}

template<long k_maximum_count>
wchar_t * c_static_wchar_string<k_maximum_count>::copy_to(wchar_t * buffer, unsigned int buffer_size) const
{
    buffer_size = buffer_size > k_maximum_count ? k_maximum_count : buffer_size;
    return ustrnzcpy(buffer, m_string, buffer_size);
}

template<long k_maximum_count>
wchar_t const * c_static_wchar_string<k_maximum_count>::get_string(void) const
{
    return m_string;
}

template<long k_maximum_count>
wchar_t const * c_static_wchar_string<k_maximum_count>::append(wchar_t const * string)
{
    ustrnzcat(m_string, string, k_maximum_count);
    m_string[k_maximum_count - 1] = 0;
    return m_string;
}

template<long k_maximum_count>
void c_static_wchar_string<k_maximum_count>::trim_start(void)
{
    long index = 0;
    long current_length = length();
    while (index < current_length && (m_string[index] == L' ' || m_string[index] == L'\t' || m_string[index] == L'\r' || m_string[index] == L'\n'))
    {
        index++;
    }
    if (index != 0)
    {
        memmove(m_string, m_string + index, (current_length - index) * sizeof(wchar_t));
        m_string[current_length - index] = 0;
    }
}

template<long k_maximum_count>
void c_static_wchar_string<k_maximum_count>::trim_end(void)
{
    long string_length = length();
    while (string_length < k_maximum_count && (m_string[string_length - 1] == L' ' || m_string[string_length - 1] == L'\r' || m_string[string_length - 1] == L'\n'))
    {
        m_string[string_length - 1] = 0;
        string_length--;
    }
}

template<long k_maximum_count>
bool c_static_wchar_string<k_maximum_count>::is_equal(wchar_t const * string) const
{
    return is_equal(string, true);
}

template<long k_maximum_count>
bool c_static_wchar_string<k_maximum_count>::is_equal(wchar_t const * string, bool case_sensitive) const
{
    bool equal = false;
    if (case_sensitive)
    {
        equal = ustrncmp(m_string, string, k_maximum_count) == 0;
    }
    else
    {
        equal = ustrnicmp(m_string, string, k_maximum_count) == 0;
    }
    return equal;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

template<long k_maximum_count>
struct s_static_wchar_string
{
    void set(wchar_t const * string)
    {
        ustrnzcpy(m_string, string, k_maximum_count);
    }

    wchar_t const * get_string(void) const
    {
        return m_string;
    }

    wchar_t m_string[k_maximum_count];
};
#endif // __STATIC_WCHAR_STRING_H__
