#ifndef __CACHE_FILE_CODEC_HELPERS_H__
#define __CACHE_FILE_CODEC_HELPERS_H__
#pragma once

/* ---------- headers */

#include "omaha/cache/cache_file_runtime_codecs.h"

#include "omaha/memory/wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_persist_stream;

struct s_tag_persistent_identifier;

class c_cache_file_compressor
{
public:
	virtual bool compress_buffer(c_basic_buffer<void const> input_buffer) = 0;
	virtual bool finish(void) = 0;
};

class c_cache_file_decompressor_service
{
public:
	virtual bool decompressor_available(void) = 0;
	virtual c_cache_file_decompressor *create_decompressor(void) = 0;
	virtual c_cache_file_decompressor *begin_decompression(c_basic_buffer<void> output_buffer) = 0;
	virtual void dispose_decompressor(c_cache_file_decompressor *decompressor) = 0;
};

class c_cache_file_compressor_service
{
public:
	virtual c_cache_file_compressor *begin_compression(c_persist_stream *stream) = 0;
	virtual void dispose_compressor(c_cache_file_compressor *compressor) = 0;
};

class c_cache_file_builder_codec
{
public:
	virtual char const *get_name(void) = 0;
	virtual s_tag_persistent_identifier get_identifier(void) = 0;
	virtual c_cache_file_decompressor_service *get_decompressor_service(void) = 0;
	virtual c_cache_file_compressor_service *get_compressor_service(void) = 0;
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_codec_helpers.h"

template<typename t_decompressor>
class c_single_instance_cache_file_decompressor_service :
	public c_cache_file_decompressor_service
{
public:
	virtual bool decompressor_available(void)
	{
		return !m_decompressor_instance.alive();
	}

	virtual c_cache_file_decompressor *create_decompressor(void)
	{
		assert_tag_debug_untracked_jul_11_2011(28, !m_decompressor_instance.alive());
		initialize_decompressor(&m_decompressor_instance);
		assert_tag_debug_untracked_jul_11_2011(30, m_decompressor_instance.alive());
		return m_decompressor_instance.get();
	}

	virtual c_cache_file_decompressor *begin_decompression(c_basic_buffer<void> output_buffer)
	{
		assert_tag_debug_untracked_jul_11_2011(38, !m_decompressor_instance.alive());
		initialize_decompressor(&m_decompressor_instance);
		assert_tag_debug_untracked_jul_11_2011(40, m_decompressor_instance.alive());
		bool must_succeed = m_decompressor_instance.get()->begin(output_buffer);
		assert_tag_debug_untracked_jul_11_2011(43, must_succeed);
		return m_decompressor_instance.get();
	}

	virtual void dispose_decompressor(c_cache_file_decompressor *decompressor)
	{
		assert_tag_debug_untracked_jul_11_2011(51, m_decompressor_instance.alive());
		assert_tag_debug_untracked_jul_11_2011(52, m_decompressor_instance.get()==decompressor);
		m_decompressor_instance.destruct();
		assert_tag_debug_untracked_jul_11_2011(56, !m_decompressor_instance.alive());
	}

protected:
	typedef c_typed_opaque_data<t_decompressor, sizeof(t_decompressor), 8> t_decompressor_instance;
	virtual void initialize_decompressor(t_decompressor_instance *instance) = 0;

private:
	__declspec(align(8)) t_decompressor_instance m_decompressor_instance;
};

template<typename t_compressor>
class c_single_instance_cache_file_compressor_service :
	public c_cache_file_compressor_service
{
public:
	virtual c_cache_file_compressor *begin_compression(c_persist_stream *stream)
	{
		assert_tag_debug_untracked_jul_11_2011(100, !m_compressor_instance.alive());
		initialize_compressor(&m_compressor_instance, stream);
		assert_tag_debug_untracked_jul_11_2011(102, m_compressor_instance.alive());
		return m_compressor_instance.get();
	}

	virtual void dispose_compressor(c_cache_file_compressor *compressor)
	{
		assert_tag_debug_untracked_jul_11_2011(110, m_compressor_instance.alive());
		assert_tag_debug_untracked_jul_11_2011(111, m_compressor_instance.get()==compressor);
		m_compressor_instance.destruct();
		assert_tag_debug_untracked_jul_11_2011(115, !m_compressor_instance.alive());
	}

protected:
	typedef c_typed_opaque_data<t_compressor, sizeof(t_compressor), 8> t_compressor_instance;
	virtual void initialize_compressor(t_compressor_instance *instance, c_persist_stream *stream) = 0;

private:
	__declspec(align(8)) t_compressor_instance m_compressor_instance;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

class c_bufferred_output_stream
{
public:
	c_bufferred_output_stream(c_persist_stream * output_stream);
	~c_bufferred_output_stream(void);

	c_basic_buffer<void> get_buffer(void);
	void commit_buffer(c_basic_buffer<void> finished_buffer);
	bool flush(void);
	void flunk(void);

private:
	enum
	{
		k_buffer_size = 16 * 1024
	};

	c_persist_stream * m_output_stream;
	bool m_failed;
	unsigned char m_buffer[k_buffer_size];
	c_basic_buffer<void> m_write_buffer;
	c_basic_buffer<void> m_buffer_left;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_CODEC_HELPERS_H__
