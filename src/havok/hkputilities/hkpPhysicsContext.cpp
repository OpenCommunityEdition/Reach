#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkputilities/hkpPhysicsContext.h"
#include "havok/hkpdynamics/hkpPhantom.h"
#include "havok/hkpdynamics/hkpPhysicsSystem.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkvisualize/hkVisualDebugger.h"
#include "havok/hkputilities/hkpBroadphaseViewer.h"
#include "havok/hkputilities/hkpMidphaseViewer.h"
#include "havok/hkputilities/hkpRigidBodyCentreOfMassViewer.h"
#include "havok/hkputilities/hkpConstraintViewer.h"
#include "havok/hkputilities/hkpConvexRadiusViewer.h"
#include "havok/hkputilities/hkpActiveContactPointViewer.h"
#include "havok/hkputilities/hkpInactiveContactPointViewer.h"
#include "havok/hkputilities/hkpToiContactPointViewer.h"
#include "havok/hkputilities/hkpRigidBodyInertiaViewer.h"
#include "havok/hkputilities/hkpMousePickingViewer.h"
#include "havok/hkputilities/hkpPhantomDisplayViewer.h"
#include "havok/hkputilities/hkpShapeDisplayViewer.h"
#include "havok/hkputilities/hkpSimulationIslandViewer.h"
#include "havok/hkputilities/hkpSweptTransformDisplayViewer.h"
#include "havok/hkputilities/hkpVehicleViewer.h"
#include "havok/hkputilities/hkpWorldMemoryViewer.h"
#include "havok/hkputilities/hkpWorldSnapshotViewer.h"
#include "havok/hkputilities/hkpWeldingViewer.h"

extern hkClass const hkpWorldCinfoClass;
extern hkClass const hkpActionClass;
extern hkClass const hkpEntityClass;
extern hkClass const hkpConstraintInstanceClass;

void hkpPhysicsContext::registerAllPhysicsProcesses()
{
    hkpBroadphaseViewer::registerViewer();
    hkpMidphaseViewer::registerViewer();
    hkpRigidBodyCentreOfMassViewer::registerViewer();
    hkpConstraintViewer::registerViewer();
    hkpConvexRadiusViewer::registerViewer();
    hkpActiveContactPointViewer::registerViewer();
    hkpInactiveContactPointViewer::registerViewer();
    hkpToiContactPointViewer::registerViewer();
    hkpRigidBodyInertiaViewer::registerViewer();
    hkpMousePickingViewer::registerViewer();
    hkpPhantomDisplayViewer::registerViewer();
    hkpShapeDisplayViewer::registerViewer();
    hkpSimulationIslandViewer::registerViewer();
    hkpSweptTransformDisplayViewer::registerViewer();
    hkpVehicleViewer::registerViewer();
    hkpWorldMemoryViewer::registerViewer();
    hkpWorldSnapshotViewer::registerViewer();
    hkpWeldingViewer::registerViewer();
}

hkpPhysicsContext::hkpPhysicsContext()
{
}

hkpPhysicsContext::~hkpPhysicsContext()
{
    for (int i = m_worlds.getSize() - 1; i >= 0; --i)
    {
        removeWorld(m_worlds[i]);
    }
}

void hkpPhysicsContext::setOwner(hkVisualDebugger * owner)
{
    if (m_owner)
    {
        for (int i = 0; i < m_worlds.getSize(); ++i)
        {
            removeFromInspection(m_worlds[i]);
        }
    }
    m_owner = owner;
    if (owner)
    {
        for (int i = 0; i < m_worlds.getSize(); ++i)
        {
            addForInspection(m_worlds[i]);
        }
    }
}

void hkpPhysicsContext::removeWorld(hkpWorld * world)
{
    int index = m_worlds.indexOf(world);
    if (index >= 0)
    {
        world->removeWorldDeletionListener(this);
        for (int i = 0; i < m_worldListeners.getSize(); ++i)
        {
            m_worldListeners[i]->worldRemovedCallback(world);
        }
        removeFromInspection(world);
        m_worlds.removeAt(index);
    }
}

