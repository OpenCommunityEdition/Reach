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

    explicit hkpLinearParametricCurve(hkFinishLoadedObjectFlag flag)
        : hkpParametricCurve(flag), m_points(flag), m_distance(flag)
    {
    }

    hkpLinearParametricCurve();
    void setClosedLoop(hkBool closed);
    void addPoint(hkVector4 const & point);
    float getSmoothingFactor() const;
    void setSmoothingFactor(float factor);

    virtual void getPoint(float t, hkVector4 & pointOnCurve) const;
    virtual float getNearestPoint(float t, hkVector4 const & nearPoint, hkVector4 & pointOnCurve) const;
    virtual void getTangent(float t, hkVector4 & tangent) const;
    virtual float getStart() const;
    virtual float getEnd() const;
    virtual float getLengthFromStart(float t) const;
    virtual void getBinormal(float t, hkVector4 & binormal) const;
    virtual hkBool isClosedLoop() const;
    virtual void getPointsToDraw(hkArray<hkVector4> & pointsOnCurve) const;
    virtual void transformPoints(hkTransform const & transformation);
    virtual hkpParametricCurve * clone();

    float m_smoothingFactor;
    hkBool m_closedLoop;
    hkVector4 m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4> m_points;
    hkArray<float> m_distance;
};



/* ---------- prototypes */

namespace hkVector4Util
{
    void calculatePerpendicularVector(hkVector4 const & vector, hkVector4 & perpendicular);
}

/* ---------- globals */

/* ---------- public code */

#endif // __HKPLINEARPARAMETRICCURVE_H__

