#pragma once
#ifndef __SOUND_XAUDIO_XENON_ENGINE_H__
#define __SOUND_XAUDIO_XENON_ENGINE_H__

/* ---------- headers */

#include <xtl.h>
#include <math.h>
#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\sound\xenon\xaudio_effects.h"
#include "omaha\sound\xenon\dsp\xaudio_dsp_math.h"

/* ---------- constants */

enum
{
    k_speaker_count = 6,
    k_peak_meter_channel_count = 8,
    k_peak_meter_stored_frame_count = 24,
    k_peak_meter_effect_id = 4,
    k_xaudio_effect_count = 5,
    k_xaudio_maximum_voice_count = 48,
};

enum
{
    k_meter_width = 10,
    k_meter_height = 80,
    k_meter_spacing = 14,
    k_meter_center_offset = 20,
    k_clip_light_height = 4,
};

/* ---------- definitions */

struct PEAKMETEREFFECTINIT
{
    XAUDIOFXINIT EffectInit;
    unsigned long dwNumChannels;
    unsigned long dwNumFramesStored;
};

struct PEAKMETEREFFECTDATA
{
    long bActive;
    unsigned long dwCurrentFrame;
    unsigned long dwLastClippedFrame[k_peak_meter_channel_count];
    float fAverage[k_peak_meter_channel_count];
    float fPeak[k_peak_meter_channel_count];
    float fRms[k_peak_meter_channel_count];
};

struct s_peak_meter_state
{
    s_static_array<float, k_speaker_count> seconds_since_clip;
    s_static_array<float, k_speaker_count> average;
    s_static_array<float, k_speaker_count> peak;
    s_static_array<float, k_speaker_count> rms;
};

/* ---------- prototypes */

extern bool sound_xaudio_engine_initialize(void);
extern bool sound_xaudio_engine_get_peak_meter(s_peak_meter_state * out_peak_meter_state);
extern void sound_xaudio_engine_render_debug(void);

extern long QuerySizePeakMeterEffect(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
extern long CreatePeakMeterEffect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);

/* ---------- globals */

extern bool debug_speaker_output_peak;
extern bool debug_speaker_output_rms;

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_ENGINE_H__

