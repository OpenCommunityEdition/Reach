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
    inline hkQsTransform() {}
    inline hkVector4 const & getTranslation() const { return m_translation; }
    inline hkQuaternion const & getRotation() const { return m_rotation; }
    static inline hkQsTransform const & getIdentity();
    inline void setMul(hkQsTransform const & a, hkQsTransform const & b);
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

extern hkQsTransform hkQsTransformIdentity;

inline hkQsTransform const & hkQsTransform::getIdentity()
{
    return hkQsTransformIdentity;
}

inline void hkQsTransform::setMul(hkQsTransform const & a, hkQsTransform const & b)
{
    hkVector4 rotated;
    rotated.setRotatedDir(a.m_rotation, b.m_translation);
    m_translation.setAdd4(a.m_translation, rotated);
    m_rotation.setMul(a.m_rotation, b.m_rotation);
    m_scale.setMul4(a.m_scale, b.m_scale);
}

/* ---------- public code */

#endif // __HKQSTRANSFORM_H__

