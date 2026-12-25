#pragma once
#ifndef __PHYSICAL_MEMORY_REGIONS_H__
#define __PHYSICAL_MEMORY_REGIONS_H__

/* ---------- headers */

/* ---------- constants */

enum e_physical_memory_allocation_region
{
    _physical_memory_allocation_region_xaudio = 0,
    k_physical_memory_allocation_region_count,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void * _physical_memory_region_allocate(e_physical_memory_allocation_region region, unsigned long size, long alignment_bits, char const * name);

/* ---------- globals */

/* ---------- public code */

#endif // __PHYSICAL_MEMORY_REGIONS_H__

