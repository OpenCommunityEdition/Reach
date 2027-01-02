/* ---------- headers */

#include "havok\hkpdynamics\hkpBroadPhaseBorder.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpdynamics/hkpAabbPhantom.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpRigidBody.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\BroadPhaseBorder\\hkpBroadPhaseBorder.cpp"

/* ---------- definitions */

/* ---------- prototypes */

static bool hkpBroadPhaseBorder_EntityCmpLess(hkpEntity const * a, hkpEntity const * b);

/* ---------- globals */

/* ---------- public code */

hkpPhantomOverlapListener::hkpPhantomOverlapListener()
{
}

hkpPhantomOverlapListener::~hkpPhantomOverlapListener()
{
}

hkpBroadPhaseBorder::hkpBroadPhaseBorder(hkpWorld * world, hkpWorldCinfo::BroadPhaseBorderBehaviour type, hkBool postponeAndSortCallbacks)
{
    m_world = world;
    m_type = type;
    m_postponeAndSortCallbacks = postponeAndSortCallbacks;
    addReference();
    m_world->addWorldDeletionListener(this);
    m_world->addWorldPostSimulationListener(this);

    hkAabb aabb;
    __vector4 minCorner = *reinterpret_cast<__vector4 const *>(&m_world->m_broadPhaseExtents[0]);
    __vector4 maxCorner = *reinterpret_cast<__vector4 const *>(&m_world->m_broadPhaseExtents[1]);

    aabb.m_min.set(reinterpret_cast<hkVector4 const &>(maxCorner)(0), reinterpret_cast<hkVector4 const &>(minCorner)(1), reinterpret_cast<hkVector4 const &>(minCorner)(2), 0.0f);
    aabb.m_max.set(reinterpret_cast<hkVector4 const &>(maxCorner)(0), reinterpret_cast<hkVector4 const &>(maxCorner)(1), reinterpret_cast<hkVector4 const &>(maxCorner)(2), 0.0f);
    {
        hkpPhantom * p = new hkpAabbPhantom(aabb, 0);
        p->getCollidableRw()->getBroadPhaseHandle()->setType(hkpWorldObject::BROAD_PHASE_BORDER);
        p->addPhantomOverlapListener(this);
        m_phantoms[0] = p;
        world->addPhantom(p);
    }

    aabb.m_min.set(reinterpret_cast<hkVector4 const &>(minCorner)(0), reinterpret_cast<hkVector4 const &>(minCorner)(1), reinterpret_cast<hkVector4 const &>(minCorner)(2), 0.0f);
    aabb.m_max.set(reinterpret_cast<hkVector4 const &>(minCorner)(0), reinterpret_cast<hkVector4 const &>(maxCorner)(1), reinterpret_cast<hkVector4 const &>(maxCorner)(2), 0.0f);
    {
        hkpPhantom * p = new hkpAabbPhantom(aabb, 0);
        p->getCollidableRw()->getBroadPhaseHandle()->setType(hkpWorldObject::BROAD_PHASE_BORDER);
        p->addPhantomOverlapListener(this);
        m_phantoms[1] = p;
        world->addPhantom(p);
    }

    aabb.m_min.set(reinterpret_cast<hkVector4 const &>(minCorner)(0), reinterpret_cast<hkVector4 const &>(maxCorner)(1), reinterpret_cast<hkVector4 const &>(minCorner)(2), 0.0f);
    aabb.m_max.set(reinterpret_cast<hkVector4 const &>(maxCorner)(0), reinterpret_cast<hkVector4 const &>(maxCorner)(1), reinterpret_cast<hkVector4 const &>(maxCorner)(2), 0.0f);
    {
        hkpPhantom * p = new hkpAabbPhantom(aabb, 0);
        p->getCollidableRw()->getBroadPhaseHandle()->setType(hkpWorldObject::BROAD_PHASE_BORDER);
        p->addPhantomOverlapListener(this);
        m_phantoms[2] = p;
        world->addPhantom(p);
    }

    aabb.m_min.set(reinterpret_cast<hkVector4 const &>(minCorner)(0), reinterpret_cast<hkVector4 const &>(minCorner)(1), reinterpret_cast<hkVector4 const &>(minCorner)(2), 0.0f);
    aabb.m_max.set(reinterpret_cast<hkVector4 const &>(maxCorner)(0), reinterpret_cast<hkVector4 const &>(minCorner)(1), reinterpret_cast<hkVector4 const &>(maxCorner)(2), 0.0f);
    {
        hkpPhantom * p = new hkpAabbPhantom(aabb, 0);
        p->getCollidableRw()->getBroadPhaseHandle()->setType(hkpWorldObject::BROAD_PHASE_BORDER);
        p->addPhantomOverlapListener(this);
        m_phantoms[3] = p;
        world->addPhantom(p);
    }

    aabb.m_min.set(reinterpret_cast<hkVector4 const &>(minCorner)(0), reinterpret_cast<hkVector4 const &>(minCorner)(1), reinterpret_cast<hkVector4 const &>(maxCorner)(2), 0.0f);
    aabb.m_max.set(reinterpret_cast<hkVector4 const &>(maxCorner)(0), reinterpret_cast<hkVector4 const &>(maxCorner)(1), reinterpret_cast<hkVector4 const &>(maxCorner)(2), 0.0f);
    {
        hkpPhantom * p = new hkpAabbPhantom(aabb, 0);
        p->getCollidableRw()->getBroadPhaseHandle()->setType(hkpWorldObject::BROAD_PHASE_BORDER);
        p->addPhantomOverlapListener(this);
        m_phantoms[4] = p;
        world->addPhantom(p);
    }

    aabb.m_min.set(reinterpret_cast<hkVector4 const &>(minCorner)(0), reinterpret_cast<hkVector4 const &>(minCorner)(1), reinterpret_cast<hkVector4 const &>(minCorner)(2), 0.0f);
    aabb.m_max.set(reinterpret_cast<hkVector4 const &>(maxCorner)(0), reinterpret_cast<hkVector4 const &>(maxCorner)(1), reinterpret_cast<hkVector4 const &>(minCorner)(2), 0.0f);
    {
        hkpPhantom * p = new hkpAabbPhantom(aabb, 0);
        p->getCollidableRw()->getBroadPhaseHandle()->setType(hkpWorldObject::BROAD_PHASE_BORDER);
        p->addPhantomOverlapListener(this);
        m_phantoms[5] = p;
        world->addPhantom(p);
    }
}

