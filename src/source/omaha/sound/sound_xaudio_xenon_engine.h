#pragma once
#ifndef __SOUND_XAUDIO_XENON_ENGINE_H__
#define __SOUND_XAUDIO_XENON_ENGINE_H__

/* ---------- headers */

#include <xtl.h>
#include <math.h>
#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

static float const PI = 3.14159265f;
static float const TWO_PI = 2.0f * PI;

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
    XAUDIOFXPARAMTYPE_DATA = 3,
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

// XAudio 1 interface (the 9328 XDK headers only provide XAudio 2)

struct IXAudioBatchAllocator;
struct IXAudioEffect;

struct XAUDIOFXINIT
{
    unsigned char EffectId;
    void const * pContext;
};

union XAUDIOFXPARAM
{
    struct
    {
        void * pBuffer;
        unsigned long BufferSize;
    } Data;
    __int64 Value;
};

struct XAUDIOFXCHAIN
{
    unsigned char EffectCount;
    XAUDIOFXINIT const * const * ppEffectInit;
};

typedef long (* XAUDIOFXQUERYSIZE)(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
typedef long (* XAUDIOFXCREATE)(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);

struct XAUDIOFXTABLEENTRY
{
    unsigned char EffectId;
    XAUDIOFXQUERYSIZE pfnQuerySize;
    XAUDIOFXCREATE pfnCreate;
};

struct XAUDIOFXTABLE
{
    unsigned char EffectCount;
    XAUDIOFXTABLEENTRY const * pEffects;
};

struct XAUDIOMASTERINGVOICEINIT
{
    XAUDIOFXCHAIN const * pEffectChain;
    unsigned long Reserved[2];
};

struct XAUDIOENGINEINIT
{
    unsigned char ThreadUsage;
    unsigned char SpeakerConfig;
    unsigned char MaxVoiceCount;
    XAUDIOFXTABLE const * pEffectTable;
    XAUDIOMASTERINGVOICEINIT const * pMasteringVoiceInit;
};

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

struct IXAudioVoice;

extern "C"
{
    long XAudioInitialize(XAUDIOENGINEINIT const * pInit);
    long XAudioGetMasteringVoice(IXAudioVoice ** ppVoice);
    long XAudioSetDebugFlags(unsigned long Flags);
    long XAudioSetDebugPrintLevel(unsigned long Level);
    long XAudioVoice_GetEffectParam(IXAudioVoice * pVoice, unsigned char ChainIndex, unsigned char ParamId, unsigned char ParamType, XAUDIOFXPARAM * pParam);
    long XAudioQuerySourceEffectSize(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
    long XAudioCreateSourceEffect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
    long XAudioQueryRouterEffectSize(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
    long XAudioCreateRouterEffect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
    long XAudioQueryNativeRenderEffectSize(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
    long XAudioCreateNativeRenderEffect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
    long XAudioQueryReverbEffectSize(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
    long XAudioCreateReverbEffect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
}

struct IXAudioVoice
{
    long GetEffectParam(unsigned char ChainIndex, unsigned char ParamId, unsigned char ParamType, XAUDIOFXPARAM * pParam)
    {
        return XAudioVoice_GetEffectParam(this, ChainIndex, ParamId, ParamType, pParam);
    }
};

inline float XAudioVolumeToDecibels(float Volume)
{
    return (float)(20.0 * log10((double)Volume));
}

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

