#pragma once
#ifndef __HKPCLOSESTCDPOINTCOLLECTOR_H__
#define __HKPCLOSESTCDPOINTCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCdPointCollector.h"

class hkpClosestCdPointCollector : public hkpCdPointCollector
{
public:
    hkpClosestCdPointCollector();
    virtual ~hkpClosestCdPointCollector();
    hkContactPoint const & getHitContact() const;
    hkBool hasHit() const;
    virtual void reset();
    static void operator delete(void * p);
    hkpRootCdPoint const & getHit() const;

protected:
    virtual void addCdPoint(hkpCdPoint const & point);
    hkpRootCdPoint m_hit;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


inline void hkpClosestCdPointCollector::operator delete(void * p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpClosestCdPointCollector));
    }
}

inline hkpClosestCdPointCollector::hkpClosestCdPointCollector()
{
    reset();
}

inline hkpClosestCdPointCollector::~hkpClosestCdPointCollector()
{
}

inline void hkpClosestCdPointCollector::reset()
{
    m_hit.m_rootCollidableA = 0;
    m_hit.m_contact.setDistance(3.40282e38f);
    hkpCdPointCollector::reset();
}

inline hkBool hkpClosestCdPointCollector::hasHit() const
{
    return m_hit.m_rootCollidableA != 0;
}

inline hkpRootCdPoint const & hkpClosestCdPointCollector::getHit() const
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Query/Collector/PointCollector/hkpClosestCdPointCollector.inl"
#line 33
    HK_ASSERT2(0x41384ce1, hasHit(), "You cannot call getHit() if there is no hit");
#pragma pop_macro("__FILE_HAVOK__")
    return m_hit;
}

#endif // __HKPCLOSESTCDPOINTCOLLECTOR_H__

