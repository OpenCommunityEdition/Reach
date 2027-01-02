#pragma once
#ifndef __HKSYSTEMMEMORYBLOCKSERVER_H__
#define __HKSYSTEMMEMORYBLOCKSERVER_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryAllocator.h"

/* ---------- constants */

/* ---------- definitions */

#ifndef __HKMEMORYBLOCKSERVER_DEFINED__
#define __HKMEMORYBLOCKSERVER_DEFINED__
class hkMemoryBlockServer
{
public:
    hkMemoryBlockServer();
    virtual ~hkMemoryBlockServer();
    virtual hkBool isSingleBlockServer() = 0;
    virtual unsigned int recommendSize(unsigned int size) = 0;
    virtual void * allocate(unsigned int size, unsigned int & allocatedSize) = 0;
    virtual void free(void * block, unsigned int size) = 0;
    virtual hkBool resize(void * block, unsigned int size, unsigned int newSize, unsigned int & allocatedSize) = 0;
    virtual unsigned int getTotalAvailableMemory() = 0;
    virtual unsigned int getMemoryLimit() = 0;
    virtual hkBool setMemoryLimit(unsigned int limit) = 0;
    virtual void * criticalAlloc(unsigned int size) = 0;
    virtual void criticalFree(void * block, unsigned int size) = 0;
};
#endif // __HKMEMORYBLOCKSERVER_DEFINED__

class hkSystemMemoryBlockServer : public hkMemoryBlockServer
{
public:
    hkSystemMemoryBlockServer(hkMemoryAllocator * allocator, unsigned int blockSize);
    virtual ~hkSystemMemoryBlockServer();
    static void operator delete(void * p);

    virtual hkBool isSingleBlockServer();
    virtual unsigned int recommendSize(unsigned int size);
    virtual void * allocate(unsigned int size, unsigned int & allocatedSize);
    virtual void free(void * block, unsigned int size);
    virtual hkBool resize(void * block, unsigned int size, unsigned int newSize, unsigned int & allocatedSize);
    virtual unsigned int getTotalAvailableMemory();
    virtual unsigned int getMemoryLimit();
    virtual hkBool setMemoryLimit(unsigned int limit);
    virtual void * criticalAlloc(unsigned int size);
    virtual void criticalFree(void * block, unsigned int size);
    void setAllocator(hkMemoryAllocator * allocator);

private:
    unsigned int m_blockSize;
    unsigned int m_allocated;
    unsigned int m_memoryLimit;
    hkMemoryAllocator * m_allocator;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSYSTEMMEMORYBLOCKSERVER_H__

