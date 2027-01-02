#pragma once
#ifndef __HKSTACKTRACER_H__
#define __HKSTACKTRACER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkSingleton.h"

class hkStackTracer : public hkReferencedObject, public hkSingleton<hkStackTracer>
{
public:
    class CallTree
    {
    public:
        struct Node;
        CallTree();
        ~CallTree();
        void init(hkMemoryAllocator * allocator);
        void quit();
        int insertCallStack(hkUlong const * trace, int depth);
        int insertCallStack(hkStackTracer & tracer);
        int getCallStack(int traceId, hkUlong * trace, int capacity) const;

    private:
        hkArrayBase<Node> m_nodes;
        hkMemoryAllocator * m_allocator;
    };

    static hkStackTracer * create();
    int getStackTrace(unsigned long * trace, int maxTrace);
    void dumpStackTrace(unsigned long const * trace, int count, void (*output)(char const *, void *), void * context) const;
    void refreshSymbols();
    static void * operator new(unsigned int size, void * storage);
    static void operator delete(void * p);
    virtual ~hkStackTracer();

protected:
    hkStackTracer();
    void * m_impl;
};

struct hkStackTracer::CallTree::Node
{
    Node();
    hkUlong m_address;
    int m_parent;
    int m_firstChild;
    int m_nextSibling;
};

inline hkStackTracer::CallTree::CallTree() : m_allocator(HK_NULL) {}

inline hkStackTracer::CallTree::~CallTree() {}

inline void hkStackTracer::CallTree::init(hkMemoryAllocator * allocator)
{
    m_allocator = allocator;
}

inline void hkStackTracer::CallTree::quit()
{
    m_nodes._clearAndDeallocate(*m_allocator);
    m_allocator = HK_NULL;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTACKTRACER_H__

