#pragma once
#ifndef __VOICE_RING_BUFFER_EFFECT_H__
#define __VOICE_RING_BUFFER_EFFECT_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\xenon\dsp\xaudio_dsp_math.h"
#include "omaha\sound\xenon\dsp\xaudio_output_ring_buffer.h"
#include "omaha\sound\xenon\xaudio_effects.h"

/* ---------- constants */

enum e_voice_headset_ring_buffer_mode
{
	_voice_headset_ring_buffer_mode_mixbin = 0,
	_voice_headset_ring_buffer_mode_output
};

/* ---------- definitions */

template<>
template<>
inline c_wrapped_array<float const>::c_wrapped_array(c_wrapped_array<float> const & other)
{
	set_elements(other.get_elements(), other.count());
}

class c_voice_headset_ring_buffer_effect :
	public IXAudioEffect
{
public:
	c_voice_headset_ring_buffer_effect(e_voice_headset_ring_buffer_mode mode, void * context);

	virtual long Initialize(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator);
	virtual long Process(IXAudioFrameBuffer * pInputBuffer, IXAudioFrameBuffer * pOutputBuffer);
	virtual long GetInfo(XAUDIOFXINFO * pInfo);
	virtual long GetParam(unsigned char ParamID, unsigned char ParamType, XAUDIOFXPARAM * pParam);
	virtual long SetParam(unsigned char ParamID, unsigned char ParamType, XAUDIOFXPARAM const * pParam);
	virtual long GetContext(void ** ppvContext);
	virtual unsigned long AddRef(void);
	virtual unsigned long Release(void);

	static long xaudio_fx_query_size(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
	static long xaudio_fx_create_mixbin_effect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
	static long xaudio_fx_create_output_effect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
	static void set_remote_voice_boost(float remote_voice_boost);

	static void * operator new(unsigned int size, IXAudioBatchAllocator * allocator);
	static void operator delete(void * pointer);

private:
	void * m_context;
	unsigned long m_reference_count;
	c_xaudio_output_ring_buffer * m_output_ring_buffer;
	e_voice_headset_ring_buffer_mode m_mode;

	static float x_remote_voice_boost;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __VOICE_RING_BUFFER_EFFECT_H__
