#ifndef __STRING_TABLE_H__
#define __STRING_TABLE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_array.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\string_table.h"

/* ---------- constants */

enum
{
    k_string_table_language_count = 12,
};

/* ---------- definitions */

struct utf8
{
    char character;
};

extern unsigned int utf8_strnlen(utf8 const * string, unsigned int max_length);
extern void wchar_string_to_utf8_string(wchar_t const * source, utf8 * destination, long destination_length, long * out_length);

template<long k_buffer_size>
class c_string_buffer
{
public:
    bool has_room(long string_length) const
    {
        return (string_length + 1) < (k_buffer_size - m_used_size);
    }

    long add(utf8 const * string)
    {
        long string_length = utf8_strnlen(string, k_buffer_size - 1);
        long result = m_used_size;
#line 141
        assert_tag_debug_untracked_jul_11_2011(141, has_room(string_length));
        csstrnzcpy(reinterpret_cast<char *>(&m_buffer[m_used_size]), reinterpret_cast<char const *>(string), k_buffer_size - m_used_size - 1);
        m_used_size += string_length + 1;
        return result;
    }

private:
    s_static_array<utf8, k_buffer_size> m_buffer;
    long m_used_size;
};

template<long k_maximum_string_count, long k_buffer_size>
class c_string_table
{
public:
    void clear(void);

    bool full(void) const
    {
        return m_string_count == k_maximum_string_count;
    }

    long add(utf8 const * string)
    {
#line 318
        assert_tag_debug_untracked_jul_11_2011(318, !full());
#line 319
        assert_tag_debug_untracked_jul_11_2011(319, m_string_buffer.has_room(utf8_strnlen(string, k_buffer_size-1)));
        long string_index = m_string_count++;
        long buffer_offset = m_string_buffer.add(string);
        for (long language_index = 0; language_index < k_string_table_language_count; language_index++)
        {
            m_offsets[language_index][string_index] = static_cast<short>(buffer_offset);
        }
        return string_index;
    }

private:
    s_static_array<s_static_array<short, k_maximum_string_count>, k_string_table_language_count> m_offsets;
    c_string_buffer<k_buffer_size> m_string_buffer;
    long m_string_count;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STRING_TABLE_H__
