#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\xenon\\dsp\\voice_ring_buffer_effect.cpp"

/* ---------- headers */

#include "omaha\sound\xenon\dsp\voice_ring_buffer_effect.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\math\real_math.h"

#include <math.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float c_voice_headset_ring_buffer_effect::x_remote_voice_boost = 0.0f;

/* ---------- public code */

c_voice_headset_ring_buffer_effect::c_voice_headset_ring_buffer_effect(e_voice_headset_ring_buffer_mode mode, void * context)
{
	m_mode = mode;
	m_context = context;
	m_reference_count = 1;
	m_output_ring_buffer = static_cast<c_xaudio_output_ring_buffer *>(context);
}

long c_voice_headset_ring_buffer_effect::Initialize(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator)
{
	long result = 0;
	return result;
}

long c_voice_headset_ring_buffer_effect::Process(IXAudioFrameBuffer * pInputBuffer, IXAudioFrameBuffer * pOutputBuffer)
{
	assert_tag_debug_untracked_jul_11_2011(70, pInputBuffer);

	unsigned short samples_per_frame = XAUDIOFRAMESIZE_NATIVE;
	long result = 0;
	XAUDIOFRAMEBUFDATA FrameBufferData;
	pInputBuffer->GetProcessingData(&FrameBufferData);
	assert_tag_debug_untracked_jul_11_2011(77, XAUDIOSAMPLETYPE_NATIVE == FrameBufferData.Format.SampleType);

	if (m_output_ring_buffer)
	{
		if (m_mode == _voice_headset_ring_buffer_mode_mixbin)
		{
			for (long channel_index = 0; channel_index < FrameBufferData.Format.ChannelCount; channel_index++)
			{
				m_output_ring_buffer->accumulate_current_frame_output(channel_index, make_wrapped_array(FrameBufferData.pSampleBuffer + channel_index * samples_per_frame, samples_per_frame));
			}

			pInputBuffer->Unprepare();
		}
		else if (m_mode == _voice_headset_ring_buffer_mode_output)
		{
			for (long channel_index = 0; channel_index < FrameBufferData.Format.ChannelCount; channel_index++)
			{
				float const * last_frame_output = m_output_ring_buffer->get_last_frame_output(channel_index);
				c_wrapped_array<float> samples(FrameBufferData.pSampleBuffer + channel_index * samples_per_frame, samples_per_frame);

				if (last_frame_output)
				{
					for (long sample_index = 0; sample_index < samples_per_frame; sample_index++)
					{
						samples[sample_index] += last_frame_output[sample_index] + samples[sample_index] * x_remote_voice_boost;
					}
				}
				else
				{
					for (long sample_index = 0; sample_index < samples_per_frame; sample_index++)
					{
						samples[sample_index] += 1.0f + x_remote_voice_boost;
					}
				}
			}
		}
	}

	return result;
}

long c_voice_headset_ring_buffer_effect::GetInfo(XAUDIOFXINFO * pInfo)
{
	assert_tag_debug_untracked_jul_11_2011(128, pInfo);

	pInfo->ProcessMode = m_mode == _voice_headset_ring_buffer_mode_mixbin ? 2 : (m_mode == _voice_headset_ring_buffer_mode_output ? 1 : 2);
	pInfo->ParameterCount = 0;

	return 0;
}

long c_voice_headset_ring_buffer_effect::GetParam(unsigned char ParamID, unsigned char ParamType, XAUDIOFXPARAM * pParam)
{
	assert_tag_debug_untracked_jul_11_2011(141, pParam);

	XAUDIOFXPARAM parameter = { 0.0f };
	long result = 0;

	XAudioLock(XAUDIOLOCKTYPE_LOCK);
	switch (ParamID)
	{
	default:
		result = 0x80004005;
		break;
	}
	*pParam = parameter;
	XAudioLock(XAUDIOLOCKTYPE_UNLOCK);

	return result;
}

long c_voice_headset_ring_buffer_effect::SetParam(unsigned char ParamID, unsigned char ParamType, XAUDIOFXPARAM const * pParam)
{
	long result = 0;

	assert_tag_debug_untracked_jul_11_2011(168, pParam);

	XAudioLock(XAUDIOLOCKTYPE_LOCK);
	switch (ParamID)
	{
	default:
		result = 0x80004005;
		break;
	}
	XAudioLock(XAUDIOLOCKTYPE_UNLOCK);

	return result;
}

long c_voice_headset_ring_buffer_effect::GetContext(void ** ppvContext)
{
	assert_tag_debug_untracked_jul_11_2011(190, ppvContext);

	*ppvContext = m_context;

	return 0;
}

long c_voice_headset_ring_buffer_effect::xaudio_fx_query_size(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize)
{
	assert_tag_debug_untracked_jul_11_2011(204, pInit);
	assert_tag_debug_untracked_jul_11_2011(205, pEffectSize);

	*pEffectSize = sizeof(c_voice_headset_ring_buffer_effect);

	return 0;
}

long c_voice_headset_ring_buffer_effect::xaudio_fx_create_mixbin_effect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect)
{
	assert_tag_debug_untracked_jul_11_2011(221, pInit);
	assert_tag_debug_untracked_jul_11_2011(222, ppEffect);
	assert_tag_debug_untracked_jul_11_2011(223, pAllocator);

	long result = 0;
	c_voice_headset_ring_buffer_effect * voice_effect = NULL;

	voice_effect = new(pAllocator) c_voice_headset_ring_buffer_effect(_voice_headset_ring_buffer_mode_mixbin, pInit->pContext);
	voice_effect->Initialize(pInit, pAllocator);
	*ppEffect = voice_effect;

	return result;
}

long c_voice_headset_ring_buffer_effect::xaudio_fx_create_output_effect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect)
{
	assert_tag_debug_untracked_jul_11_2011(241, pInit);
	assert_tag_debug_untracked_jul_11_2011(242, ppEffect);
	assert_tag_debug_untracked_jul_11_2011(243, pAllocator);

	long result = 0;
	c_voice_headset_ring_buffer_effect * voice_effect = NULL;

	voice_effect = new(pAllocator) c_voice_headset_ring_buffer_effect(_voice_headset_ring_buffer_mode_output, pInit->pContext);
	voice_effect->Initialize(pInit, pAllocator);
	*ppEffect = voice_effect;

	return result;
}

void * c_voice_headset_ring_buffer_effect::operator new(unsigned int size, IXAudioBatchAllocator * allocator)
{
	return allocator->Allocate(size);
}

unsigned long c_voice_headset_ring_buffer_effect::AddRef(void)
{
	unsigned long reference_count = m_reference_count + 1;
	m_reference_count = reference_count;
	return reference_count;
}

unsigned long c_voice_headset_ring_buffer_effect::Release(void)
{
	void * allocation;
	unsigned long remaining_reference_count = m_reference_count - 1;
	m_reference_count = remaining_reference_count;

	if (remaining_reference_count == 0)
	{
		allocation = this;
		operator delete(allocation);
		return 0;
	}
	else
	{
		return m_reference_count;
	}
}

void c_voice_headset_ring_buffer_effect::operator delete(void * pointer)
{
}

void c_voice_headset_ring_buffer_effect::set_remote_voice_boost(float remote_voice_boost)
{
	if (!realcmp(x_remote_voice_boost, remote_voice_boost))
	{
		XAudioLock(XAUDIOLOCKTYPE_LOCK);
		x_remote_voice_boost = remote_voice_boost;
		XAudioLock(XAUDIOLOCKTYPE_UNLOCK);
	}
}

/* ---------- private code */
