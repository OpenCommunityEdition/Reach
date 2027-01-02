#pragma once
#ifndef __HKQSTRANSFORM_H__
#define __HKQSTRANSFORM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkTransform.h"

class hkQsTransform
{
public:
    hkQsTransform(hkQsTransform const & other);
    void set(hkVector4 const & translation, hkQuaternion const & rotation, hkVector4 const & scale);
    void setFromTransformNoScale(hkTransform const & transform);
    void copyToTransformNoScale(hkTransform & transform) const;
    void setFromTransform(hkTransform const & transform);
    void copyToTransform(hkTransform & transform) const;
    void get4x4ColumnMajor(float * p) const;
    hkBool set4x4ColumnMajor(float const * p);
    hkBool isOk() const;
    hkBool isApproximatelyEqual(hkQsTransform const & other, float epsilon = 1e-3f) const;
    static void fastRenormalizeBatch(hkQsTransform * poseOut, float * weight, unsigned int numTransforms);

    hkVector4 m_translation;
    hkQuaternion m_rotation;
    hkVector4 m_scale;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKQSTRANSFORM_H__

