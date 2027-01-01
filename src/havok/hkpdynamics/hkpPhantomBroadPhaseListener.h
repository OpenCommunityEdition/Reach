#pragma once
#ifndef __HKPPHANTOMBROADPHASELISTENER_H__
#define __HKPPHANTOMBROADPHASELISTENER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpBroadPhaseListener.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpPhantomBroadPhaseListener : public hkReferencedObject, public hkpBroadPhaseListener
{
public:
    virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
    virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHANTOMBROADPHASELISTENER_H__

