#ifndef __CACHE_FILE_CODEC_HELPERS_H__
#define __CACHE_FILE_CODEC_HELPERS_H__
#pragma once

/* ---------- headers */

#include "omaha/memory/wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_persist_stream;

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