void hkpPhysicsContext::addWorld(hkpWorld * world)
{
    if (m_worlds.indexOf(world) < 0)
    {
        world->markForWrite();
        world->addWorldDeletionListener(this);
        world->unmarkForWrite();
        m_worlds.pushBack(world);
        for (int i = 0; i < m_worldListeners.getSize(); ++i)
        {
            m_worldListeners[i]->worldAddedCallback(world);
        }
        addForInspection(world);
    }
}

void hkpPhysicsContext::addForInspection(hkpWorld * world)
{
    if (m_owner && world)
    {
        world->lock();
        world->addEntityListener(this);
        world->addPhantomListener(this);
        world->addActionListener(this);
        world->addConstraintListener(this);

        hkpWorldCinfo & cinfo = m_worldCinfos.expandOne();
        world->getCinfo(cinfo);
        if (m_owner)
        {
            m_owner->addTrackedObject(&cinfo, hkpWorldCinfoClass, "hkpWorldCinfo");
        }

        hkpPhysicsSystem * sys = world->getWorldAsOneSystem();
        hkArray<hkpRigidBody *> const & rbs = sys->getRigidBodies();
        for (int i = 0; i < rbs.getSize(); ++i)
        {
            entityAddedCallback(rbs[i]);
        }
        hkArray<hkpPhantom *> const & phantoms = sys->getPhantoms();
        for (int i = 0; i < phantoms.getSize(); ++i)
        {
            phantomAddedCallback(phantoms[i]);
        }
        hkArray<hkpAction *> const & actions = sys->getActions();
        for (int i = 0; i < actions.getSize(); ++i)
        {
            actionAddedCallback(actions[i]);
        }
        hkArray<hkpConstraintInstance *> const & constraints = sys->getConstraints();
        for (int i = 0; i < constraints.getSize(); ++i)
        {
            constraintAddedCallback(constraints[i]);
        }
        sys->removeReference();
        world->unlock();
    }
}

void hkpPhysicsContext::removeFromInspection(hkpWorld * world)
{
    if (m_owner && world)
    {
        world->removeEntityListener(this);
        world->removePhantomListener(this);
        world->removeActionListener(this);
        world->removeConstraintListener(this);

        int index = m_worlds.indexOf(world);
        if (m_owner && index != -1)
        {
            m_owner->removeTrackedObject(m_worldCinfos.begin() + index);
            m_worldCinfos.removeAt(index);
        }

        hkpPhysicsSystem * sys = world->getWorldAsOneSystem();
        hkArray<hkpRigidBody *> const & rbs = sys->getRigidBodies();
        for (int i = 0; i < rbs.getSize(); ++i)
        {
            entityRemovedCallback(rbs[i]);
        }
        hkArray<hkpPhantom *> const & phantoms = sys->getPhantoms();
        for (int i = 0; i < phantoms.getSize(); ++i)
        {
            phantomRemovedCallback(phantoms[i]);
        }
        hkArray<hkpAction *> const & actions = sys->getActions();
        for (int i = 0; i < actions.getSize(); ++i)
        {
            actionRemovedCallback(actions[i]);
        }
        hkArray<hkpConstraintInstance *> const & constraints = sys->getConstraints();
        for (int i = 0; i < constraints.getSize(); ++i)
        {
            constraintRemovedCallback(constraints[i]);
        }
        sys->removeReference();
    }
}

int hkpPhysicsContext::findWorld(hkpWorld * world)
{
    return m_worlds.indexOf(world);
}

void hkpPhysicsContext::worldDeletedCallback(hkpWorld * world)
{
    removeWorld(world);
}

void hkpPhysicsContext::entityAddedCallback(hkpEntity * entity)
{
    if (m_owner)
    {
        m_owner->addTrackedObject(entity, hkpEntityClass, "Entities");
    }
}

