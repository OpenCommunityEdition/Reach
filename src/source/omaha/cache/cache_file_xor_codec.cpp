/* ---------- headers */

#include "omaha\cache\cache_file_xor_codec.h"

/* ---------- constants */

extern s_tag_persistent_identifier const k_xor_codec_identifier =
{
    { 0x047ADBEC, 0x4BCA4EA4, 0x9FC876F4, 0x520C8518 }
};

static char const k_xor_value = 0x55;

/* ---------- globals */

c_xor_cache_file_builder_codec g_xor_cache_file_builder_codec(k_xor_codec_identifier);
c_xor_cache_file_decompressor_service g_xor_cache_file_runtime_decompressor_service(k_xor_value);

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_xor_codec.cpp"

void * memxor(void * buffer, int value, unsigned int size)
{
    assert_tag_debug_untracked_jul_11_2011(21, size==0 || buffer);

    unsigned int bytes_left = size;
    for (char * current = static_cast<char *>(buffer); bytes_left > 0; --bytes_left, ++current)
    {
        *current ^= value;
    }

    return buffer;
}

c_cache_file_builder_codec * get_xor_cache_file_builder_codec(void)
{
    return &g_xor_cache_file_builder_codec;
}

c_cache_file_decompressor_service * get_xor_cache_file_runtime_decompressor_service(void)
{
    return &g_xor_cache_file_runtime_decompressor_service;
}

c_xor_cache_file_builder_codec::c_xor_cache_file_builder_codec(s_tag_persistent_identifier const & identifier) :
    m_identifier(identifier),
    m_decompressor_service(k_xor_value),
    m_compressor_service(k_xor_value)
{
}

c_xor_cache_file_decompressor_service::c_xor_cache_file_decompressor_service(char value) :
    m_xor_value(value)
{
}

void c_xor_cache_file_decompressor_service::initialize_decompressor(t_decompressor_instance * instance)
{
    instance->construct(m_xor_value);
}

c_xor_cache_file_compressor_service::c_xor_cache_file_compressor_service(char value) :
    m_xor_value(value)
{
}

void c_xor_cache_file_compressor_service::initialize_compressor(t_compressor_instance * instance, c_persist_stream * output_stream)
{
    instance->construct(output_stream, m_xor_value);
}

char const * c_xor_cache_file_builder_codec::get_name(void)
{
    return "xor 0x55";
}

s_tag_persistent_identifier c_xor_cache_file_builder_codec::get_identifier(void)
{
    return m_identifier;
}

c_cache_file_decompressor_service * c_xor_cache_file_builder_codec::get_decompressor_service(void)
{
    return &m_decompressor_service;
}

c_cache_file_compressor_service * c_xor_cache_file_builder_codec::get_compressor_service(void)
{
    return &m_compressor_service;
}

c_xor_cache_file_decompressor::c_xor_cache_file_decompressor(char value) :
    m_xor_value(value)
{
}

bool c_xor_cache_file_decompressor::begin(c_basic_buffer<void> output_buffer)
{
    assert_tag_debug_untracked_jul_11_2011(44, m_output_buffer.empty());
    assert_tag_debug_untracked_jul_11_2011(45, m_buffer_left.empty());

    m_output_buffer = output_buffer;
    m_buffer_left = m_output_buffer;
    return true;
}

bool c_xor_cache_file_decompressor::decompress_buffer(c_basic_buffer<void const> input_buffer, c_basic_buffer<void const> * out_decompressed_buffer)
{
    assert_tag_debug_untracked_jul_11_2011(57, m_buffer_left.size()>=input_buffer.size());

    c_basic_buffer<void> output_buffer(m_buffer_left, 0, input_buffer.size());
    copy_buffer(output_buffer, input_buffer);
    memxor(output_buffer.begin(), m_xor_value, output_buffer.size());
    m_buffer_left.advance_start(input_buffer.size());

    if (out_decompressed_buffer)
    {
        *out_decompressed_buffer = output_buffer;
    }

    return true;
}

bool c_xor_cache_file_decompressor::finish(c_basic_buffer<void const> * out_decompressed_buffer)
{
    if (m_buffer_left.empty())
    {
        out_decompressed_buffer->clear();
    }

    return m_buffer_left.empty();
}

c_xor_cache_file_compressor::c_xor_cache_file_compressor(c_persist_stream * output_stream, char value) :
    m_output_stream(output_stream),
    m_xor_value(value)
{
}

bool c_xor_cache_file_compressor::compress_buffer(c_basic_buffer<void const> input_buffer)
{
    c_basic_buffer<void const> input_left = input_buffer;
    while (!input_left.empty())
    {
        c_basic_buffer<void> output_chunk = m_output_stream.get_buffer();
        c_basic_buffer<void const> input_chunk(input_left, 0, output_chunk.size() > input_left.size() ? input_left.size() : output_chunk.size());

        {
            c_basic_buffer<void> write_buffer(output_chunk, 0, input_chunk.size());
            copy_buffer(write_buffer, input_chunk);
            memxor(write_buffer.begin(), m_xor_value, write_buffer.size());
            m_output_stream.commit_buffer(write_buffer);
        }

        input_left.advance_start(input_chunk.size());
    }

    return true;
}

bool c_xor_cache_file_compressor::finish(void)
{
    bool success = m_output_stream.flush();
    return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
