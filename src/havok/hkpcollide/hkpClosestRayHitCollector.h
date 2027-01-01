#pragma once
#ifndef __HKPCLOSESTRAYHITCOLLECTOR_H__
#define __HKPCLOSESTRAYHITCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpRayHitCollector.h"

class hkpClosestRayHitCollector : public hkpRayHitCollector
{
protected:
    virtual void addRayHit(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo);

    hkpWorldRayCastOutput m_rayHit;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCLOSESTRAYHITCOLLECTOR_H__

