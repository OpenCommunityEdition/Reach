#pragma once
#ifndef __HKPBROADPHASEBORDER_H__
#define __HKPBROADPHASEBORDER_H__

/* ---------- headers */
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkpdynamics/hkpWorldCinfo.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpVehicle/hkpRejectChassisListener.h"
#include "havok/hkpdynamics/hkpSimpleShapePhantom.h"
#include "havok/hkputilities/hkpContactPointViewer.h"
#include "havok/hkpdynamics/hkpPhantom.h"

class hkpWorld;
class hkpEntity;

class hkpBroadPhaseBorder
    : public hkReferencedObject
    , public hkpWorldDeletionListener
    , public hkpPhantomOverlapListener
    , public hkpWorldPostSimulationListener
{
public:
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }
    static void * operator new(unsigned int nbytes)
    {
        extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkpBroadPhaseBorder * obj = static_cast<hkpBroadPhaseBorder *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
        obj->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return obj;
    }
    hkpBroadPhaseBorder(hkpWorld * world, hkpWorldCinfo::BroadPhaseBorderBehaviour type, hkBool postponeAndSortCallbacks);
    virtual ~hkpBroadPhaseBorder();
    virtual void maxPositionExceededCallback(hkpEntity * body);
    virtual void deactivate();
    virtual void worldDeletedCallback(hkpWorld * world);
    virtual void collidableAddedCallback(hkpCollidableAddedEvent const & event);
    virtual void collidableRemovedCallback(hkpCollidableRemovedEvent const & event);
    virtual void postSimulationCallback(hkpWorld * world);

    hkpWorld * m_world;
    hkpPhantom * m_phantoms[6];
    hkpWorldCinfo::BroadPhaseBorderBehaviour m_type;
    hkBool m_postponeAndSortCallbacks;
    hkArray<hkpEntity *> m_entitiesExitingBroadPhase;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBROADPHASEBORDER_H__

