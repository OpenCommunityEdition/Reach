#pragma once
#ifndef __HKPENDOFSTEPCALLBACKUTIL_H__
#define __HKPENDOFSTEPCALLBACKUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpCollisionListener.h"
#include "havok/hkputilities/hkpContactPointViewer.h"

class hkpEndOfStepCallbackUtil : public hkReferencedObject, public hkpWorldPostSimulationListener
{
public:
    struct Collision
    {
        hkpSimpleConstraintContactMgr * m_contactMgr;
        hkpContactListener * m_listener;
        hkpCollisionEvent::CallbackSource m_source;
    };

    struct NewCollision : public Collision
    {
        int m_registrationOrder;
    };

    hkpEndOfStepCallbackUtil();
    void addToWorld(hkpWorld * world);
    void removeFromWorld(hkpWorld * world);
    virtual void postSimulationCallback(hkpWorld * world);

    int m_nextRegistrationOrder;
    hkBool m_isProcessing;
    hkArray<Collision> m_collisions;
    hkArray<NewCollision> m_newCollisions;
    hkArray<Collision> m_removedCollisions;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPENDOFSTEPCALLBACKUTIL_H__

