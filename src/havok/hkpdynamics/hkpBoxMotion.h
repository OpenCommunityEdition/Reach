#pragma once
#ifndef __HKPBOXMOTION_H__
#define __HKPBOXMOTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpMotion.h"

class hkpBoxMotion : public hkpMotion
{
public:
    static hkClass const & staticClass();
    explicit hkpBoxMotion(hkFinishLoadedObjectFlag flag);
    virtual ~hkpBoxMotion();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBOXMOTION_H__

