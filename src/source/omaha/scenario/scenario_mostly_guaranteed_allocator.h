#pragma once
#ifndef __SCENARIO_MOSTLY_GUARANTEED_ALLOCATOR_H__
#define __SCENARIO_MOSTLY_GUARANTEED_ALLOCATOR_H__

/* ---------- headers */

#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\cache\optional_cache.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_tracked_allocation_base : public c_allocation_interface
{
public:
    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name);
    virtual void deallocate(void * ptr, char const * file, long line);

private:
    virtual void * allocate_internal(unsigned int size) = 0;
    virtual void deallocate_internal(void * ptr) = 0;
};

class c_scenario_mostly_guaranteed_allocation : public c_tracked_allocation_base, public c_optional_cache_user_callback
{
public:
    enum e_allocation_type
    {
        _allocation_type_none = -1,
        _allocation_type_resource_stoler = 1,
    };

    c_scenario_mostly_guaranteed_allocation(void);

private:
    virtual char const * get_name(void);
    virtual void get_memory_configuration(e_map_memory_configuration memory_configuration, s_optional_cache_user_memory_configuration * out_configuration);
    virtual void idle(void const * pointer);
    virtual void terminate(void const * pointer);
    virtual void * allocate_internal(unsigned int size);
    virtual void deallocate_internal(void * ptr);

    e_allocation_type m_allocation_type;
    c_basic_buffer<void> m_allocation;
};

/* ---------- prototypes */

c_allocation_interface * scenario_mostly_guaranteed_allocator_initialize(void);
void scenario_mostly_guaranteed_allocator_dispose(void);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_MOSTLY_GUARANTEED_ALLOCATOR_H__

