#pragma once
#ifndef __HKPCOLLISIONDISPATCHER_H__
#define __HKPCOLLISIONDISPATCHER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpShapeType.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpCollisionDispatcher : public hkReferencedObject
{
public:
    void registerAlternateShapeType(hkpShapeType type, hkpShapeType alternate);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONDISPATCHER_H__

