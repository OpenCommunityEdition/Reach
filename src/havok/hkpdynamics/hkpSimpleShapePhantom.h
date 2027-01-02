#pragma once
#ifndef __HKPSIMPLESHAPEPHANTOM_H__
#define __HKPSIMPLESHAPEPHANTOM_H__

/* ---------- headers */

#include "havok/hkpdynamics/hkpSimpleShapePhantomClass.h"

/* ---------- constants */

/* ---------- definitions */

#ifndef __HKP_PHANTOM_OVERLAP_LISTENER_DEFINED__
#define __HKP_PHANTOM_OVERLAP_LISTENER_DEFINED__
struct hkpCollidableAddedEvent
{
    hkpPhantom * m_phantom;
    hkpCollidable const * m_collidable;
    hkpCollidableAccept m_collidableAccept;
};

struct hkpCollidableRemovedEvent
{
    hkpPhantom * m_phantom;
    hkpCollidable const * m_collidable;
    hkBool m_collidableWasAdded;
};

class hkpPhantomOverlapListener
{
public:
    virtual void collidableAddedCallback(hkpCollidableAddedEvent const & event) = 0;
    virtual void collidableRemovedCallback(hkpCollidableRemovedEvent const & event) = 0;
    virtual ~hkpPhantomOverlapListener() {}
};
#endif // __HKP_PHANTOM_OVERLAP_LISTENER_DEFINED__

inline hkBool hkpSimpleShapePhantom::OrderByUid::operator()(CollisionDetail const & a, CollisionDetail const & b)
{
    return a.m_collidable->getBroadPhaseHandle()->m_id < b.m_collidable->getBroadPhaseHandle()->m_id;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMPLESHAPEPHANTOM_H__

