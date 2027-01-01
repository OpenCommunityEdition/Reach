#pragma once
#ifndef __HKPBROADPHASEBORDERLISTENER_H__
#define __HKPBROADPHASEBORDERLISTENER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpBroadPhaseListener.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpBroadPhaseBorderListener : public hkReferencedObject, public hkpBroadPhaseListener
{
public:
    virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
    virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBROADPHASEBORDERLISTENER_H__

