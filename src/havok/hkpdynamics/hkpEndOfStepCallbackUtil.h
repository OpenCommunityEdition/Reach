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
    static void operator delete(void * p)
    {
        hkpEndOfStepCallbackUtil * object = static_cast<hkpEndOfStepCallbackUtil *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    struct Collision
    {
        hkBool operator==(Collision const & other) const;
        hkBool operator<(Collision const & other) const;
        unsigned __int64 getUid() const;

        hkpSimpleConstraintContactMgr * m_contactMgr;
        hkpContactListener * m_listener;
        hkpCollisionEvent::CallbackSource m_source;
    };

    struct NewCollision : public Collision
    {
        hkBool operator<(NewCollision const & other) const;

        int m_registrationOrder;
    };

    hkpEndOfStepCallbackUtil();
    void registerCollision(hkpSimpleConstraintContactMgr * mgr, hkpContactListener * listener, hkpCollisionEvent::CallbackSource source);
    void unregisterCollision(hkpSimpleConstraintContactMgr * mgr, hkpContactListener * listener, hkpCollisionEvent::CallbackSource source);
    void addToWorld(hkpWorld * world);
    void removeFromWorld(hkpWorld * world);
    virtual void postSimulationCallback(hkpWorld * world);
    static void fireContactPointEventsForCollision(hkpSimpleConstraintContactMgr * mgr, hkpContactListener * listener, hkpCollisionEvent::CallbackSource source);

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

