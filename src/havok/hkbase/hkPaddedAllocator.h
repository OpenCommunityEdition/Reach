#pragma once
#ifndef __HKPADDEDALLOCATOR_H__
#define __HKPADDEDALLOCATOR_H__

/* ---------- headers */

#include "havok\hkbase\hkMemoryAllocator.h"

/* ---------- constants */

/* ---------- definitions */

class hkPaddedAllocator : public hkMemoryAllocator
{
public:
    struct Cinfo
    {
        Cinfo();

        int m_numQuads;
        unsigned int m_padValue;
        unsigned int m_allocValue;
        unsigned int m_freeValue;
    };

    hkPaddedAllocator();
    void init(hkMemoryAllocator * allocator, Cinfo * info);
    void quit();
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    int isOk(void const * p, int numBytes) const;
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual int getAllocatedSize(void const * p, int numBytes);

private:
    hkMemoryAllocator * m_allocator;
    Cinfo m_info;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPADDEDALLOCATOR_H__

