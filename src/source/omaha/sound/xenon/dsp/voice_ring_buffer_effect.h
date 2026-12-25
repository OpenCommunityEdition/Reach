#pragma once
#ifndef __VOICE_RING_BUFFER_EFFECT_H__
#define __VOICE_RING_BUFFER_EFFECT_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\xenon\dsp\xaudio_output_ring_buffer.h"

/* ---------- constants */

static const float PI = 3.14159274f;
static const float TWO_PI = 2.0f * PI;

#define XAUDIOSAMPLETYPE_NATIVE 0

#define XAUDIOLOCKTYPE_LOCK 0x00010001
#define XAUDIOLOCKTYPE_UNLOCK 0x00010003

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

struct XAUDIOFXINIT
{
	unsigned long EffectID;
	void * pContext;
};

struct XAUDIOFXINFO
{
	unsigned char ProcessMode;
	unsigned short ParameterCount;
};

union XAUDIOFXPARAM
{
	float Float;
	unsigned long Buffer[2];
};

struct XAUDIOSAMPLEFORMAT
{
	unsigned char SampleType;
	unsigned char ChannelCount;
};

struct XAUDIOFRAMEBUFDATA
{
	XAUDIOSAMPLEFORMAT Format;
	unsigned long Flags;
	float * pSampleBuffer;
};

struct IXAudioFrameBuffer;

extern "C" long XAudioFrameBuffer_GetProcessingData(IXAudioFrameBuffer * pFrameBuffer, XAUDIOFRAMEBUFDATA * pData);
extern "C" long XAudioFrameBuffer_Unprepare(IXAudioFrameBuffer * pFrameBuffer);

struct IXAudioFrameBuffer
{
	long GetProcessingData(XAUDIOFRAMEBUFDATA * pData)
	{
		return XAudioFrameBuffer_GetProcessingData(this, pData);
	}

	long Unprepare(void)
	{
		return XAudioFrameBuffer_Unprepare(this);
	}
};

struct __declspec(novtable) IXAudioRefCount
{
	virtual unsigned long AddRef(void) = 0;
	virtual unsigned long Release(void) = 0;
};

struct __declspec(novtable) IXAudioBatchAllocator :
	public IXAudioRefCount
{
	virtual long PreAllocate(unsigned long size) = 0;
	virtual long Commit(void) = 0;
	virtual unsigned long GetSize(void) = 0;
	virtual void * Allocate(unsigned long size) = 0;
};

struct __declspec(novtable) IXAudioEffect :
	public IXAudioRefCount
{
	virtual long GetInfo(XAUDIOFXINFO * pInfo) = 0;
	virtual long GetParam(unsigned char ParamID, unsigned char ParamType, XAUDIOFXPARAM * pParam) = 0;
	virtual long SetParam(unsigned char ParamID, unsigned char ParamType, XAUDIOFXPARAM const * pParam) = 0;
	virtual long GetContext(void ** ppvContext) = 0;
	virtual long Process(IXAudioFrameBuffer * pInputBuffer, IXAudioFrameBuffer * pOutputBuffer) = 0;
	virtual long Initialize(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator) = 0;
};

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

extern "C" void XAudioLock(unsigned long lock_type);

/* ---------- globals */

/* ---------- public code */

#endif // __VOICE_RING_BUFFER_EFFECT_H__
