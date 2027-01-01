#pragma once
#ifndef __HKPLINEARPARAMETRICCURVE_H__
#define __HKPLINEARPARAMETRICCURVE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpParametricCurve.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkArrayInline.h"

class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    static hkClass const & staticClass();

    virtual void getPoint(float t, hkVector4 & point) const;
    virtual float getNearestPoint(float t, hkVector4 const & query, hkVector4 & point) const;
    virtual void getTangent(float t, hkVector4 & tangent) const;
    virtual float getStart() const;
    virtual float getEnd() const;
    virtual float getLengthFromStart(float t) const;
    virtual void getBinormal(float t, hkVector4 & binormal) const;
    virtual hkBool isClosedLoop() const;
    virtual void getPointsToDraw(hkArray<hkVector4, hkContainerHeapAllocator> & points) const;
    virtual void transformPoints(hkTransform const & transform);
    virtual hkpParametricCurve * clone();

    explicit hkpLinearParametricCurve(hkFinishLoadedObjectFlag flag)
        : hkpParametricCurve(flag), m_points(flag), m_distance(flag)
    {
    }

    float m_smoothingFactor;
    hkBool m_closedLoop;
    hkVector4 m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4> m_points;
    hkArray<float> m_distance;
};



/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPLINEARPARAMETRICCURVE_H__

