#pragma once
#ifndef __HKQUATERNION_H__
#define __HKQUATERNION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkVector4.h"

class hkQuaternion
{
public:

    hkQuaternion();
    void operator=(hkQuaternion const & other);
    hkVector4 m_vec;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKQUATERNION_H__

