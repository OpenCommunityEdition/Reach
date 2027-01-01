#pragma once
#ifndef __HKPFIXEDBUFFERRAYHITCOLLECTOR_H__
#define __HKPFIXEDBUFFERRAYHITCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

class hkpFixedBufferRayHitCollector : public hkpRayHitCollector
{
public:
    static void * operator new(unsigned int n, void * p)
    {
        if (n != sizeof(hkpFixedBufferRayHitCollector) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkpFixedBufferRayHitCollector)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Collector/RayCollector/hkpFixedBufferRayHitCollector.h", 35))
        {
            __debugbreak();
        }
        return p;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpFixedBufferRayHitCollector));
        }
    }

    hkpFixedBufferRayHitCollector(hkpWorldRayCastOutput * buffer, int capacity);
    virtual ~hkpFixedBufferRayHitCollector() {}

protected:
    virtual void addRayHit(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo);

public:
    static void registerDefaultAddRayHitFunction();
    static void addRayHitImplementation(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo, hkpFixedBufferRayHitCollector * collector);

    hkPadSpu<hkpWorldRayCastOutput *> m_buffer;
    hkPadSpu<hkpWorldRayCastOutput *> m_next;
    hkPadSpu<int> m_capacity;
    hkPadSpu<int> m_numHits;
    hkPadSpu<hkpCollidable const *> m_rootCollidable;
};

typedef void (*hkpFixedBufferRayHitCallback)(hkpCdBody const &, hkpShapeRayCastCollectorOutput const &, hkpFixedBufferRayHitCollector *);

extern hkpFixedBufferRayHitCallback g_FixedBufferRayHitCollectorAddRayHitCallbackFunc;

inline void registerFixedBufferRayHitCollectorAddRayHitCallbackFunction(hkpFixedBufferRayHitCallback callback)
{
    g_FixedBufferRayHitCollectorAddRayHitCallbackFunc = callback;
}

inline hkpFixedBufferRayHitCollector::hkpFixedBufferRayHitCollector(hkpWorldRayCastOutput * buffer, int capacity)
{
    do
    {
        if (!(capacity > 0))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "capacity > 0" << "\n";
            ostr << "Capacity has to be > 0.";
            if (hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0xaf35461e, buf,
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Collector/RayCollector/hkpFixedBufferRayHitCollector.inl", 12))
            {
                __debugbreak();
            }
        }
    } while (0);
    m_buffer = buffer;
    m_next = buffer;
    m_capacity = capacity;
    m_numHits = 0;
    m_rootCollidable = HK_NULL;
}

inline void hkpFixedBufferRayHitCollector::addRayHit(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo)
{
    do
    {
        if (!(g_FixedBufferRayHitCollectorAddRayHitCallbackFunc))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "g_FixedBufferRayHitCollectorAddRayHitCallbackFunc" << "\n";
            ostr << "You have to register either the default addRayHit() function using hkpFixedBufferRayHitCollector::registerDefaultAddRayHitFunction() or a custom function using registerFixedBufferRayHitCollectorAddRayHitCallbackFunction().";
            if (hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0xaf635e1f, buf,
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Collector/RayCollector/hkpFixedBufferRayHitCollector.inl", 25))
            {
                __debugbreak();
            }
        }
    } while (0);
    g_FixedBufferRayHitCollectorAddRayHitCallbackFunc(cdBody, hitInfo, this);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPFIXEDBUFFERRAYHITCOLLECTOR_H__

