#pragma once
#ifndef __HKPENTITYENTITYBROADPHASELISTENER_H__
#define __HKPENTITYENTITYBROADPHASELISTENER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpBroadPhaseListener.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpWorld;

class hkpEntityEntityBroadPhaseListener : public hkReferencedObject, public hkpBroadPhaseListener
{
public:
    explicit hkpEntityEntityBroadPhaseListener(hkpWorld * world);

    static void operator delete(void * memory)
    {
        hkpEntityEntityBroadPhaseListener * listener = static_cast<hkpEntityEntityBroadPhaseListener *>(memory);
        hkMemoryRouter::getInstance().heap().blockFree(memory, listener->m_memSizeAndFlags);
    }

    virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
    virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair);

private:
    hkpWorld * m_world;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPENTITYENTITYBROADPHASELISTENER_H__

