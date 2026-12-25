#pragma once
#ifndef __ROCKALL_HEAP_H__
#define __ROCKALL_HEAP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_rockall_heap
{
public:
    void * allocate(long size);
    void deallocate(void * pointer);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ROCKALL_HEAP_H__

