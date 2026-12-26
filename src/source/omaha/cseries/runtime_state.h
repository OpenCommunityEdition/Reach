#pragma once
#ifndef __RUNTIME_STATE_H__
#define __RUNTIME_STATE_H__

/* ---------- headers */

#include "foundation\baselib\memory\allocation_interface.h"

/* ---------- constants */

enum
{
    k_runtime_state_size = 0x3B0000,
};

/* ---------- definitions */

struct s_runtime_state_globals
{
    bool locked;
    void * base_address;
    long allocated_size;
    unsigned long size_checksum;
};

class c_runtime_state_allocation : public c_allocation_interface
{
public:
    c_runtime_state_allocation(void);
    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name);
    virtual void deallocate(void * ptr, char const * file, long line);
};

/* ---------- prototypes */

extern void runtime_state_shell_initialize(void);
extern void runtime_state_shell_dispose(void);
extern void runtime_state_adjust_available_region(unsigned long old_allocated_size, unsigned long new_allocated_size);
extern void runtime_state_initialize(void);
extern void runtime_state_dispose(void);
extern void runtime_state_initialize_for_new_map(void);
extern void runtime_state_dispose_from_old_map(void);
extern void * runtime_state_malloc_verbose(char const * file, long line, char const * name, char const * type, long size);
extern void * runtime_state_malloc_aligned_verbose(char const * file, long line, char const * name, char const * type, long size, long alignment_bits);
extern void const * runtime_state_get_buffer_address(long * buffer_size);

/* ---------- globals */

extern class c_allocation_interface * g_runtime_state_allocation;

/* ---------- public code */

#endif // __RUNTIME_STATE_H__
