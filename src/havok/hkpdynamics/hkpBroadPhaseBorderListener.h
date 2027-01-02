#pragma once
#ifndef __HKPBROADPHASEBORDERLISTENER_H__
#define __HKPBROADPHASEBORDERLISTENER_H__

/* ---------- headers */
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpBroadPhaseListener.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpBroadPhaseBorderListener : public hkReferencedObject, public hkpBroadPhaseListener
{
public:
    static void * operator new(unsigned int nbytes)
    {
        extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkpBroadPhaseBorderListener * obj = static_cast<hkpBroadPhaseBorderListener *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
        obj->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return obj;
    }
    static void operator delete(void * p)
    {
        hkReferencedObject * obj = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, obj->m_memSizeAndFlags);
    }
    virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
    virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBROADPHASEBORDERLISTENER_H__

