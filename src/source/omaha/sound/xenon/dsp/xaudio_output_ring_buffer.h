#pragma once
#ifndef __XAUDIO_OUTPUT_RING_BUFFER_H__
#define __XAUDIO_OUTPUT_RING_BUFFER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

#define XAUDIOFRAMESIZE_NATIVE 256

/* ---------- definitions */

enum XAUDIOENGINECALLBACKTYPE
{
	XAUDIOENGINECALLBACKTYPE_FRAMESTART = 0
};

typedef void (*PFNXAUDIOENGINECALLBACK)(void * context);

class c_xaudio_output_ring_buffer
{
public:
	typedef s_static_array<float, XAUDIOFRAMESIZE_NATIVE> t_channel_samples;

	void initialize(char const * name, long ring_count);
	long get_ring_count(void) const;
	float const * get_last_frame_output(long ring_index) const;
	void accumulate_current_frame_output(long ring_index, c_wrapped_array<float const> samples) const;
	void update_on_frame_start(void);
	void reset(void);
	void register_engine_callbacks(void);

private:
	static void xaudio_frame_start_callback(void * context);

	s_static_array<c_wrapped_array<t_channel_samples>, 2> m_frame_outputs;
	long m_ring_count;
	long m_current_frame_index;
	c_wrapped_array<t_channel_samples> const * m_last_frame_output;
	c_wrapped_array<t_channel_samples> * m_current_frame_output;
	void * m_frame_start_callback;
};

/* ---------- prototypes */

extern "C" long XAudioRegisterEngineCallback(XAUDIOENGINECALLBACKTYPE type, PFNXAUDIOENGINECALLBACK callback, void * context, void ** registered_callback);

/* ---------- globals */

/* ---------- public code */

#endif // __XAUDIO_OUTPUT_RING_BUFFER_H__
