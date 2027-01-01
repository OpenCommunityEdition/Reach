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
    void copyToTransform(hkTransform & transform) const;

    hkVector4 m_translation;
    hkQuaternion m_rotation;
    hkVector4 m_scale;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKQSTRANSFORM_H__

