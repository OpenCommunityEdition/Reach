#pragma once
#ifndef __WAVES_EFFECT_HELPERS_H__
#define __WAVES_EFFECT_HELPERS_H__

/* ---------- headers */

#include "omaha\sound\xenon\xaudio_effects.h"

#include <string>

/* ---------- constants */

enum e_waves_dll
{
    _waves_dll_library = 0,
    _waves_dll_waveshell,
    _waves_dll_l360,
    _waves_dll_q10,

    k_number_of_waves_dlls,
};

enum
{
    k_waves_sample_rate = 48000,
    k_waves_maximum_channel_count = 6,
};

/* ---------- definitions */

struct HINSTANCE__;

struct s_waves_dll_version
{
    unsigned long major; // 0x0
    unsigned long minor; // 0x4
};

// one entry per channel handed to the waveshell process entry point
struct s_waves_channel_buffer
{
    float * samples; // 0x0
    long stride; // 0x4
    long reserved[3]; // 0x8
};

typedef void * (* waves_allocate_function)(long size);
typedef void (* waves_free_function)(void * pointer);
typedef void * (* waves_reallocate_function)(void * pointer, long size);

typedef int (* waves_get_version_function)(void * reserved, unsigned long * major, unsigned long * minor);
typedef void * (* waveshell_open_function)(char const * dsp_name, unsigned long sample_rate, long flags);
typedef int (* waveshell_load_preset_function)(void * dsp, void const * preset, long preset_index);
typedef void (* waveshell_process_function)(
    void * dsp,
    unsigned long input_channel_count,
    unsigned long input_sample_count,
    s_waves_channel_buffer const * input_buffers,
    unsigned long output_channel_count,
    unsigned long maximum_output_samples,
    unsigned long * output_sample_count,
    s_waves_channel_buffer * output_buffers,
    long flags);
typedef void (* waveshell_set_memory_handlers_function)(
    waves_allocate_function allocate,
    waves_free_function free,
    waves_reallocate_function reallocate);
typedef int (* waveshell_set_parameter_function)(void * dsp, long parameter_index, double value);
typedef int (* waveshell_get_parameter_function)(void * dsp, long parameter_index, double * value);

class CWavesEffect :
    public IXAudioEffect
{
public:
    CWavesEffect(void * context, char const * dsp_name, unsigned int sample_rate, unsigned int channel_count);

    virtual unsigned long AddRef(void);
    virtual unsigned long Release(void);
    virtual long GetInfo(XAUDIOFXINFO * pInfo);
    virtual long GetParam(unsigned char nParamID, unsigned char nParamType, XAUDIOFXPARAM * pParam);
    virtual long SetParam(unsigned char nParamID, unsigned char nParamType, XAUDIOFXPARAM const * pParam);
    virtual long GetContext(void ** ppvContext);
    virtual long Process(IXAudioFrameBuffer * pInputBuffer, IXAudioFrameBuffer * pOutputBuffer);

    static void * operator new(unsigned int size, IXAudioBatchAllocator * allocator);
    static void operator delete(void * pointer);

private:
    int LoadPreset(char const * preset_name);

    void * m_context; // 0x4
    unsigned long m_reference_count; // 0x8
    unsigned long m_channel_count; // 0xC
    void * m_dsp; // 0x10
    std::string m_dsp_name; // 0x14
};

/* ---------- prototypes */

extern void * waves_alloc(long size);
extern void waves_free(void * pointer);
extern void * waves_realloc(void * pointer, long size);
extern void waves_verify_dll_version(void * dsp, char * dsp_name);
extern HINSTANCE__ * waves_verify_dll_version(e_waves_dll waves_dll);

extern int waves_bind_waveshell_functions(void);
extern void waves_register_memory_handlers(void);
extern void waves_verify_dll_versions(void);
extern long waves_query_effect_size(XAUDIOFXINIT const * init, unsigned long * effect_size);
extern long waves_create_l360_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);
extern long waves_create_q1_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);
extern long waves_create_q3_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);
extern long waves_create_q4_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);
extern long waves_create_q6_effect(XAUDIOFXINIT const * init, IXAudioBatchAllocator * allocator, IXAudioEffect ** effect);

/* ---------- globals */

extern char const * waves_dll_path[k_number_of_waves_dlls];

/* ---------- public code */

#endif // __WAVES_EFFECT_HELPERS_H__

