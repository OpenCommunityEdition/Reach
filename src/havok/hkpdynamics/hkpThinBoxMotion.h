#pragma once
#ifndef __HKPTHINBOXMOTION_H__
#define __HKPTHINBOXMOTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpBoxMotion.h"

class hkpThinBoxMotion : public hkpBoxMotion
{
public:
    static hkClass const & staticClass();
    explicit hkpThinBoxMotion(hkFinishLoadedObjectFlag flag) : hkpBoxMotion(flag) {}
    hkpThinBoxMotion(hkVector4 const & position, hkQuaternion const & rotation);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTHINBOXMOTION_H__

