#pragma once
#ifndef __HKP26DOP_H__
#define __HKP26DOP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"

class hkp26Dop
{
public:
    static float const ROOT2;
    static float const ROOT3;
    static hkVector4 const & getAxis(int index);
    float getLowDistance(int index) const;
    float getHighDistance(int index) const;
    void getPlaneEquations(hkTransform const & transform, hkVector4 * planes);
    void translate(hkVector4 const & translation);

private:
    float m_distances[26];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKP26DOP_H__

