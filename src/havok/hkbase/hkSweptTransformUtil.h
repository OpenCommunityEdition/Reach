#pragma once
#ifndef __HKSWEPTTRANSFORMUTIL_H__
#define __HKSWEPTTRANSFORMUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkSweptTransform.h"
#include "havok/hkbase/hkTransform.h"

/* ---------- constants */

/* ---------- definitions */

namespace hkSweptTransformUtil
{
    inline void calcTransAtT0(hkSweptTransform const & swept, hkTransform & transform)
    {
        hkQuaternion const & rotation = swept.m_rotation0;
        transform.setRotation(rotation);
        hkVector4 offset;
        offset._setRotatedDir(transform.getRotation(), swept.m_centerOfMassLocal);
        transform.getTranslation().setSub4(swept.m_centerOfMass0, offset);
    }
    inline void calcTransAtT1(hkSweptTransform const & swept, hkTransform & transform)
    {
        hkQuaternion const & rotation = swept.m_rotation1;
        transform.setRotation(rotation);
        hkVector4 offset;
        offset._setRotatedDir(transform.getRotation(), swept.m_centerOfMassLocal);
        transform.getTranslation().setSub4(swept.m_centerOfMass1, offset);
    }
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSWEPTTRANSFORMUTIL_H__

