#pragma once
#ifndef __HKPSAMPLEDHEIGHTFIELDSHAPEINTERNAL_H__
#define __HKPSAMPLEDHEIGHTFIELDSHAPEINTERNAL_H__

#ifdef HK_SAMPLEDHEIGHTFIELDSHAPE_INTERNAL

#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

class hkpSampledHeightFieldBaseCinfo
{
public:
    hkVector4 m_scale;
    int m_xRes;
    int m_zRes;
    float m_minHeight;
    float m_maxHeight;
    hkBool m_useProjectionBasedHeight;
};

namespace
{
    struct NearestHitCollector : public hkpRayHitCollector
    {
        NearestHitCollector(hkpShapeRayCastOutput & output)
            : hkpRayHitCollector(), m_hit(false), m_output(&output)
        {
            m_earlyOutHitFraction = output.m_hitFraction;
        }

        virtual void addRayHit(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo)
        {
            if (hitInfo.m_hitFraction < m_earlyOutHitFraction)
            {
                hkpShapeRayCastCollectorOutput const & hit = hitInfo;
                m_earlyOutHitFraction = hit.m_hitFraction;
                m_output->m_normal = hit.m_normal;
                m_output->m_hitFraction = hit.m_hitFraction;
                m_output->m_extraInfo = hitInfo.m_extraInfo;
                m_output->setKey(0xffffffff);
                m_hit = true;
            }
        }

        hkBool m_hit;
        hkpShapeRayCastOutput * m_output;
    };

    struct RotateNormalHitCollector : public hkpRayHitCollector
    {
        RotateNormalHitCollector(hkpRayHitCollector & collector)
            : hkpRayHitCollector(), m_collector(collector)
        {
            m_earlyOutHitFraction = static_cast<RotateNormalHitCollector &>(collector).m_earlyOutHitFraction;
        }

        virtual void addRayHit(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo)
        {
            hkpShapeRayCastCollectorOutput rotated = hitInfo;
            rotated.m_normal._setMul3(cdBody.getTransform().getRotation(), hitInfo.m_normal);
            m_collector.addRayHit(cdBody, rotated);
        }

        hkpRayHitCollector & m_collector;
    };
}

#endif // HK_SAMPLEDHEIGHTFIELDSHAPE_INTERNAL

#endif // __HKPSAMPLEDHEIGHTFIELDSHAPEINTERNAL_H__
