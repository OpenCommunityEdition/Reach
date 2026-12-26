/* ---------- headers */

#include "omaha\cache\cache_file_tag_resource_codec_library.h"
#include "omaha\toolbox\stl_helpers.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_tag_resource_codec_library.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_cache_file_tag_resource_codec_library::add_codec(s_cache_file_codec_definition const & codec_definition)
{
    long new_index = find_or_add_container_value(&m_codecs, codec_definition);
#line 15
    assert_tag_debug_untracked_jul_11_2011(15, new_index!=NONE);
}

long c_cache_file_tag_resource_codec_library::create_uncompressed_identifier(void) const
{
    return k_uncompressed_identifier;
}

bool c_cache_file_tag_resource_codec_library::is_uncompressed(long decompressor_identifier) const
{
    return decompressor_identifier == k_uncompressed_identifier;
}

long c_cache_file_tag_resource_codec_library::get_codec_index(s_cache_file_codec_definition const & codec_definition) const
{
    long codec_index;
    if (!find_container_value_index(m_codecs, codec_definition, &codec_index))
    {
        codec_index = NONE;
    }
    return codec_index;
}

long c_cache_file_tag_resource_codec_library::create_codec_identifier(s_cache_file_codec_definition const & codec_definition) const
{
    long codec_index = get_codec_index(codec_definition);
#line 51
    assert_tag_debug_untracked_jul_11_2011(51, codec_index!=NONE);
    return codec_index & ~k_sublocation_table_flag;
}

long c_cache_file_tag_resource_codec_library::get_codec_index(long decompressor_identifier) const
{
#line 59
    assert_tag_debug_untracked_jul_11_2011(59, is_codec_index(decompressor_identifier));
    return decompressor_identifier & ~k_sublocation_table_flag;
}

bool c_cache_file_tag_resource_codec_library::is_codec_index(long decompressor_identifier) const
{
    return decompressor_identifier != k_uncompressed_identifier && (decompressor_identifier & k_sublocation_table_flag) == 0;
}

long c_cache_file_tag_resource_codec_library::create_sublocation_table_identifier(void) const
{
    return k_sublocation_table_flag;
}

bool c_cache_file_tag_resource_codec_library::is_sublocation_table(long decompressor_identifier) const
{
    return decompressor_identifier != k_uncompressed_identifier && (decompressor_identifier & k_sublocation_table_flag) != 0;
}

s_cache_file_codec_definition const & c_cache_file_tag_resource_codec_library::get_codec_definition(long codec_index) const
{
    return m_codecs[codec_index];
}

long c_cache_file_tag_resource_codec_library::get_codec_count(void) const
{
    return m_codecs.count();
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
