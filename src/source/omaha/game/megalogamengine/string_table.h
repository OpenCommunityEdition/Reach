#ifndef __STRING_TABLE_H__
#define __STRING_TABLE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\language.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\data_compress.h"
#include "omaha\text\unicode.h"

// The original asserts used __FILE__, so the path follows the spelling of each unit's #include.
#ifndef STRING_TABLE_H_INCLUDE_PATH
#define STRING_TABLE_H_INCLUDE_PATH "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\string_table.h"
#endif

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ STRING_TABLE_H_INCLUDE_PATH

/* ---------- constants */

enum
{
    k_string_table_language_count = 12,
    k_string_table_minimum_size_to_compress = 128,
};

/* ---------- definitions */

class c_string_table_scratch_buffer
{
public:
    c_string_table_scratch_buffer(void);
    ~c_string_table_scratch_buffer(void);

    void * get_buffer(void);
    unsigned long get_buffer_size(void);
};

extern unsigned int utf8_strnlen(utf8 const * string, unsigned int max_length);
extern void wchar_string_to_utf8_string(wchar_t const * source, utf8 * destination, long destination_length, long * out_length);

template<long k_buffer_size>
class c_string_buffer
{
public:
    void initialize(void)
    {
        m_buffer.set_memory(0);
        m_next = 0;
    }

    void clear(void)
    {
        m_next = 0;
    }

    utf8 const * get(long offset) const
    {
#line 38
        assert_tag_debug_untracked_jul_11_2011(38, VALID_INDEX(offset, m_next));
        return &m_buffer[offset];
    }

    bool has_room(long string_length) const
    {
        return (string_length + 1) < (k_buffer_size - m_next);
    }

    long add(utf8 const * string)
    {
        long string_length = utf8_strnlen(string, k_buffer_size - 1);
        long result = m_next;
#line 141
        assert_tag_debug_untracked_jul_11_2011(141, has_room(string_length));
        csstrnzcpy(reinterpret_cast<char *>(&m_buffer[m_next]), reinterpret_cast<char const *>(string), k_buffer_size - m_next - 1);
        m_next += string_length + 1;
        return result;
    }

    bool is_valid(void) const
    {
        bool valid = VALID_INDEX(m_next, k_buffer_size);
        valid = valid && m_buffer[m_next].character == 0;
        return valid;
    }

    bool is_valid_offset(long offset) const
    {
        bool valid = offset == 0 || VALID_INDEX(offset, m_next);
        valid = valid && (offset == 0 || m_buffer[offset - 1].character == 0);
        return valid;
    }

    void encode(c_bitstream * packet) const
    {
        packet->write_integer("size", m_next, BITSTREAM_BIT_COUNT_FOR_MAX(k_buffer_size + 1));

        c_string_table_scratch_buffer scratch_buffer;
        unsigned long compressed_size = k_buffer_size;
        bool compressed = true;
        unsigned char buffer[k_buffer_size];

        if (m_next >= k_string_table_minimum_size_to_compress &&
            scratch_buffer.get_buffer() != NULL &&
            runtime_data_compress(m_buffer.get_elements(), m_next, buffer, &compressed_size, m_next, _zlib_compression_level_best, scratch_buffer.get_buffer_size(), scratch_buffer.get_buffer()))
        {
            packet->write_bool("compressed", true);
            packet->write_integer("compressed-buffer-size", compressed_size, BITSTREAM_BIT_COUNT_FOR_MAX(k_buffer_size + 1));
            packet->write_raw_data("string-data-compressed", buffer, compressed_size * CHAR_BITS);
        }
        else
        {
            packet->write_bool("compressed", false);
            packet->write_raw_data("string-data-raw", m_buffer.get_elements(), m_next * CHAR_BITS);
        }
    }

    void decode(c_bitstream * packet)
    {
        m_next = packet->read_integer("size", BITSTREAM_BIT_COUNT_FOR_MAX(k_buffer_size + 1));
        if (packet->read_bool("compressed"))
        {
            unsigned long decompressed_size = m_next;
            unsigned char scratch_memory[k_data_decompression_scratch_size];
            unsigned long compressed_size = packet->read_integer("compressed-buffer-size", BITSTREAM_BIT_COUNT_FOR_MAX(k_buffer_size + 1));
            unsigned char buffer[k_buffer_size];
            packet->read_raw_data("string-data-compressed", buffer, compressed_size * CHAR_BITS);
            if (!runtime_data_decompress(buffer, compressed_size, m_buffer.get_elements(), &decompressed_size, m_next, k_data_decompression_scratch_size, scratch_memory))
            {
#line 235
                halt_tag_debug_untracked_jul_11_2011(235, "megalo string table decompression failed!!");
            }
        }
        else
        {
            packet->read_raw_data("string-data-raw", m_buffer.get_elements(), m_next * CHAR_BITS);
        }
    }

private:
    s_static_array<utf8, k_buffer_size> m_buffer;
    long m_next;
};

