/* ---------- headers */

#include "omaha/cache/cache_file_codec_helpers.h"
#include "omaha/memory/persist.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_codec_helpers.cpp"

c_bufferred_output_stream::c_bufferred_output_stream(c_persist_stream * output_stream) :
	m_output_stream(output_stream),
	m_failed(false),
	m_write_buffer(m_buffer, sizeof(m_buffer))
{
	m_buffer_left = m_write_buffer;
}

c_bufferred_output_stream::~c_bufferred_output_stream(void)
{
	vassert_tag_debug_untracked_jul_11_2011(26, m_failed || m_buffer_left.begin() == m_write_buffer.begin(), "forget to flush?");
}

c_basic_buffer<void> c_bufferred_output_stream::get_buffer(void)
{
	return m_buffer_left;
}

void c_bufferred_output_stream::commit_buffer(c_basic_buffer<void> finished_buffer)
{
	assert_tag_debug_untracked_jul_11_2011(41, !m_failed);

	assert_tag_debug_untracked_jul_11_2011(43, m_buffer_left.begin()==finished_buffer.begin());
	assert_tag_debug_untracked_jul_11_2011(44, buffer_in_buffer(finished_buffer, m_buffer_left));

	m_buffer_left.advance_start(finished_buffer.size());
	assert_tag_debug_untracked_jul_11_2011(47, m_buffer_left.begin()==finished_buffer.end());

	if (m_buffer_left.empty())
	{
		bool must_succeed = flush();
		assert_tag_debug_untracked_jul_11_2011(52, must_succeed);
	}

	assert_tag_debug_untracked_jul_11_2011(55, !m_buffer_left.empty());
}

bool c_bufferred_output_stream::flush(void)
{
	assert_tag_debug_untracked_jul_11_2011(63, !m_failed);

	assert_tag_debug_untracked_jul_11_2011(65, buffer_in_buffer(m_buffer_left, m_write_buffer));
	assert_tag_debug_untracked_jul_11_2011(66, m_buffer_left.end()==m_write_buffer.end());

	c_basic_buffer<void> write_buffer(m_write_buffer.begin(), m_buffer_left.begin());
	bool success;
	if (write_buffer.empty())
	{
		success = true;
	}
	else
	{
		success = m_output_stream->write(write_buffer.begin(), write_buffer.size());
		assert_tag_debug_untracked_jul_11_2011(79, success);
	}

	m_buffer_left = m_write_buffer;
	return success;
}

void c_bufferred_output_stream::flunk(void)
{
	m_failed = true;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
