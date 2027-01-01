#pragma once
#ifndef __HKMATHUTIL_H__
#define __HKMATHUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkMatrix4.h"

namespace hkMathUtil
{
    struct Decomposition
    {
        hkVector4 m_translation;
        hkQuaternion m_rotation;
        hkVector4 m_scale;
        hkBool m_hasScale;
        hkBool m_hasSkew;
        hkBool m_flips;
        hkMatrix4 m_scaleAndSkew;
        hkMatrix4 m_skew;
        hkRotation m_basis;
    };

    void decomposeMatrix(hkMatrix4 const & matrix, Decomposition & out);
    void decomposeMatrix(hkMatrix3 const & matrix, Decomposition & out);
    void decompose4x4ColTransform(float const * matrix, Decomposition & out);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMATHUTIL_H__

