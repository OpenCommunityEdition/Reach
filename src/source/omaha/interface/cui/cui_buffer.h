#ifndef __CUI_BUFFER_H__
#define __CUI_BUFFER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include <string.h>

extern unsigned int ustrlen(wchar_t const * string);
extern wchar_t * ustrnzcpy(wchar_t * s1, wchar_t const * s2, long s1_size);

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_buffer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename T>
void cui_buffer_get_write_ptr(unsigned char ** buffer_ptr, unsigned int * buffer_size, T ** out_write_ptr)
{
    assert_tag_debug_untracked_jul_11_2011(22, buffer_ptr);
    assert_tag_debug_untracked_jul_11_2011(23, buffer_size);
    assert_tag_debug_untracked_jul_11_2011(24, out_write_ptr);
    assert_tag_debug_untracked_jul_11_2011(25, sizeof(T) <= *buffer_size);

    *out_write_ptr = reinterpret_cast<T *>(*buffer_ptr);
    *buffer_ptr += sizeof(T);
    *buffer_size -= sizeof(T);
}

template<typename T>
void cui_buffer_get_write_ptr(unsigned char ** buffer_ptr, unsigned int * buffer_size, T ** out_write_ptr, unsigned int count)
{
    assert_tag_debug_untracked_jul_11_2011(39, buffer_ptr);
    assert_tag_debug_untracked_jul_11_2011(40, buffer_size);
    assert_tag_debug_untracked_jul_11_2011(41, out_write_ptr);

    unsigned int total_size = sizeof(T) * count;
    assert_tag_debug_untracked_jul_11_2011(45, total_size <= *buffer_size);

    *out_write_ptr = reinterpret_cast<T *>(*buffer_ptr);
    *buffer_ptr += total_size;
    *buffer_size -= total_size;
}

template<typename T>
void cui_buffer_write(unsigned char ** buffer_ptr, unsigned int * buffer_size, T const & value)
{
    T * write_ptr = NULL;
    cui_buffer_get_write_ptr(buffer_ptr, buffer_size, &write_ptr);
    *write_ptr = value;
}

template<typename T>
void cui_buffer_write(unsigned char ** buffer_ptr, unsigned int * buffer_size, T const * elements, unsigned int count)
{
    T * write_ptr = NULL;
    cui_buffer_get_write_ptr(buffer_ptr, buffer_size, &write_ptr, count);
    memcpy(write_ptr, elements, sizeof(T) * count);
}

inline unsigned int cui_buffer_get_padded_size(unsigned int size)
{
    return (size % 4 != 0) ? (size + (4 - size % 4)) : size;
}

inline unsigned int cui_buffer_get_length_encoded_wchar_string_size(unsigned int length)
{
    return cui_buffer_get_padded_size(sizeof(unsigned int) + length * sizeof(wchar_t) + sizeof(wchar_t));
}

inline unsigned int cui_buffer_get_length_encoded_char_string_size(unsigned int length)
{
    return cui_buffer_get_padded_size(sizeof(unsigned int) + length * sizeof(char) + sizeof(char));
}

inline void cui_buffer_write_length_encoded_wchar_string(unsigned char ** buffer_ptr, unsigned int * buffer_size, wchar_t const * string, unsigned int length)
{
    assert_tag_debug_untracked_jul_11_2011(188, buffer_ptr);
    assert_tag_debug_untracked_jul_11_2011(189, buffer_size);
    assert_tag_debug_untracked_jul_11_2011(190, string);

    unsigned int string_size = cui_buffer_get_length_encoded_wchar_string_size(length);
    assert_tag_debug_untracked_jul_11_2011(194, string_size <= *buffer_size);

    cui_buffer_write(buffer_ptr, buffer_size, length);
    unsigned int string_data_size = string_size - sizeof(unsigned int);
    wchar_t * dest = reinterpret_cast<wchar_t *>(*buffer_ptr);
    ustrnzcpy(dest, string, length + 1);
    *buffer_ptr += string_data_size;
    *buffer_size -= string_data_size;
}

