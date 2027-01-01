/* ---------- headers */

#include "havok/hkpcollide/hkpClosestRayHitCollector.h"

/* ---------- protected code */

void hkpClosestRayHitCollector::addRayHit(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo)
{
    if (hitInfo.m_hitFraction < m_rayHit.m_hitFraction)
    {
        static_cast<hkpShapeRayCastCollectorOutput &>(m_rayHit) = hitInfo;
        shapeKeysFromCdBody(m_rayHit.m_shapeKeys, hkpShapeRayCastOutput::MAX_HIERARCHY_DEPTH, cdBody);
        m_rayHit.m_rootCollidable = cdBody.getRootCollidable();
        m_earlyOutHitFraction = hitInfo.m_hitFraction;
    }
}
