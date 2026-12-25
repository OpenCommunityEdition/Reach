#pragma once
#ifndef __PHYSICAL_MEMORY_REGIONS_H__
#define __PHYSICAL_MEMORY_REGIONS_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum e_physical_memory_allocation_region
{
    _physical_memory_allocation_region_xaudio = 0,
    k_physical_memory_allocation_region_count,
};

/* ---------- definitions */

struct s_physical_memory_allocation_region_definition
{
    char const * name;
    unsigned long size;
    bool write_combined;
};

class c_physical_memory_allocation_region
{
public:
    void initialize(c_basic_buffer<void> range);
    void * allocate(char const * region_name, char const * allocation_name, unsigned long size, long alignment_bits);

private:
    c_basic_buffer<void> m_allocation_range;
    c_basic_buffer<void> m_range_left;
};

struct s_physical_memory_allocation_region_globals
{
    s_static_array<c_physical_memory_allocation_region, k_physical_memory_allocation_region_count> regions;
};

/* ---------- prototypes */

extern void physical_memory_regions_initialize(void);
extern c_physical_memory_allocation_region * get_allocation_region(e_physical_memory_allocation_region region);
extern void physical_memory_regions_dispose(void);
extern void * _physical_memory_region_allocate(e_physical_memory_allocation_region region, unsigned long size, long alignment_bits, char const * name);

/* ---------- globals */

/* ---------- public code */

#endif // __PHYSICAL_MEMORY_REGIONS_H__
