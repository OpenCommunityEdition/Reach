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

    static void * operator new(unsigned int nbytes)
    {
        extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkpEntityEntityBroadPhaseListener * obj = static_cast<hkpEntityEntityBroadPhaseListener *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
        obj->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return obj;
    }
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

