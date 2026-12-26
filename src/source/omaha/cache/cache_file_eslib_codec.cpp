/* ---------- headers */

#include "omaha\cache\cache_file_eslib_codec.h"

#include "core\corelib\cseries\cseries_events.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_eslib_codec.cpp"

/* ---------- constants */

extern s_tag_persistent_identifier const k_eslib_codec_identifier = { { 0x7EDA2AB4, 0x80CF4905, 0x9343A8BD, 0xA0C7B36C } };

/* ---------- globals */

c_eslib_cache_file_decompressor_service g_eslib_cache_file_runtime_decompressor_service;
c_eslib_cache_file_builder_codec g_eslib_cache_file_builder_codec(k_eslib_codec_identifier);

/* ---------- public code */

c_cache_file_builder_codec * get_eslib_cache_file_builder_codec(void)
{
    return &g_eslib_cache_file_builder_codec;
}

c_cache_file_decompressor_service * get_eslib_cache_file_runtime_decompressor_service(void)
{
    return &g_eslib_cache_file_runtime_decompressor_service;
}

c_eslib_cache_file_builder_codec::c_eslib_cache_file_builder_codec(s_tag_persistent_identifier const & identifier) :
    m_identifier(identifier)
{
}

char const * c_eslib_cache_file_builder_codec::get_name(void)
{
    return "Eslib";
}

s_tag_persistent_identifier c_eslib_cache_file_builder_codec::get_identifier(void)
{
    return m_identifier;
}

c_cache_file_decompressor_service * c_eslib_cache_file_builder_codec::get_decompressor_service(void)
{
    return &m_decompressor_service;
}

c_cache_file_compressor_service * c_eslib_cache_file_builder_codec::get_compressor_service(void)
{
    return &m_compressor_service;
}

void c_eslib_cache_file_decompressor_service::initialize_decompressor(t_decompressor_instance * instance)
{
    instance->construct();
}

void c_eslib_cache_file_compressor_service::initialize_compressor(t_compressor_instance * instance, c_persist_stream * output_stream)
{
    instance->construct(output_stream);
}

c_eslib_cache_file_decompressor::c_eslib_cache_file_decompressor(void) :
    compression_result(0)
{
}

bool c_eslib_cache_file_decompressor::begin(c_basic_buffer<void> output_buffer)
{
    assert_tag_debug_untracked_jul_11_2011(41, m_output_buffer.empty());
    assert_tag_debug_untracked_jul_11_2011(42, m_buffer_left.empty());

    m_output_buffer = output_buffer;
    m_buffer_left = m_output_buffer;
    m_inflate.init(true, false);
    return true;
}

bool c_eslib_cache_file_decompressor::decompress_buffer(c_basic_buffer<void const> input_buffer, c_basic_buffer<void const> * out_decompressed_buffer)
{
    c_basic_buffer<void const> remaining_input = input_buffer;
    c_basic_buffer<void const> initial_buffer = m_buffer_left;

    if (compression_result == 0)
    {
        while (remaining_input.size())
        {
            c_basic_buffer<void const> input(remaining_input, 0, remaining_input.size());
            int input_size = input.size();
            int output_size = m_buffer_left.size();
            compression_result = m_inflate.decompress(
                static_cast<unsigned char const *>(input.begin()), &input_size,
                static_cast<unsigned char *>(m_buffer_left.begin()), &output_size,
                false, false, static_cast<unsigned char *>(m_output_buffer.begin()));
            m_buffer_left.advance_start(output_size);
            remaining_input.advance_start(input_size);

            if (compression_result != 0)
            {
                if (compression_result < 0)
                {
                    generate_event(_event_critical, "eslib decompression failed in decompress_buffer!, compression_result=='%d'", compression_result);
                }
                break;
            }
        }
    }

    if (out_decompressed_buffer && compression_result >= 0)
    {
        out_decompressed_buffer->set_buffer(initial_buffer.begin(), m_buffer_left.begin());
    }
    return compression_result >= 0;
}

bool c_eslib_cache_file_decompressor::finish(c_basic_buffer<void const> * out_decompressed_buffer)
{
    c_basic_buffer<void const> initial_buffer = m_buffer_left;
    if (compression_result == 0)
    {
        do
        {
            int output_size = m_buffer_left.size();
            int input_size = 0;
            compression_result = m_inflate.decompress(
                NULL, &input_size, static_cast<unsigned char *>(m_buffer_left.begin()), &output_size,
                true, false, static_cast<unsigned char *>(m_output_buffer.begin()));
            if (compression_result < 0)
            {
                generate_event(_event_critical, "eslib decompression failed in finish!, compression_result=='%d'", compression_result);
                break;
            }
            m_buffer_left.advance_start(output_size);
        }
        while (compression_result != 1);
    }
    if (out_decompressed_buffer && compression_result == 1)
    {
        out_decompressed_buffer->set_buffer(initial_buffer.begin(), m_buffer_left.begin());
    }
    m_inflate.deinit();
    return compression_result == 1;
}

c_eslib_cache_file_compressor::c_eslib_cache_file_compressor(c_persist_stream * output_stream) :
    m_output_stream(output_stream)
{
    m_deflate.init();
}

bool c_eslib_cache_file_compressor::compress_buffer(c_basic_buffer<void const> buffer)
{
    c_basic_buffer<void const> source = buffer;
    compression_result = 0;
    int input_size = -1;
    int output_size = 0;
    while (source.size())
    {
        c_basic_buffer<void> written_buffer = m_output_stream.get_buffer();
        c_basic_buffer<void const> input_left(source, 0, source.size());
        input_size = input_left.size();
        output_size = written_buffer.size();

        compression_result = m_deflate.compress(
            static_cast<unsigned char const *>(input_left.begin()), &input_size,
            static_cast<unsigned char *>(written_buffer.begin()), &output_size, 0, 128, 2, 0);
        assert_tag_debug_untracked_jul_11_2011(180, compression_result == 0);

        c_basic_buffer<void> compressed_data(written_buffer, 0, output_size);
        m_output_stream.commit_buffer(compressed_data);
        source.advance_start(input_size);
    }
    return compression_result == 0;
}

bool c_eslib_cache_file_compressor::finish(void)
{
    assert_tag_debug_untracked_jul_11_2011(196, compression_result == 0);
    do
    {
        c_basic_buffer<void> output = m_output_stream.get_buffer();
        int output_size = output.size();
        int input_size = 0;
        compression_result = m_deflate.compress(
            reinterpret_cast<unsigned char const *>(""), &input_size,
            static_cast<unsigned char *>(output.begin()), &output_size, 1, 128, 2, 0);
        assert_tag_debug_untracked_jul_11_2011(205, compression_result >= 0);
        c_basic_buffer<void> compressed_data(output, 0, output_size);
        m_output_stream.commit_buffer(compressed_data);
    }
    while (compression_result != 1);
    assert_tag_debug_untracked_jul_11_2011(211, compression_result == 1);
    bool success = m_output_stream.flush() && compression_result == 1;
    return success;
}
