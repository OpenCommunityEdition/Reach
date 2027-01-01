/* ---------- headers */

#include "havok\hkpdynamics\hkpBroadPhaseBorderListener.h"

#include "havok/hkpcollide/hkpTypedBroadPhaseHandleClass.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpdynamics/hkpPhantom.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpBroadPhaseBorderListener::addCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_BORDER &&
        pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        return;
    }

    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collA->getOwner());
        phantom->addOverlappingCollidable(collB);
    }
    if (pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collB->getOwner());
        phantom->addOverlappingCollidable(collA);
    }
}

void hkpBroadPhaseBorderListener::removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_BORDER &&
        pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        return;
    }

    if (pair.getElementA()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collA->getOwner());
        phantom->removeOverlappingCollidable(collB);
    }
    if (pair.getElementB()->getType() == hkpWorldObject::BROAD_PHASE_BORDER)
    {
        hkpCollidable * collA = static_cast<hkpCollidable *>(pair.m_a->getOwner());
        hkpCollidable * collB = static_cast<hkpCollidable *>(pair.m_b->getOwner());
        hkpPhantom * phantom = static_cast<hkpPhantom *>(collB->getOwner());
        phantom->removeOverlappingCollidable(collA);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual void hkpBroadPhaseBorderListener::addCollisionPair(class hkpTypedBroadPhaseHandlePair &);
// public: virtual void hkpBroadPhaseBorderListener::removeCollisionPair(class hkpTypedBroadPhaseHandlePair &);

//public: virtual void hkpBroadPhaseBorderListener::addCollisionPair(class hkpTypedBroadPhaseHandlePair &)
//{
//    mangled_ppc("?addCollisionPair@hkpBroadPhaseBorderListener@@UAAXAAVhkpTypedBroadPhaseHandlePair@@@Z");
//};

//public: virtual void hkpBroadPhaseBorderListener::removeCollisionPair(class hkpTypedBroadPhaseHandlePair &)
//{
//    mangled_ppc("?removeCollisionPair@hkpBroadPhaseBorderListener@@UAAXAAVhkpTypedBroadPhaseHandlePair@@@Z");
//};

