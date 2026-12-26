#pragma once
#ifndef __CACHE_FILE_UNCOMPRESSED_CODEC_H__
#define __CACHE_FILE_UNCOMPRESSED_CODEC_H__

/* ---------- headers */

#include "omaha/cache/cache_file_codec_helpers.h"
#include "omaha/tag_files/tag_group_series.h"

/* ---------- constants */

/* ---------- definitions */

class c_uncompressed_cache_file_decompressor :
	public c_cache_file_decompressor
{
public:
	c_uncompressed_cache_file_decompressor(void);
	virtual bool begin(c_basic_buffer<void> output_buffer);
	virtual bool decompress_buffer(c_basic_buffer<void const> input_buffer, c_basic_buffer<void const> *out_decompressed_buffer);
	virtual bool finish(c_basic_buffer<void const> *out_decompressed_buffer);

private:
	unsigned long m_bytes_processed;
	c_basic_buffer<void> m_output_buffer;
};

class c_uncompressed_cache_file_compressor :
	public c_cache_file_compressor
{
public:
	c_uncompressed_cache_file_compressor(c_persist_stream *stream);
	virtual bool compress_buffer(c_basic_buffer<void const> input_buffer);
	virtual bool finish(void);

private:
	c_bufferred_output_stream m_output_stream;
};

// This codec has four-byte alignment, but its opaque storage uses eight-byte
// alignment so that the live pointer follows the entire rounded allocation.
template<>
class c_opaque_data<c_uncompressed_cache_file_compressor, sizeof(c_uncompressed_cache_file_compressor), 8>
{
	typedef c_uncompressed_cache_file_compressor t_codec;

public:
	t_codec *get(void)
	{
		t_codec *result = reinterpret_cast<t_codec *>((reinterpret_cast<unsigned long>(m_storage) + (__alignof(t_codec) - 1)) & ~(__alignof(t_codec) - 1));
		return result;
	}

	t_codec const *get_const(void) const
	{
		return reinterpret_cast<t_codec const *>(m_storage);
	}

protected:
	__declspec(align(8)) unsigned char m_storage[sizeof(t_codec)];
};

class c_uncompressed_cache_file_decompressor_service :
	public c_single_instance_cache_file_decompressor_service<c_uncompressed_cache_file_decompressor>
{
protected:
	virtual void initialize_decompressor(t_decompressor_instance *instance);
};

class c_uncompressed_cache_file_compressor_service :
	public c_single_instance_cache_file_compressor_service<c_uncompressed_cache_file_compressor>
{
protected:
	virtual void initialize_compressor(t_compressor_instance *instance, c_persist_stream *stream);
};

class c_uncompressed_cache_file_builder_codec :
	public c_cache_file_builder_codec
{
public:
	c_uncompressed_cache_file_builder_codec(s_tag_persistent_identifier const &identifier);
	virtual char const *get_name(void);
	virtual s_tag_persistent_identifier get_identifier(void);
	virtual c_cache_file_decompressor_service *get_decompressor_service(void);
	virtual c_cache_file_compressor_service *get_compressor_service(void);

private:
	s_tag_persistent_identifier m_identifier;
	c_uncompressed_cache_file_decompressor_service m_decompressor_service;
	c_uncompressed_cache_file_compressor_service m_compressor_service;
};

/* ---------- prototypes */

c_cache_file_builder_codec *get_uncompressed_cache_file_builder_codec(void);
c_cache_file_decompressor_service *get_uncompressed_cache_file_runtime_decompressor_service(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_UNCOMPRESSED_CODEC_H__