inline void cui_buffer_write_length_encoded_char_string(unsigned char ** buffer_ptr, unsigned int * buffer_size, char const * string, unsigned int length)
{
    assert_tag_debug_untracked_jul_11_2011(279, buffer_ptr);
    assert_tag_debug_untracked_jul_11_2011(280, buffer_size);
    assert_tag_debug_untracked_jul_11_2011(281, string);

    unsigned int string_size = cui_buffer_get_length_encoded_char_string_size(length);
    assert_tag_debug_untracked_jul_11_2011(285, string_size <= *buffer_size);

    cui_buffer_write(buffer_ptr, buffer_size, length);
    unsigned int string_data_size = string_size - sizeof(unsigned int);
    char * dest = reinterpret_cast<char *>(*buffer_ptr);
    csstrnzcpy(dest, string, length + 1);
    *buffer_ptr += string_data_size;
    *buffer_size -= string_data_size;
}

template<typename T>
inline void cui_buffer_get_read_ptr(unsigned char const ** buffer_ptr, unsigned int * buffer_size, T const ** out_read_ptr)
{
    assert_tag_debug_untracked_jul_11_2011(100, buffer_ptr);
    assert_tag_debug_untracked_jul_11_2011(101, buffer_size);
    assert_tag_debug_untracked_jul_11_2011(102, out_read_ptr);
    assert_tag_debug_untracked_jul_11_2011(103, *buffer_size >= sizeof(T));

    *out_read_ptr = reinterpret_cast<T const *>(*buffer_ptr);
    *buffer_ptr += sizeof(T);
    *buffer_size -= sizeof(T);
}

template<typename T>
inline void cui_buffer_read(unsigned char const ** buffer_ptr, unsigned int * buffer_size, T * out_value)
{
    T const * read_ptr = NULL;
    cui_buffer_get_read_ptr(buffer_ptr, buffer_size, &read_ptr);
    *out_value = *read_ptr;
}

inline void cui_buffer_read_length_encoded_wchar_string(unsigned char const ** buffer_ptr, unsigned int * buffer_size, wchar_t const ** out_string, unsigned int * out_length)
{
    assert_tag_debug_untracked_jul_11_2011(212, buffer_ptr);
    assert_tag_debug_untracked_jul_11_2011(213, buffer_size);
    assert_tag_debug_untracked_jul_11_2011(214, out_string);
    assert_tag_debug_untracked_jul_11_2011(215, *buffer_size >= sizeof(size_t));

    unsigned int length = 0;
    cui_buffer_read(buffer_ptr, buffer_size, &length);
    if (out_length)
    {
        *out_length = length;
    }

    unsigned int string_size = cui_buffer_get_length_encoded_wchar_string_size(length);
    unsigned int remaining_size = string_size - sizeof(unsigned int);
    assert_tag_debug_untracked_jul_11_2011(229, *buffer_size >= remaining_size);

    *out_string = reinterpret_cast<wchar_t const *>(*buffer_ptr);
    *buffer_ptr += remaining_size;
    *buffer_size -= remaining_size;
}

inline void cui_buffer_read_length_encoded_char_string(unsigned char const ** buffer_ptr, unsigned int * buffer_size, char const ** out_string, unsigned int * out_length)
{
    assert_tag_debug_untracked_jul_11_2011(303, buffer_ptr);
    assert_tag_debug_untracked_jul_11_2011(304, buffer_size);
    assert_tag_debug_untracked_jul_11_2011(305, out_string);
    assert_tag_debug_untracked_jul_11_2011(306, *buffer_size >= sizeof(size_t));

    unsigned int length = 0;
    cui_buffer_read(buffer_ptr, buffer_size, &length);
    if (out_length)
    {
        *out_length = length;
    }

    unsigned int string_size = cui_buffer_get_length_encoded_char_string_size(length);
    unsigned int remaining_size = string_size - sizeof(unsigned int);
    assert_tag_debug_untracked_jul_11_2011(320, *buffer_size >= remaining_size);

    *out_string = reinterpret_cast<char const *>(*buffer_ptr);
    *buffer_ptr += remaining_size;
    *buffer_size -= remaining_size;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CUI_BUFFER_H__
