#pragma once
#ifndef __HKPSHAPEPHANTOM_H__
#define __HKPSHAPEPHANTOM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpPhantom.h"
#include "havok/hkbase/hkMotionState.h"

struct hkpLinearCastInput;
struct hkpCollisionInput;
class hkpCdPointCollector;
class hkpCdBodyPairCollector;

class hkpShapePhantom : public hkpPhantom
{
public:
    hkpShapePhantom(hkpShape const * shape, hkTransform const & transform);
    void setPosition(hkVector4 const & position, float extraTolerance);
    hkTransform const & getTransform() const;
    void setTransform(hkTransform const & transform);

    explicit hkpShapePhantom(hkFinishLoadedObjectFlag flag)
        : hkpPhantom(flag)
    {
    }

    virtual hkWorldOperation::Result setShape(hkpShape const * shape);
    virtual hkMotionState * getMotionState();
    virtual void calcAabb(hkAabb & aabb);
    virtual void deallocateInternalArrays();

    virtual void setPositionAndLinearCast(hkVector4 const & position, hkpLinearCastInput const & input,
        hkpCdPointCollector & collector, hkpCdPointCollector * startCollector) = 0;
    virtual void setTransformAndLinearCast(hkTransform const & transform, hkpLinearCastInput const & input,
        hkpCdPointCollector & collector, hkpCdPointCollector * startCollector) = 0;
    virtual void getClosestPoints(hkpCdPointCollector & collector, hkpCollisionInput const * input) = 0;
    virtual void getPenetrations(hkpCdBodyPairCollector & collector, hkpCollisionInput const * input) = 0;

    hkMotionState m_motionState;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPEPHANTOM_H__

