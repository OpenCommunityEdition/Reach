#pragma once
#ifndef __HKPSHAPEDEPTHUTIL_H__
#define __HKPSHAPEDEPTHUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "omaha/physics/havok.h"

class hkpShapeDepthUtil
{
public:
    static unsigned char getShapeDepth(hkpShape const * shape);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPEDEPTHUTIL_H__

