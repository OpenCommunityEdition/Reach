#pragma once
#ifndef __XAUDIO_EFFECTS_H__
#define __XAUDIO_EFFECTS_H__

/* ---------- headers */

#include <math.h>

/* ---------- constants */

// XAudio 1 interface (the 9328 XDK headers only provide XAudio 2)

#define XAUDIOFRAMESIZE_NATIVE 256

#define XAUDIOLOCKTYPE_LOCK 0x00010001
#define XAUDIOLOCKTYPE_UNLOCK 0x00010003

#define XAUDIOPACKETSTATUS_XMA_BUFFER_ERROR 0x80040001L
#define XAUDIOPACKETSTATUS_XMA_PARSER_ERROR 0x80040002L
#define XAUDIOPACKETSTATUS_XMA_DECODER_HANG 0x80040003L

enum
{
    XAUDIOSAMPLETYPE_NATIVE = 0,
    XAUDIOSAMPLETYPE_16BITPCM = 2,
    XAUDIOSAMPLETYPE_XMA = 4,
};

enum
{
    XAUDIOFXPARAMTYPE_FLOAT = 1,
    XAUDIOFXPARAMTYPE_DWORD = 2,
    XAUDIOFXPARAMTYPE_DATA = 3,
};

enum
{
    XAUDIOSOURCESTATE_STARTED = 0x01,
    XAUDIOSOURCESTATE_STARTING = 0x02,
    XAUDIOSOURCESTATE_STOPPING = 0x04,
    XAUDIOSOURCESTATE_DISCONTINUITY = 0x08,
    XAUDIOSOURCESTATE_READYPACKET = 0x20,
    XAUDIOSOURCESTATE_STARVED = 0x40,
};

enum XAUDIOENGINECALLBACKTYPE
{
    XAUDIOENGINECALLBACKTYPE_FRAMESTART = 0
};

enum
{
    k_maximum_xaudio_source_streams = 6,
};

/* ---------- definitions */

struct IXAudioBatchAllocator;
struct IXAudioEffect;
struct IXAudioFrameBuffer;
struct IXAudioVoice;
struct IXAudioSourceVoice;
struct IXAudioSubmixVoice;

struct XAUDIOFXINIT
{
    unsigned char EffectId; // 0x0
    void const * pContext; // 0x4
};

struct XAUDIOFXINFO
{
    unsigned char ProcessMode; // 0x0
    unsigned short ParameterCount; // 0x2
};

union XAUDIOFXPARAM
{
    float Float;
    unsigned long Dword;
    struct
    {
        void * pBuffer; // 0x0
        unsigned long BufferSize; // 0x4
    } Data;
};

struct XAUDIOVOICEFXCHAIN
{
    unsigned char EffectCount; // 0x0
    XAUDIOFXINIT const * const * ppEffectInit; // 0x4
};

