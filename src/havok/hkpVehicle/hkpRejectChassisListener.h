#pragma once
#ifndef __HKPREJECTCHASSISLISTENER_H__
#define __HKPREJECTCHASSISLISTENER_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpdynamics/hkpPhantom.h"

class hkpRigidBody;
class hkpCollidable;
struct hkpCollidableAddedEvent;
struct hkpCollidableRemovedEvent;

#ifndef __HKP_PHANTOM_OVERLAP_LISTENER_DEFINED__
#define __HKP_PHANTOM_OVERLAP_LISTENER_DEFINED__
struct hkpCollidableAddedEvent
{
    hkpPhantom const * m_phantom;
    hkpCollidable const * m_collidable;
    mutable hkpCollidableAccept m_collidableAccept;
};

class hkpPhantomOverlapListener
{
public:
    hkpPhantomOverlapListener();
    virtual void collidableAddedCallback(hkpCollidableAddedEvent const & event) = 0;
    virtual void collidableRemovedCallback(hkpCollidableRemovedEvent const & event) = 0;
    virtual ~hkpPhantomOverlapListener();
};
struct hkpCollidableRemovedEvent
{
    hkpPhantom const * m_phantom;
    hkpCollidable const * m_collidable;
    hkBool m_collidableWasAdded;
};
#endif // __HKP_PHANTOM_OVERLAP_LISTENER_DEFINED__

class hkpRejectChassisListener : public hkReferencedObject, public hkpPhantomOverlapListener
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpRejectChassisListener * object = static_cast<hkpRejectChassisListener *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkpRejectChassisListener();
    explicit hkpRejectChassisListener(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }
    virtual ~hkpRejectChassisListener();
    virtual void collidableAddedCallback(hkpCollidableAddedEvent const & event);
    virtual void collidableRemovedCallback(hkpCollidableRemovedEvent const & event);

    hkpCollidable const * m_chassis;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPREJECTCHASSISLISTENER_H__

