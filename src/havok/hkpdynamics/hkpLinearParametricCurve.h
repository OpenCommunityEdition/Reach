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