typedef long (* XAUDIOFXQUERYSIZE)(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
typedef long (* XAUDIOFXCREATE)(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);

struct XAUDIOFXTABLEENTRY
{
    unsigned char EffectId; // 0x0
    XAUDIOFXQUERYSIZE pfnQuerySize; // 0x4
    XAUDIOFXCREATE pfnCreate; // 0x8
};

struct XAUDIOFXTABLE
{
    unsigned char EffectCount; // 0x0
    XAUDIOFXTABLEENTRY const * pEffects; // 0x4
};

struct XAUDIOMASTERINGVOICEINIT
{
    XAUDIOVOICEFXCHAIN const * pEffectChain; // 0x0
    unsigned long Reserved[2]; // 0x4
};

struct XAUDIOENGINEINIT
{
    unsigned char ThreadUsage; // 0x0
    unsigned char SpeakerConfig; // 0x1
    unsigned char MaxVoiceCount; // 0x2
    XAUDIOFXTABLE const * pEffectTable; // 0x4
    XAUDIOMASTERINGVOICEINIT const * pMasteringVoiceInit; // 0x8
};

struct XAUDIOSAMPLEFORMAT
{
    unsigned char SampleType; // 0x0
    unsigned char ChannelCount; // 0x1
};

struct XAUDIOFRAMEBUFDATA
{
    XAUDIOSAMPLEFORMAT Format; // 0x0
    unsigned long Flags; // 0x4
    float * pSampleBuffer; // 0x8
};

struct XAUDIOVOICEFORMAT
{
    unsigned char SampleType; // 0x0
    unsigned char ChannelCount; // 0x1
    unsigned long SampleRate; // 0x4
};

struct XAUDIOSOURCESTREAM
{
    unsigned long SampleRate; // 0x0
    unsigned char ChannelCount; // 0x4
    unsigned char ChannelMask; // 0x5
};

struct XAUDIOSOURCEFORMAT
{
    unsigned char SampleType; // 0x0
    unsigned char Reserved[3]; // 0x1
    unsigned char NumStreams; // 0x4
    XAUDIOSOURCESTREAM Stream[k_maximum_xaudio_source_streams]; // 0x8
};

struct XAUDIOCHANNELMAPENTRY
{
    unsigned char InputChannel; // 0x0
    unsigned char OutputChannel; // 0x1
    float Volume; // 0x4
};

struct XAUDIOCHANNELMAP
{
    unsigned char EntryCount; // 0x0
    XAUDIOCHANNELMAPENTRY const * pEntries; // 0x4
};

struct XAUDIOVOICEOUTPUTENTRY
{
    IXAudioVoice * pDestVoice; // 0x0
    XAUDIOCHANNELMAP const * pChannelMap; // 0x4
};

struct XAUDIOVOICEOUTPUT
{
    unsigned char EntryCount; // 0x0
    XAUDIOVOICEOUTPUTENTRY const * pEntries; // 0x4
};

struct XAUDIOCHANNELVOLUMEENTRY
{
    unsigned char Channel; // 0x0
    float Volume; // 0x4
};

struct XAUDIOCHANNELVOLUME
{
    unsigned char EntryCount; // 0x0
    XAUDIOCHANNELVOLUMEENTRY * pEntries; // 0x4
};

struct XAUDIOVOICEOUTPUTVOLUMEENTRY
{
    unsigned char OutputIndex; // 0x0
    XAUDIOCHANNELVOLUME * pVolume; // 0x4
};

struct XAUDIOVOICEOUTPUTVOLUME
{
    unsigned char EntryCount; // 0x0
    XAUDIOVOICEOUTPUTVOLUMEENTRY * pEntries; // 0x4
};

struct XAUDIOVOICEPACKETCALLBACK
{
    void * pVoiceContext; // 0x0
    void * pPacketContext; // 0x4
    unsigned long dwCompletionReason; // 0x8
};

typedef void (* PFNXAUDIOVOICEPACKETCALLBACK)(XAUDIOVOICEPACKETCALLBACK const * callback);
typedef void (* PFNXAUDIOENGINECALLBACK)(void * context);

struct XAUDIOSOURCEVOICEINIT
{
    XAUDIOSOURCEFORMAT Format; // 0x0
    unsigned char MaxEffectCount; // 0x38
    unsigned char MaxOutputVoiceCount; // 0x39
    unsigned char MaxChannelMapEntryCount; // 0x3A
    unsigned char MaxPacketCount; // 0x3B
    float MaxPitch; // 0x3C
    unsigned long Flags; // 0x40
    XAUDIOVOICEFXCHAIN const * pEffectChain; // 0x44
    XAUDIOVOICEOUTPUT const * pVoiceOutput; // 0x48
    void * pOutputVolume; // 0x4C
    PFNXAUDIOVOICEPACKETCALLBACK pfnPacketCompletionCallback; // 0x50
    void * pfnStreamCallback; // 0x54
    void * pVoiceContext; // 0x58
};

struct XAUDIOSUBMIXVOICEINIT
{
    XAUDIOVOICEFORMAT Format; // 0x0
    unsigned char MaxOutputVoiceCount; // 0x8
    unsigned char MaxChannelMapEntryCount; // 0x9
    unsigned char ProcessingStage; // 0xA
    XAUDIOVOICEFXCHAIN const * pEffectChain; // 0xC
    XAUDIOVOICEOUTPUT const * pVoiceOutput; // 0x10
    void * pContext; // 0x14
    unsigned long Flags; // 0x18
};

struct XAUDIOLOOPREGION
{
    unsigned long LoopStartOffset; // 0x0
    unsigned long LoopEndOffset; // 0x4
    unsigned long LoopSubframe; // 0x8
};

struct XAUDIOPACKET
{
    void const * pBuffer; // 0x0
    unsigned long BufferSize; // 0x4
    unsigned long LoopCount; // 0x8
    XAUDIOLOOPREGION LoopRegions[k_maximum_xaudio_source_streams]; // 0xC
    void * pContext; // 0x54
};

struct XAUDIOSOURCEBUFFER
{
    void const * pBuffer; // 0x0
    unsigned long BufferSize; // 0x4
    unsigned long LoopCount; // 0x8
    unsigned long LoopBegin; // 0xC
    unsigned long LoopLength; // 0x10
    unsigned long PlayBegin; // 0x14
    unsigned long PlayEnd; // 0x18
    void * pContext; // 0x1C
};

/* ---------- prototypes */

extern "C"
{
    long XAudioInitialize(XAUDIOENGINEINIT const * pInit);
    long XAudioGetMasteringVoice(IXAudioVoice ** ppVoice);
    long XAudioSetDebugFlags(unsigned long Flags);
    long XAudioSetDebugPrintLevel(unsigned long Level);
    void XAudioLock(unsigned long lock_type);
    long XAudioRegisterEngineCallback(XAUDIOENGINECALLBACKTYPE type, PFNXAUDIOENGINECALLBACK callback, void * context, void ** registered_callback);
    long XAudioRegisterEffects(XAUDIOFXTABLE * pEffectTable);
    long XAudioCreateSourceVoice(XAUDIOSOURCEVOICEINIT const * pInit, IXAudioSourceVoice ** ppVoice);
    long XAudioCreateSubmixVoice(XAUDIOSUBMIXVOICEINIT const * pInit, IXAudioSubmixVoice ** ppVoice);
    long XAudioSynchStart(void);

    unsigned long XAudioVoice_Release(IXAudioVoice * pVoice);
    long XAudioVoice_GetEffectParam(IXAudioVoice * pVoice, unsigned char ChainIndex, unsigned char ParamId, unsigned char ParamType, XAUDIOFXPARAM * pParam);
    long XAudioVoice_SetEffectParam(IXAudioVoice * pVoice, unsigned char ChainIndex, unsigned char ParamId, unsigned char ParamType, XAUDIOFXPARAM const * pParam);
    long XAudioVoice_SetEffectState(IXAudioVoice * pVoice, unsigned char ChainIndex, unsigned char Enabled);

    long XAudioSourceVoice_FlushPackets(IXAudioSourceVoice * pVoice);
    long XAudioSourceVoice_SubmitSourceBuffer(IXAudioSourceVoice * pVoice, XAUDIOSOURCEBUFFER const * pBuffer, unsigned char Flags);
    long XAudioSourceVoice_FlushSourceBuffers(IXAudioSourceVoice * pVoice);
    long XAudioSourceVoice_Discontinuity(IXAudioSourceVoice * pVoice);
    long XAudioSourceVoice_GetVoiceFormat(IXAudioSourceVoice * pVoice, XAUDIOSOURCEFORMAT * pFormat);
    long XAudioSourceVoice_GetStreamPosition(IXAudioSourceVoice * pVoice, unsigned long * pPosition);
    long XAudioSourceVoice_GetPitch(IXAudioSourceVoice * pVoice, float * pPitch);

    long XAudioFrameBuffer_GetProcessingData(IXAudioFrameBuffer * pFrameBuffer, XAUDIOFRAMEBUFDATA * pData);
    long XAudioFrameBuffer_Unprepare(IXAudioFrameBuffer * pFrameBuffer);

    long XAudioQuerySourceEffectSize(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
    long XAudioCreateSourceEffect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
    long XAudioQueryRouterEffectSize(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
    long XAudioCreateRouterEffect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
    long XAudioQueryNativeRenderEffectSize(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
    long XAudioCreateNativeRenderEffect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
    long XAudioQueryReverbEffectSize(XAUDIOFXINIT const * pInit, unsigned long * pEffectSize);
    long XAudioCreateReverbEffect(XAUDIOFXINIT const * pInit, IXAudioBatchAllocator * pAllocator, IXAudioEffect ** ppEffect);
}

/* ---------- globals */

/* ---------- public code */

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
};

struct IXAudioVoice
{
    unsigned long Release(void)
    {
        return XAudioVoice_Release(this);
    }

    long GetVoiceState(unsigned char * pState);

    long GetEffectParam(unsigned char ChainIndex, unsigned char ParamId, unsigned char ParamType, XAUDIOFXPARAM * pParam)
    {
        return XAudioVoice_GetEffectParam(this, ChainIndex, ParamId, ParamType, pParam);
    }

    long SetEffectParam(unsigned char ChainIndex, unsigned char ParamId, unsigned char ParamType, XAUDIOFXPARAM const * pParam)
    {
        return XAudioVoice_SetEffectParam(this, ChainIndex, ParamId, ParamType, pParam);
    }

    long SetEffectState(unsigned char ChainIndex, unsigned char Enabled)
    {
        return XAudioVoice_SetEffectState(this, ChainIndex, Enabled);
    }

    long SetVoiceOutputVolume(XAUDIOVOICEOUTPUTVOLUME const * pVolume);
};

struct IXAudioSourceVoice :
    public IXAudioVoice
{
    long Start(unsigned char Flags);
    long Stop(unsigned char Flags);
    long SetVolume(float Volume);
    long SetPitch(float Pitch);
    long SubmitPacket(XAUDIOPACKET const * pPacket, unsigned char Flags);

    long FlushPackets(void)
    {
        return XAudioSourceVoice_FlushPackets(this);
    }

    long SubmitSourceBuffer(XAUDIOSOURCEBUFFER const * pBuffer, unsigned char Flags)
    {
        return XAudioSourceVoice_SubmitSourceBuffer(this, pBuffer, Flags);
    }

    long FlushSourceBuffers(void)
    {
        return XAudioSourceVoice_FlushSourceBuffers(this);
    }

    long Discontinuity(void)
    {
        return XAudioSourceVoice_Discontinuity(this);
    }

    long GetVoiceFormat(XAUDIOSOURCEFORMAT * pFormat)
    {
        return XAudioSourceVoice_GetVoiceFormat(this, pFormat);
    }

    long GetStreamPosition(unsigned long * pPosition)
    {
        return XAudioSourceVoice_GetStreamPosition(this, pPosition);
    }

    long GetPitch(float * pPitch)
    {
        return XAudioSourceVoice_GetPitch(this, pPitch);
    }
};

struct IXAudioSubmixVoice :
    public IXAudioVoice
{
};

inline float XAudioSampleRateToPitch(unsigned long SampleRate, unsigned long BaseSampleRate)
{
    return static_cast<float>(log(static_cast<double>(SampleRate) / static_cast<double>(BaseSampleRate)) / 0.69314718055994529);
}

inline float XAudioVolumeToDecibels(float Volume)
{
    return (float)(20.0 * log10((double)Volume));
}

extern "C"
{
    long XAudioVoice_SetVoiceOutputVolume(IXAudioVoice * pVoice, XAUDIOVOICEOUTPUTVOLUME const * pVolume);
}

inline long IXAudioVoice::SetVoiceOutputVolume(XAUDIOVOICEOUTPUTVOLUME const * pVolume)
{
    return XAudioVoice_SetVoiceOutputVolume(this, pVolume);
}

#endif // __XAUDIO_EFFECTS_H__
