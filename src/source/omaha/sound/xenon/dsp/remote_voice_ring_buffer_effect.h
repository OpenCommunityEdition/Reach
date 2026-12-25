#pragma once
#ifndef __REMOTE_VOICE_RING_BUFFER_EFFECT_H__
#define __REMOTE_VOICE_RING_BUFFER_EFFECT_H__

/* ---------- headers */

#include "omaha\sound\xenon\xaudio_effects.h"

/* ---------- constants */

/* ---------- definitions */

class c_remote_voice_ring_buffer_effect
{
public:
    static long xaudio_fx_query_size(XAUDIOFXINIT const * init, unsigned long * effect_size);
    static long xaudio_fx_create_mixbin_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);
    static long xaudio_fx_create_output_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __REMOTE_VOICE_RING_BUFFER_EFFECT_H__

