/* ---------- headers */

#include "havok\hkpdynamics\hkpShapePhantom.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Phantom\\hkpShapePhantom.cpp"

hkpShapePhantom::hkpShapePhantom(hkpShape const * shape, hkTransform const & transform)
    : hkpPhantom(shape)
{
#line 27
    HK_ASSERT2(0xad65bbd5, m_collidable.getShape(), "hkShapePhantoms must be created with non-null shapes.");
    m_motionState.initMotionState(transform.getTranslation(), hkQuaternion(transform.getRotation()));
    hkpCollidable * collidable = getCollidableRw();
    collidable->setMotionState(&m_motionState);
}

hkMotionState * hkpShapePhantom::getMotionState()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    return &m_motionState;
}

void hkpShapePhantom::setTransform(hkTransform const & transform)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 49
    HK_ASSERT2(0xad6bd8ad, transform.getRotation().isOrthonormal(), "The rotation of the transform passed to hkpShapePhantom::setTransform() is not orthonormal.");
    m_motionState.getTransform() = transform;
    if (m_world)
    {
        hkAabb aabb;
        float tolerance = 0.5f * m_world->getCollisionInput()->getTolerance();
        m_collidable.getShape()->getAabb(transform, tolerance, aabb);
        updateBroadPhase(aabb);
    }
}

void hkpShapePhantom::setPosition(hkVector4 const & position, float extraTolerance)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    m_motionState.getTransform().setTranslation(position);
    if (m_world)
    {
        hkAabb aabb;
        float tolerance = 0.5f * m_world->getCollisionInput()->getTolerance();
        m_collidable.getShape()->getAabb(m_motionState.getTransform(), tolerance + extraTolerance, aabb);
        updateBroadPhase(aabb);
    }
}

void hkpShapePhantom::calcAabb(hkAabb & aabb)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
#line 80
    HK_ASSERT2(0xad65bbd4, m_collidable.getShape(), "hkShapePhantoms must be created with non-null shapes.");
    HK_ASSERT2(0x525a9acd, m_world, "You can only call calcAabb, after the phantom has been added to the world");
    float tolerance = 0.5f * m_world->getCollisionInput()->getTolerance();
    m_collidable.getShape()->getAabb(m_motionState.getTransform(), tolerance, aabb);
}

void hkpShapePhantom::deallocateInternalArrays()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkpPhantom::deallocateInternalArrays();
}

hkWorldOperation::Result hkpShapePhantom::setShape(hkpShape const * shape)
{
#line 98
    HK_ASSERT2(0x2005c7ff, shape, "Cannot setShape to NULL.");
    if (m_world && m_world->areCriticalOperationsLocked())
    {
        hkWorldOperation::SetWorldObjectShape op;
        op.m_worldObject = this;
        op.m_shape = shape;
        m_world->queueOperation(op);
        return hkWorldOperation::POSTPONED;
    }
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (m_world)
    {
        m_world->lockCriticalOperations();
        hkpWorldOperationUtil::removePhantomBP(m_world, this);
    }
    shape->addReference();
    if (getCollidable()->getShape())
    {
        getCollidable()->getShape()->removeReference();
    }
    getCollidableRw()->setShape(shape);
    if (m_world)
    {
        hkpWorldCallbackUtil::firePhantomShapeSet(m_world, this);
    }
    firePhantomShapeSet();
    if (m_world)
    {
        hkpWorldOperationUtil::addPhantomBP(m_world, this);
        m_world->unlockAndAttemptToExecutePendingOperations();
    }
    return hkWorldOperation::DONE;
}

/* ---------- reverse engineering */

// public: hkpShapePhantom::hkpShapePhantom(class hkpShape const *, class hkTransform const &);
// public: virtual class hkMotionState * hkpShapePhantom::getMotionState(void);
// public: void hkpShapePhantom::setTransform(class hkTransform const &);
// public: void hkpShapePhantom::setPosition(class hkVector4const &, float);
// public: virtual void hkpShapePhantom::calcAabb(class hkAabb &);
// public: virtual void hkpShapePhantom::deallocateInternalArrays(void);
// public: virtual enum hkWorldOperation::Result hkpShapePhantom::setShape(class hkpShape const *);
// protected: hkpPhantom::hkpPhantom(class hkpShape const *);

//public: hkpShapePhantom::hkpShapePhantom(class hkpShape const *, class hkTransform const &)
//{
//    mangled_ppc("??0hkpShapePhantom@@QAA@PBVhkpShape@@ABVhkTransform@@@Z");
//};

//public: virtual class hkMotionState * hkpShapePhantom::getMotionState(void)
//{
//    mangled_ppc("?getMotionState@hkpShapePhantom@@UAAPAVhkMotionState@@XZ");
//};

//public: void hkpShapePhantom::setTransform(class hkTransform const &)
//{
//    mangled_ppc("?setTransform@hkpShapePhantom@@QAAXABVhkTransform@@@Z");
//};

//public: void hkpShapePhantom::setPosition(class hkVector4const &, float)
//{
//    mangled_ppc("?setPosition@hkpShapePhantom@@QAAXABVhkVector4@@M@Z");
//};

//public: virtual void hkpShapePhantom::calcAabb(class hkAabb &)
//{
//    mangled_ppc("?calcAabb@hkpShapePhantom@@UAAXAAVhkAabb@@@Z");
//};

//public: virtual void hkpShapePhantom::deallocateInternalArrays(void)
//{
//    mangled_ppc("?deallocateInternalArrays@hkpShapePhantom@@UAAXXZ");
//};

//public: virtual enum hkWorldOperation::Result hkpShapePhantom::setShape(class hkpShape const *)
//{
//    mangled_ppc("?setShape@hkpShapePhantom@@UAA?AW4Result@hkWorldOperation@@PBVhkpShape@@@Z");
//};

//protected: hkpPhantom::hkpPhantom(class hkpShape const *)
//{
//    mangled_ppc("??0hkpPhantom@@IAA@PBVhkpShape@@@Z");
//};

