#pragma once
#ifndef __PLATFORM_ALLOCATORS_XENON_H__
#define __PLATFORM_ALLOCATORS_XENON_H__

/* ---------- headers */

#include <xtl.h>

/* ---------- constants */

/* ---------- definitions */

class c_allocation_override_xenon
{
public:
    virtual void * allocate(unsigned int size, XALLOC_ATTRIBUTES attributes) = 0;
    virtual void deallocate(void * address, XALLOC_ATTRIBUTES attributes) = 0;
    virtual unsigned int allocation_size(void * address, XALLOC_ATTRIBUTES attributes) = 0;
};

/* ---------- prototypes */

extern void allocation_override_xenon_register(XALLOC_ALLOCATOR_IDS allocator_id, c_allocation_override_xenon * allocation_override);
extern void allocation_override_xenon_deregister(XALLOC_ALLOCATOR_IDS allocator_id, c_allocation_override_xenon * allocation_override);

/* ---------- globals */

/* ---------- public code */

#endif // __PLATFORM_ALLOCATORS_XENON_H__

