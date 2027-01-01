#pragma once
#ifndef __HKMEMORYROUTER_H__
#define __HKMEMORYROUTER_H__

/* ---------- headers */

#include "havok\hkbase\hkMemoryAllocator.h"

/* ---------- constants */

/* ---------- definitions */

template<typename T>
class hkPadSpu
{
public:
    hkPadSpu() {}
    void operator=(T value);
    operator T() const;

private:
    T m_value;
};

struct hkStackMemory
{
    hkStackMemory();
    ~hkStackMemory();

    hkPadSpu<void *> m_next;
    hkPadSpu<void *> m_start;
    hkPadSpu<void *> m_end;
};

class hkMemoryRouter
{
public:
    hkMemoryRouter();
    static void replaceInstance(hkMemoryRouter * router);
    static hkMemoryRouter * getInstancePtr();
    static hkMemoryRouter & getInstance();
    hkMemoryAllocator & heap();
    static void * alignedAlloc(hkMemoryAllocator & allocator, int size, int alignment);
    static void alignedFree(hkMemoryAllocator & allocator, void * p);
    static void * easyAlloc(hkMemoryAllocator & allocator, int size);
    static void easyFree(hkMemoryAllocator & allocator, void * p);
    void resetPeakMemoryStatistics();

private:
    struct __declspec(align(16)) AllocationHeader
    {
        hkMemoryAllocator * m_allocator;
        int m_size;
        int m_offset;
    };

    hkStackMemory m_stack;
    hkMemoryAllocator * m_temp;
    hkMemoryAllocator * m_heap;
    hkMemoryAllocator * m_debug;
    hkMemoryAllocator * m_solver;
    hkMemoryAllocator * m_global;
    void * m_userData;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMORYROUTER_H__

