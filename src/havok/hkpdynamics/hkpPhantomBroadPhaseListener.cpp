/* ---------- headers */

#include "havok\hkpdynamics\hkpPhantomBroadPhaseListener.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkpcollide/hkpTypedBroadPhaseHandleClass.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpdynamics/hkpPhantom.h"


void hkpPhantomBroadPhaseListener::addCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collA->getOwner());
        phantom->addOverlappingCollidable(collB);
    }
    if (pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collB->getOwner());
        phantom->addOverlappingCollidable(collA);
    }
}

void hkpPhantomBroadPhaseListener::removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collA->getOwner());
        phantom->removeOverlappingCollidable(collB);
    }
    if (pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collB->getOwner());
        phantom->removeOverlappingCollidable(collA);
    }
}

/* ---------- reverse engineering */

// public: virtual void hkpPhantomBroadPhaseListener::addCollisionPair(class hkpTypedBroadPhaseHandlePair &);
// public: virtual void hkpPhantomBroadPhaseListener::removeCollisionPair(class hkpTypedBroadPhaseHandlePair &);

//public: virtual void hkpPhantomBroadPhaseListener::addCollisionPair(class hkpTypedBroadPhaseHandlePair &)
//{
//    mangled_ppc("?addCollisionPair@hkpPhantomBroadPhaseListener@@UAAXAAVhkpTypedBroadPhaseHandlePair@@@Z");
//};

//public: virtual void hkpPhantomBroadPhaseListener::removeCollisionPair(class hkpTypedBroadPhaseHandlePair &)
//{
//    mangled_ppc("?removeCollisionPair@hkpPhantomBroadPhaseListener@@UAAXAAVhkpTypedBroadPhaseHandlePair@@@Z");
//};

