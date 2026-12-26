#pragma once
#ifndef __HKMEMORYALLOCATOR_H__
#define __HKMEMORYALLOCATOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkMemoryAllocator
{
public:
    struct MemoryStatistics;
    enum MemoryState;

    virtual ~hkMemoryAllocator() {}
    virtual void * blockAlloc(int numBytes) = 0;
    virtual void blockFree(void * p, int numBytes) = 0;
    virtual void * bufAlloc(int & reqNumBytesInOut);
    virtual void bufFree(void * p, int currentNumBytes, int elemSize);
};

struct hkContainerHeapAllocator
{
    hkMemoryAllocator & get(void * p);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMORYALLOCATOR_H__

