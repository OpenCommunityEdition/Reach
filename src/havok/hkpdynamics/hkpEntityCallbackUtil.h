#pragma once
#ifndef __HKPENTITYCALLBACKUTIL_H__
#define __HKPENTITYCALLBACKUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpContactListener.h"

class hkpEntityCallbackUtil
{
public:
    static void fireContactPointCallback(hkpEntity * entity, hkpContactPointEvent & event);
    static void fireContactPointAdded(hkpEntity * entity, hkpContactPointAddedEvent & event);
    static void fireEntityAdded(hkpEntity * entity);
    static void fireEntityRemoved(hkpEntity * entity);
    static void fireEntityShapeSet(hkpEntity * entity);
    static void fireEntitySetMotionType(hkpEntity * entity);
    static void fireEntityDeleted(hkpEntity * entity);
    static void fireContactConstraintAddedCallback(hkpEntity * entity, hkpCollisionEvent & event);
    static void fireContactConstraintRemovedCallback(hkpEntity * entity, hkpCollisionEvent & event);
    static void fireContactPointRemoved(hkpEntity * entity, hkpContactPointRemovedEvent & event);
    static void fireContactProcess(hkpEntity * entity, hkpContactProcessEvent & event);

protected:
    static void fireContactPointCallbackInternal(hkpEntity * entity, hkpContactPointEvent & event);
    static void fireContactPointAddedInternal(hkpEntity * entity, hkpContactPointAddedEvent & event);
    static void fireContactPointRemovedInternal(hkpEntity * entity, hkpContactPointRemovedEvent & event);
    static void fireContactProcessInternal(hkpEntity * entity, hkpContactProcessEvent & event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPENTITYCALLBACKUTIL_H__

