#pragma once
#ifndef __HKRTTIPARSERALLOCATOR_H__
#define __HKRTTIPARSERALLOCATOR_H__

/* ---------- headers */

#include "havok\hkbase\hkFreeList.h"
#include "havok\hkbase\hkRttiParser.h"

/* ---------- constants */

/* ---------- definitions */

class hkRttiParserAllocator : public hkRttiParser::Allocator
{
public:
    explicit hkRttiParserAllocator(hkMemoryAllocator * allocator);
    virtual ~hkRttiParserAllocator();
    virtual hkRttiParser::Node * newNode(hkRttiParser::Type type);
    virtual void * newBuffer(int size);
    virtual void clear();

    // The caller owns the storage for the allocator itself.
    static void operator delete(void *) {}

private:
    struct Buffer
    {
        int m_size;
        Buffer * m_next;
    };

    hkAllocatorFreeListMemoryServer m_server;
    hkFreeList m_nodes;
    hkMemoryAllocator * m_allocator;
    Buffer * m_buffers;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKRTTIPARSERALLOCATOR_H__

