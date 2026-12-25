#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\xenon\\dsp\\xaudio_output_ring_buffer.cpp"

/* ---------- headers */

#include "omaha\sound\xenon\dsp\xaudio_output_ring_buffer.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\runtime_state.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_xaudio_output_ring_buffer::initialize(char const * name, long ring_count)
{
	m_ring_count = ring_count;

	long ring_buffer_data_size = ring_count * sizeof(t_channel_samples) * NUMBEROF(m_frame_outputs);
	t_channel_samples * ring_buffer_raw_data = static_cast<t_channel_samples *>(runtime_state_malloc_verbose(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 21, name, NULL, ring_buffer_data_size));
	assert_tag_debug_untracked_jul_11_2011(23, ring_buffer_raw_data);

	m_current_frame_index = 0;
	for (long ring_buffer_index = 0; ring_buffer_index < NUMBEROF(m_frame_outputs); ring_buffer_index++)
	{
		m_frame_outputs[ring_buffer_index] = make_wrapped_array(ring_buffer_raw_data + ring_buffer_index * ring_count, ring_count);
	}

	reset();
	register_engine_callbacks();
}

long c_xaudio_output_ring_buffer::get_ring_count(void) const
{
	return m_ring_count;
}

float const * c_xaudio_output_ring_buffer::get_last_frame_output(long ring_index) const
{
	return m_last_frame_output && m_last_frame_output->valid_index(ring_index) ? (*m_last_frame_output)[ring_index].get_elements() : NULL;
}

void c_xaudio_output_ring_buffer::accumulate_current_frame_output(long ring_index, c_wrapped_array<float const> samples) const
{
	if (m_current_frame_output && m_current_frame_output->valid_index(ring_index))
	{
		assert_tag_debug_untracked_jul_11_2011(57, samples.count()==XAUDIOFRAMESIZE_NATIVE);

		float * destination_samples = (*m_current_frame_output)[ring_index].get_elements();
		float const * source_samples = samples.begin();
		for (long sample_index = 0; sample_index < XAUDIOFRAMESIZE_NATIVE; sample_index++)
		{
			destination_samples[sample_index] += source_samples[sample_index];
		}
	}
}

void c_xaudio_output_ring_buffer::update_on_frame_start(void)
{
	long next_frame_index = (m_current_frame_index + 1) % m_frame_outputs.get_count();

	m_last_frame_output = &m_frame_outputs[m_current_frame_index];
	m_current_frame_output = &m_frame_outputs[next_frame_index];
	memset(m_current_frame_output->get_elements(), 0, m_current_frame_output->get_total_element_size());
	m_current_frame_index = next_frame_index;
}

void c_xaudio_output_ring_buffer::reset(void)
{
	for (long ring_buffer_index = 0; ring_buffer_index < NUMBEROF(m_frame_outputs); ring_buffer_index++)
	{
		memset(m_frame_outputs[ring_buffer_index].get_elements(), 0, m_frame_outputs[ring_buffer_index].get_total_element_size());
	}
}

void c_xaudio_output_ring_buffer::register_engine_callbacks(void)
{
	XAudioRegisterEngineCallback(XAUDIOENGINECALLBACKTYPE_FRAMESTART, xaudio_frame_start_callback, this, &m_frame_start_callback);
}

/* ---------- private code */

void c_xaudio_output_ring_buffer::xaudio_frame_start_callback(void * context)
{
	c_xaudio_output_ring_buffer * output_ring_buffer = static_cast<c_xaudio_output_ring_buffer *>(context);
	output_ring_buffer->update_on_frame_start();
}
