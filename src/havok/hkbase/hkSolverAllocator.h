#pragma once
#ifndef __HKSOLVERALLOCATOR_H__
#define __HKSOLVERALLOCATOR_H__

/* ---------- headers */

#include "havok\hkbase\hkArrayUtil.h"
#include "havok\hkbase\hkWin32CriticalSection.h"

/* ---------- constants */

/* ---------- definitions */

class hkSolverAllocator : public hkMemoryAllocator
{
public:
    struct Element
    {
        char * m_start;
        int m_size;

        char * getEnd() { return m_start + m_size; }
    };

    static void operator delete(void * p);
    hkSolverAllocator();
    virtual ~hkSolverAllocator();
    void setBuffer(void * p, int size);
    int getBufferSize();
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void * bufAlloc(int & numElem, int elemSize);
    virtual void bufFree(void * p, int numElem, int elemSize);
    virtual bool canAllocSingleBlock(int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual int getAllocatedSize(void const * p, int numBytes);
    virtual void resetPeakMemoryStatistics();

    char * m_buffer;
    char * m_bufferEnd;
    char * m_top;
    int m_numAllocations;
    int m_peakInUse;
    hkArrayBase<Element> m_freeList;
    Element m_elements[32];
    hkCriticalSection m_lock;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSOLVERALLOCATOR_H__

