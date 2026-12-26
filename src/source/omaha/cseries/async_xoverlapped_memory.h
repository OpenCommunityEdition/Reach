#pragma once
#ifndef __ASYNC_XOVERLAPPED_MEMORY_H__
#define __ASYNC_XOVERLAPPED_MEMORY_H__

/* ---------- headers */

/* ---------- constants */

enum e_overlapped_allocation_marker
{
    _overlapped_allocation_marker = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void overlapped_memory_initialize(void);
extern void overlapped_memory_dispose(void);
extern void * overlapped_malloc_tracked(unsigned int size, char const * file, long line);
extern void overlapped_free(void const * pointer);
extern void * operator new(unsigned int size, char const * file, long line, e_overlapped_allocation_marker unused);

/* ---------- globals */

/* ---------- public code */

inline void * operator new(unsigned int size, void * placement_buffer, e_overlapped_allocation_marker unused)
{
    return placement_buffer;
}

#endif // __ASYNC_XOVERLAPPED_MEMORY_H__
