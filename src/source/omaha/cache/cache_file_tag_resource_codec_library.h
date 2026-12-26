#pragma once
#ifndef __CACHE_FILE_TAG_RESOURCE_CODEC_LIBRARY_H__
#define __CACHE_FILE_TAG_RESOURCE_CODEC_LIBRARY_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cache_file_codec_definition
{
    unsigned long guid_words[4];
};

// Scratch-only specialization because Reach's wrapped_arrays.h is currently
// missing c_static_sized_dynamic_array<t_element, k_maximum_count>::end(void) const.
// Integration should add `t_element const *end(void) const { return begin() + m_count; }`
// directly to source/omaha/memory/wrapped_arrays.h instead of keeping this specialization.
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\wrapped_arrays.h"
template<>
class c_static_sized_dynamic_array<s_cache_file_codec_definition, 127> :
    public c_resizeable_array_operator_interface<c_static_sized_dynamic_array<s_cache_file_codec_definition, 127>, s_cache_file_codec_definition>
{
public:
    c_static_sized_dynamic_array(void)
    {
        m_count = 0;
    }

    s_cache_file_codec_definition *begin(void)
    {
        return m_storage.begin();
    }

    s_cache_file_codec_definition const *begin(void) const
    {
        return m_storage.begin();
    }

    s_cache_file_codec_definition *end(void)
    {
        return begin() + m_count;
    }

    s_cache_file_codec_definition const *end(void) const
    {
        return begin() + m_count;
    }

    long count(void) const
    {
        return m_count;
    }

    long new_element_index(void)
    {
        long new_index = m_count;
#line 476
        assert_tag_debug_untracked_jul_11_2011(476, m_storage.valid(new_index));
        m_count++;
        return new_index;
    }

private:
    s_static_array<s_cache_file_codec_definition, 127> m_storage;
    long m_count;
};
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

class c_cache_file_tag_resource_codec_library
{
public:
    void add_codec(s_cache_file_codec_definition const & codec_definition);
    long create_uncompressed_identifier(void) const;
    bool is_uncompressed(long decompressor_identifier) const;
    long get_codec_index(s_cache_file_codec_definition const & codec_definition) const;
    long create_codec_identifier(s_cache_file_codec_definition const & codec_definition) const;
    long get_codec_index(long decompressor_identifier) const;
    bool is_codec_index(long decompressor_identifier) const;
    long create_sublocation_table_identifier(void) const;
    bool is_sublocation_table(long decompressor_identifier) const;
    s_cache_file_codec_definition const & get_codec_definition(long codec_index) const;
    long get_codec_count(void) const;

private:
    enum
    {
        k_maximum_codec_count = 127,
        k_uncompressed_identifier = -1,
        k_sublocation_table_flag = 0x80000000,
    };

    c_static_sized_dynamic_array<s_cache_file_codec_definition, k_maximum_codec_count> m_codecs;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_TAG_RESOURCE_CODEC_LIBRARY_H__
