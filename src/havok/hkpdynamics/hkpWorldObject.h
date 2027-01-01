#pragma once
#ifndef __HKPWORLDOBJECT_H__
#define __HKPWORLDOBJECT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"

class hkpShape;
class hkMotionState;
namespace hkWorldOperation { enum Result; }

class hkpWorldObject : public hkReferencedObject
{
public:
    enum BroadPhaseType
    {
        BROAD_PHASE_BORDER = 3
    };

    virtual hkWorldOperation::Result setShape(hkpShape const * shape);

protected:
    virtual hkMotionState * getMotionState() = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDOBJECT_H__

