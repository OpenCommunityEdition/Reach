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

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CUI_BUFFER_H__
