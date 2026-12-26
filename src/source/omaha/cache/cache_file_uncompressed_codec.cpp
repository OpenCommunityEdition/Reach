/* ---------- headers */

#include "omaha/cache/cache_file_uncompressed_codec.h"

/* ---------- constants */

extern s_tag_persistent_identifier const k_uncompressed_codec_identifier =
{
	{ 0x8129BED9, 0x05D944B9, 0xA1F20D93, 0xE30B3770 }
};

/* ---------- globals */

c_uncompressed_cache_file_builder_codec g_uncompressed_cache_file_builder_codec(k_uncompressed_codec_identifier);
c_uncompressed_cache_file_decompressor_service g_uncompressed_cache_file_runtime_decompressor_service;

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_uncompressed_codec.cpp"

c_cache_file_builder_codec *get_uncompressed_cache_file_builder_codec(void)
{
	return &g_uncompressed_cache_file_builder_codec;
}

c_cache_file_decompressor_service *get_uncompressed_cache_file_runtime_decompressor_service(void)
{
	return &g_uncompressed_cache_file_runtime_decompressor_service;
}

c_uncompressed_cache_file_builder_codec::c_uncompressed_cache_file_builder_codec(s_tag_persistent_identifier const &identifier) :
	m_identifier(identifier)
{
}

char const *c_uncompressed_cache_file_builder_codec::get_name(void)
{
	return "uncompressed";
}

s_tag_persistent_identifier c_uncompressed_cache_file_builder_codec::get_identifier(void)
{
	return m_identifier;
}

c_cache_file_decompressor_service *c_uncompressed_cache_file_builder_codec::get_decompressor_service(void)
{
	return &m_decompressor_service;
}

c_cache_file_compressor_service *c_uncompressed_cache_file_builder_codec::get_compressor_service(void)
{
	return &m_compressor_service;
}

void c_uncompressed_cache_file_decompressor_service::initialize_decompressor(t_decompressor_instance *instance)
{
	instance->construct();
}

void c_uncompressed_cache_file_compressor_service::initialize_compressor(t_compressor_instance *instance, c_persist_stream *stream)
{
	instance->construct(stream);
}

c_uncompressed_cache_file_decompressor::c_uncompressed_cache_file_decompressor(void) :
	m_bytes_processed(0)
{
}

bool c_uncompressed_cache_file_decompressor::begin(c_basic_buffer<void> output_buffer)
{
	assert_tag_debug_untracked_jul_11_2011(26, m_bytes_processed==0);
	m_output_buffer = output_buffer;
	return true;
}

bool c_uncompressed_cache_file_decompressor::decompress_buffer(c_basic_buffer<void const> input_buffer, c_basic_buffer<void const> *out_decompressed_buffer)
{
	bool success = false;
	if (input_buffer.size() + m_bytes_processed <= m_output_buffer.size())
	{
		c_basic_buffer<void> output_buffer(m_output_buffer, m_bytes_processed, input_buffer.size());
		copy_buffer(output_buffer, input_buffer);
		if (out_decompressed_buffer)
			*out_decompressed_buffer = output_buffer;
		m_bytes_processed += input_buffer.size();
		success = true;
	}
	return success;
}

bool c_uncompressed_cache_file_decompressor::finish(c_basic_buffer<void const> *out_decompressed_buffer)
{
	if (out_decompressed_buffer && m_bytes_processed == m_output_buffer.size())
		out_decompressed_buffer->clear();
	return m_bytes_processed == m_output_buffer.size();
}

c_uncompressed_cache_file_compressor::c_uncompressed_cache_file_compressor(c_persist_stream *stream) :
	m_output_stream(stream)
{
}

bool c_uncompressed_cache_file_compressor::compress_buffer(c_basic_buffer<void const> input_buffer)
{
	c_basic_buffer<void const> input_left = input_buffer;
	while (!input_left.empty())
	{
		c_basic_buffer<void> destination_buffer = m_output_stream.get_buffer();
		c_basic_buffer<void const> input_chunk(input_left, 0, destination_buffer.size() > input_left.size() ? input_left.size() : destination_buffer.size());
		c_basic_buffer<void> write_buffer(destination_buffer, 0, input_chunk.size());
		copy_buffer(write_buffer, input_chunk);
		m_output_stream.commit_buffer(write_buffer);
		input_left.advance_start(input_chunk.size());
	}
	return true;
}

bool c_uncompressed_cache_file_compressor::finish(void)
{
	bool success = m_output_stream.flush();
	return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
