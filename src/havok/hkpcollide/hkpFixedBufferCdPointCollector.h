#pragma once
#ifndef __HKPFIXEDBUFFERCDPOINTCOLLECTOR_H__
#define __HKPFIXEDBUFFERCDPOINTCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"

class hkpFixedBufferCdPointCollector : public hkpCdPointCollector
{
public:
    virtual void addCdPoint(hkpCdPoint const & point);
    static void registerDefaultAddCdPointFunction();
    static void addCdPointImplementation(hkpCdPoint const & point, hkpFixedBufferCdPointCollector * collector);

    hkPadSpu<hkpRootCdPoint *> m_buffer;
    hkPadSpu<hkpRootCdPoint *> m_next;
    hkPadSpu<int> m_capacity;
    hkPadSpu<int> m_numHits;
};

typedef void (*hkpFixedBufferCdPointCallback)(hkpCdPoint const &, hkpFixedBufferCdPointCollector *);

void registerFixedBufferCdPointCollectorAddCdPointCallbackFunction(hkpFixedBufferCdPointCallback callback);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPFIXEDBUFFERCDPOINTCOLLECTOR_H__

