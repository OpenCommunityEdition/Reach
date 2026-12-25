#pragma once
#ifndef __WAVES_EFFECT_HELPERS_H__
#define __WAVES_EFFECT_HELPERS_H__

/* ---------- headers */

#include "omaha\sound\xenon\xaudio_effects.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern int waves_bind_waveshell_functions(void);
extern void waves_register_memory_handlers(void);
extern void waves_verify_dll_versions(void);
extern long waves_query_effect_size(XAUDIOFXINIT const * init, unsigned long * effect_size);
extern long waves_create_l360_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);
extern long waves_create_q1_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);
extern long waves_create_q3_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);

/* ---------- globals */

/* ---------- public code */

#endif // __WAVES_EFFECT_HELPERS_H__