template<long k_maximum_string_count, long k_buffer_size>
class c_single_language_string_table
{
public:
    long count(void) const
    {
        return m_string_count;
    }

    utf8 const * get(long string_index) const;
    long find(utf8 const * string) const;

private:
    c_string_buffer<k_buffer_size> m_buffer;
    s_static_array<short, k_maximum_string_count> m_offsets;
    long m_string_count;
};

template<long k_maximum_string_count, long k_buffer_size>
class c_string_table
{
public:
    void initialize(void)
    {
        clear();
        m_string_buffer.initialize();
    }

    void clear(void)
    {
        m_string_count = 0;
        for (long language_index = 0; language_index < m_offsets.get_count(); language_index++)
        {
            m_offsets[language_index].set_all(NONE);
        }
        m_string_buffer.clear();
    }

    long count(void) const
    {
        return m_string_count;
    }

    bool full(void) const
    {
        return m_string_count == k_maximum_string_count;
    }

    utf8 const * get(e_language language, long string_index) const
    {
        utf8 const * string = NULL;
        long offset = m_offsets[language][string_index];
        if (offset != NONE)
        {
            string = m_string_buffer.get(offset);
        }
        return string;
    }

    long get_offset(e_language language, long string_index) const
    {
        return m_offsets[language][string_index];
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

    bool is_valid(void) const
    {
        bool valid = true;
        valid = VALID_COUNT(m_string_count, k_maximum_string_count);
        valid = valid && m_string_buffer.is_valid();
        for (long language_index = 0; language_index < k_string_table_language_count; language_index++)
        {
            for (long string_index = 0; string_index < m_string_count; string_index++)
            {
                long offset = m_offsets[language_index][string_index];
                valid = valid && (offset == NONE || m_string_buffer.is_valid_offset(offset));
            }
        }
        return valid;
    }

    void encode(c_bitstream * packet) const
    {
        packet->write_integer("string-count", m_string_count, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_string_count + 1));
        for (long string_index = 0; string_index < m_string_count; string_index++)
        {
            for (long language_index = 0; language_index < k_string_table_language_count; language_index++)
            {
                long offset = m_offsets[language_index][string_index];
                packet->write_bool("exists", offset != NONE);
                if (offset != NONE)
                {
                    packet->write_valid_index<k_buffer_size>("index", offset);
                }
            }
        }
        if (m_string_count > 0)
        {
            m_string_buffer.encode(packet);
        }
    }

    void decode(c_bitstream * packet)
    {
        clear();
        m_string_count = packet->read_integer("string-count", BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_string_count + 1));
        for (long string_index = 0; string_index < m_string_count; string_index++)
        {
            for (long language_index = 0; language_index < k_string_table_language_count; language_index++)
            {
                if (packet->read_bool("exists"))
                {
                    long offset = packet->read_valid_index<k_buffer_size>("index");
                    m_offsets[language_index][string_index] = static_cast<short>(offset);
                }
            }
        }
        if (m_string_count > 0)
        {
            m_string_buffer.decode(packet);
        }
    }

private:
    s_static_array<s_static_array<short, k_maximum_string_count>, k_string_table_language_count> m_offsets;
    c_string_buffer<k_buffer_size> m_string_buffer;
    long m_string_count;
};

template<typename t_string_table>
long get_string_offset_safe(t_string_table const * string_table, long string_index)
{
    long offset = NONE;
    if (string_index != NONE)
    {
        offset = string_table->get_offset(get_current_language(), string_index);
        if (offset == NONE)
        {
            offset = string_table->get_offset(static_cast<e_language>(0), string_index);
        }
    }
    return offset;
}

template<typename t_string_table>
utf8 const * get_string_safe(t_string_table const * string_table, long string_index)
{
    utf8 const * string = NULL;
    if (string_index != NONE)
    {
        string = string_table->get(get_current_language(), string_index);
        if (string == NULL)
        {
            string = string_table->get(static_cast<e_language>(0), string_index);
        }
    }
    return string != NULL ? string : reinterpret_cast<utf8 const *>("");
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STRING_TABLE_H__
