#pragma once
#ifndef __HKPFIXEDBUFFERRAYHITCOLLECTOR_H__
#define __HKPFIXEDBUFFERRAYHITCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

class hkpFixedBufferRayHitCollector : public hkpRayHitCollector
{
public:
    virtual void addRayHit(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo);

    static void registerDefaultAddRayHitFunction();
    static void addRayHitImplementation(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo, hkpFixedBufferRayHitCollector * collector);

    hkPadSpu<hkpWorldRayCastOutput *> m_buffer;
    hkPadSpu<hkpWorldRayCastOutput *> m_next;
    hkPadSpu<int> m_capacity;
    hkPadSpu<int> m_numHits;
    hkPadSpu<hkpCollidable const *> m_rootCollidable;
};

typedef void (*hkpFixedBufferRayHitCallback)(hkpCdBody const &, hkpShapeRayCastCollectorOutput const &, hkpFixedBufferRayHitCollector *);

void registerFixedBufferRayHitCollectorAddRayHitCallbackFunction(hkpFixedBufferRayHitCallback callback);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPFIXEDBUFFERRAYHITCOLLECTOR_H__

