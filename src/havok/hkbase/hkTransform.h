#pragma once
#ifndef __HKTRANSFORM_H__
#define __HKTRANSFORM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkVector4.h"

class hkTransform
{
public:
    hkVector4 m_rotation[3];
    hkVector4 m_translation;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKTRANSFORM_H__

