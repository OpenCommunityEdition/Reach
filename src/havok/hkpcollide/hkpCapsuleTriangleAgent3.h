#pragma once
#ifndef __HKPCAPSULETRIANGLEAGENT3_H__
#define __HKPCAPSULETRIANGLEAGENT3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollideTriangleUtil.h"

struct hkpCapsuleTriangleCache3
{
    unsigned short m_contactPointIds[3];
    hkpCollideTriangleUtil::PointTriangleDistanceCache m_cache;
};

class hkpCollisionDispatcher;

namespace hkCapsuleTriangleAgent3
{
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCAPSULETRIANGLEAGENT3_H__

