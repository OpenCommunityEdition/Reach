#pragma once
#ifndef __HKPFIXEDBUFFERCDPOINTCOLLECTOR_H__
#define __HKPFIXEDBUFFERCDPOINTCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"

class hkpFixedBufferCdPointCollector : public hkpCdPointCollector
{
public:
    static void * operator new(unsigned int n, void * memory)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Collector/PointCollector/hkpFixedBufferCdPointCollector.h"
#line 35
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpFixedBufferCdPointCollector));
#pragma pop_macro("__FILE_HAVOK__")
        return memory;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpFixedBufferCdPointCollector));
        }
    }

    hkpFixedBufferCdPointCollector(hkpRootCdPoint * buffer, int capacity);

    int getNumHits()
    {
        return m_numHits;
    }

    hkBool hasHit() const
    {
        return m_numHits > 0;
    }

    static void registerDefaultAddCdPointFunction();
    static void addCdPointImplementation(hkpCdPoint const & point, hkpFixedBufferCdPointCollector * collector);

    hkPadSpu<hkpRootCdPoint *> m_buffer;
    hkPadSpu<hkpRootCdPoint *> m_next;
    hkPadSpu<int> m_capacity;
    hkPadSpu<int> m_numHits;

protected:
    virtual void addCdPoint(hkpCdPoint const & point);
};

typedef void (*hkpFixedBufferCdPointCallback)(hkpCdPoint const &, hkpFixedBufferCdPointCollector *);

extern hkpFixedBufferCdPointCallback g_FixedBufferCdPointCollectorAddCdPointCallbackFunc;

void registerFixedBufferCdPointCollectorAddCdPointCallbackFunction(hkpFixedBufferCdPointCallback callback);

inline hkpFixedBufferCdPointCollector::hkpFixedBufferCdPointCollector(hkpRootCdPoint * buffer, int capacity)
{
    m_buffer = buffer;
    m_next = buffer;
    m_capacity = capacity;
    m_numHits = 0;
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Collector/PointCollector/hkpFixedBufferCdPointCollector.inl"
inline void hkpFixedBufferCdPointCollector::addCdPoint(hkpCdPoint const & point)
{
#line 39
    HK_ASSERT2(0xaf635e1f, g_FixedBufferCdPointCollectorAddCdPointCallbackFunc, "You have to register either the default addCdPoint() function using hkpFixedBufferCdPointCollector::registerDefaultAddCdPointFunction() or a custom function using registerFixedBufferCdPointCollectorAddCdPointCallbackFunction().");
    g_FixedBufferCdPointCollectorAddCdPointCallbackFunc(point, this);
}
#pragma pop_macro("__FILE_HAVOK__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPFIXEDBUFFERCDPOINTCOLLECTOR_H__
