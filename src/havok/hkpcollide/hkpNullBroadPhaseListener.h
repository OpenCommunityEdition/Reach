#pragma once
#ifndef __HKPNULLBROADPHASELISTENER_H__
#define __HKPNULLBROADPHASELISTENER_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"
#include "havok\hkpcollide\hkpBroadPhaseListener.h"

/* ---------- constants */

/* ---------- definitions */

class hkpNullBroadPhaseListener : public hkReferencedObject, public hkpBroadPhaseListener
{
public:
    static void operator delete(void * object);
    hkpNullBroadPhaseListener();
    virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
    virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPNULLBROADPHASELISTENER_H__

