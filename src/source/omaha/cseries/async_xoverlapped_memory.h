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

/* ---------- globals */

/* ---------- public code */

inline void * operator new(unsigned int size, void * placement_buffer, e_overlapped_allocation_marker unused)
{
    return placement_buffer;
}

#endif // __ASYNC_XOVERLAPPED_MEMORY_H__