void hkpPhysicsContext::entityRemovedCallback(hkpEntity * entity)
{
    if (m_owner)
    {
        m_owner->removeTrackedObject(entity);
    }
}

void hkpPhysicsContext::phantomAddedCallback(hkpPhantom * phantom)
{
    if (m_owner)
    {
        m_owner->addTrackedObject(phantom, hkpPhantomClass, "Phantoms");
    }
}

void hkpPhysicsContext::phantomRemovedCallback(hkpPhantom * phantom)
{
    if (m_owner)
    {
        m_owner->removeTrackedObject(phantom);
    }
}

void hkpPhysicsContext::constraintAddedCallback(hkpConstraintInstance * constraint)
{
    if (m_owner && constraint->getData() && constraint->getData()->getType() != hkpConstraintData::CONSTRAINT_TYPE_CONTACT)
    {
        m_owner->addTrackedObject(constraint, hkpConstraintInstanceClass, "Constraints");
    }
}

void hkpPhysicsContext::constraintRemovedCallback(hkpConstraintInstance * constraint)
{
    if (m_owner && constraint->getData() && constraint->getData()->getType() != hkpConstraintData::CONSTRAINT_TYPE_CONTACT)
    {
        m_owner->removeTrackedObject(constraint);
    }
}

void hkpPhysicsContext::actionAddedCallback(hkpAction * action)
{
    if (m_owner)
    {
        m_owner->addTrackedObject(action, hkpActionClass, "Actions");
    }
}

void hkpPhysicsContext::actionRemovedCallback(hkpAction * action)
{
    if (m_owner)
    {
        m_owner->removeTrackedObject(action);
    }
}

void hkpPhysicsContext::addWorldAddedListener(hkpPhysicsContextWorldListener * listener)
{
    if (m_worldListeners.indexOf(listener) < 0)
    {
        m_worldListeners.pushBack(listener);
    }
}

void hkpPhysicsContext::removeWorldAddedListener(hkpPhysicsContextWorldListener * listener)
{
    int index = m_worldListeners.indexOf(listener);
    if (index >= 0)
    {
        m_worldListeners.removeAt(index);
    }
}

hkProcessContext::hkProcessContext() : m_owner(HK_NULL)
{
}

hkProcessContext::~hkProcessContext()
{
}

void hkProcessContext::setOwner(hkVisualDebugger * owner)
{
    m_owner = owner;
}

void hkpPhantomListener::phantomShapeSetCallback(hkpPhantom * phantom)
{
    if (phantom->getWorld())
    {
        phantomRemovedCallback(phantom);
        phantomAddedCallback(phantom);
    }
}

char const * hkpPhysicsContext::getType()
{
    return "Physics";
}

void hkpPhysicsContext::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

hkpWorldDeletionListener::~hkpWorldDeletionListener() {}
hkpPhantomListener::~hkpPhantomListener() {}
hkpActionListener::~hkpActionListener() {}

// Listeners can opt into individual events.
void hkpPhantomListener::phantomDeletedCallback(hkpPhantom *) {}
void hkpPhantomListener::phantomAddedCallback(hkpPhantom *) {}
void hkpPhantomListener::phantomRemovedCallback(hkpPhantom *) {}
void hkpActionListener::actionAddedCallback(hkpAction *) {}
void hkpActionListener::actionRemovedCallback(hkpAction *) {}

hkArray<hkpRigidBody *> const & hkpPhysicsSystem::getRigidBodies() const
{
    return m_rigidBodies;
}

hkArray<hkpConstraintInstance *> const & hkpPhysicsSystem::getConstraints() const
{
    return m_constraints;
}

hkArray<hkpAction *> const & hkpPhysicsSystem::getActions() const
{
    return m_actions;
}

hkArray<hkpPhantom *> const & hkpPhysicsSystem::getPhantoms() const
{
    return m_phantoms;
}