hkpBroadPhaseBorder::~hkpBroadPhaseBorder()
{
    for (int i = 0; i < 6; ++i)
    {
        if (m_phantoms[i] != HK_NULL)
        {
            m_phantoms[i]->removeReference();
            m_phantoms[i] = HK_NULL;
        }
    }
}

void hkpBroadPhaseBorder::collidableAddedCallback(hkpCollidableAddedEvent const & event)
{
    hkpRigidBody * body = hkGetRigidBody(event.m_collidable);
    if (body)
    {
        if (m_postponeAndSortCallbacks)
        {
            m_entitiesExitingBroadPhase.pushBack(body);
            body->addReference();
        }
        else
        {
            maxPositionExceededCallback(body);
        }
    }
}

void hkpBroadPhaseBorder::collidableRemovedCallback(hkpCollidableRemovedEvent const & event)
{
}

void hkpBroadPhaseBorder::postSimulationCallback(hkpWorld * world)
{
    if (m_entitiesExitingBroadPhase.getSize() != 0)
    {
        hkAlgorithm::quickSort(m_entitiesExitingBroadPhase.begin(), m_entitiesExitingBroadPhase.getSize(), hkpBroadPhaseBorder_EntityCmpLess);
        for (int i = 0; i < m_entitiesExitingBroadPhase.getSize(); ++i)
        {
            maxPositionExceededCallback(m_entitiesExitingBroadPhase[i]);
        }
        hkReferencedObject::removeReferences(m_entitiesExitingBroadPhase.begin(), m_entitiesExitingBroadPhase.getSize());
        m_entitiesExitingBroadPhase.clear();
    }
}

bool hkpBroadPhaseBorder_EntityCmpLess(hkpEntity const * a, hkpEntity const * b)
{
    return a->getUid() < b->getUid();
}

void hkpBroadPhaseBorder::maxPositionExceededCallback(hkpEntity * body)
{
    hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(body);
    switch (m_type)
    {
    case hkpWorldCinfo::BROADPHASE_BORDER_ASSERT:
#line 164
        HK_ASSERT2(0xf013323d, 0, "Entity left the broadphase. See hkpWorldCinfo::BroadPhaseBorderBehaviour for details.");
        rigidBody->setMotionType(hkpMotion::MOTION_FIXED, HK_ENTITY_ACTIVATION_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
        break;
    case hkpWorldCinfo::BROADPHASE_BORDER_REMOVE_ENTITY:
        if (body->getWorld() == m_world)
        {
            m_world->removeEntity(body);
#line 172
            HK_WARN(0x65567363, "Entity left the broadphase and has been removed from the hkpWorld. See hkpWorldCinfo::BroadPhaseBorderBehaviour for details.");
        }
        break;
    case hkpWorldCinfo::BROADPHASE_BORDER_FIX_ENTITY:
        rigidBody->setMotionType(hkpMotion::MOTION_FIXED, HK_ENTITY_ACTIVATION_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
#line 178
        HK_WARN(0x267bc474, "Entity left the broadphase and has been changed to fixed motion type. See hkpWorldCinfo::BroadPhaseBorderBehaviour for details.");
        break;
    case hkpWorldCinfo::BROADPHASE_BORDER_DO_NOTHING:
    default:
        break;
    }
}

void hkpBroadPhaseBorder::worldDeletedCallback(hkpWorld * world)
{
    m_world->removeWorldDeletionListener(this);
    m_world->removeWorldPostSimulationListener(this);
    removeReference();
}

void hkpBroadPhaseBorder::deactivate()
{
    if (m_world != HK_NULL)
    {
        m_world->removePhantomBatch(m_phantoms, 6);
        for (int i = 0; i < 6; ++i)
        {
            m_phantoms[i]->removePhantomOverlapListener(this);
            m_phantoms[i]->removeReference();
            m_phantoms[i] = HK_NULL;
        }
        worldDeletedCallback(m_world);
        m_world = HK_NULL;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */
