#pragma once
#ifndef __SOUND_XENON_SHELL_H__
#define __SOUND_XENON_SHELL_H__

/* ---------- headers */

#include "foundation\baselib\memory\platform\platform_allocators_xenon.h"

/* ---------- constants */

enum e_xaudio_allocation_type
{
    _xaudio_allocation_type_internal = 0,
    _xaudio_allocation_type_batch_allocator,
    _xaudio_allocation_type_frame_buffer,
    _xaudio_allocation_type_effect,
    _xaudio_allocation_type_effect_manager,
    _xaudio_allocation_type_engine,
    _xaudio_allocation_type_voice,
    _xaudio_allocation_type_xma_driver,
    _xaudio_allocation_type_event,
};

/* ---------- definitions */

class c_sound_allocation_override_xenon :
    public c_allocation_override_xenon
{
public:
    virtual void * allocate(unsigned int size, XALLOC_ATTRIBUTES attributes);
    virtual void deallocate(void * address, XALLOC_ATTRIBUTES attributes);
    virtual unsigned int allocation_size(void * address, XALLOC_ATTRIBUTES attributes);
};

/* ---------- prototypes */

extern void shell_sound_memory_initialize(void);
extern void shell_sound_memory_dispose(void);
extern char const * xaudio_allocation_type_name(unsigned long allocation_type);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XENON_SHELL_H__

