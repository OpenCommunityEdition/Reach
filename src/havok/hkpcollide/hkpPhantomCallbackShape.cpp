/* ---------- headers */

#include "havok\hkpcollide\hkpPhantomCallbackShape.h"
#include "havok\hkbase\hkAabb.h"

/* ---------- public code */

void hkpPhantomCallbackShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    out.m_min.setZero4();
    out.m_max.setZero4();
}

hkBool hkpPhantomCallbackShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    return false;
}

void hkpPhantomCallbackShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
}

void hkpPhantomCallbackShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkReferencedObject::calcContentStatistics(collector, &hkpShapeClass);
}
