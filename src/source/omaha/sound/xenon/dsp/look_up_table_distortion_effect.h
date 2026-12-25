#pragma once
#ifndef __LOOK_UP_TABLE_DISTORTION_EFFECT_H__
#define __LOOK_UP_TABLE_DISTORTION_EFFECT_H__

/* ---------- headers */

#include "omaha\sound\xenon\xaudio_effects.h"

/* ---------- constants */

/* ---------- definitions */

class c_look_up_table_distortion_effect
{
public:
    static long EffectSize(XAUDIOFXINIT const * init, unsigned long * effect_size);
    static long CreateInstance(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOOK_UP_TABLE_DISTORTION_EFFECT_H__

