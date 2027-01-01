#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkputilities/hkpPhysicsData.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkpcollide/hkpAgentRegisterUtil.h"
#include "havok/hkpdynamics/hkpActionClass.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkputilities/hkpPhysicsSystemWithContactsClass.h"
#include "havok/hkputilities/hkpSaveContactPointsUtil.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Serialize\\hkpPhysicsData.cpp"

// Moving a body transfers it out of the working copy.
void tryMoveEntity(hkpPhysicsSystem * from, hkpPhysicsSystem * to, hkpEntity * entity);

hkpPhysicsData::hkpPhysicsData()
{
    // Allocate the world configuration only when a snapshot is requested.
    m_worldCinfo = 0;
}

// A second snapshot reuses the original allocation.
void hkpPhysicsData::populateFromWorld(hkpWorld const * world, bool saveContactPoints)
{
    if (m_worldCinfo)
    {
        HK_WARN(0xd698765d, "Overwriting world cinfo");
    }
    else
    {
        m_worldCinfo = new hkpWorldCinfo;
    }
    world->getCinfo(*m_worldCinfo);
    world->getWorldAsSystems(m_systems);

    if (saveContactPoints)
    {
        hkpSaveContactPointsUtil::SavePointsInput input;
        hkpPhysicsSystemWithContacts * systemWithContacts = new hkpPhysicsSystemWithContacts;
        hkpSaveContactPointsUtil::saveContactPoints(input, world, systemWithContacts);
        systemWithContacts->setActive(false);
        m_systems.pushBack(systemWithContacts);
    }
}

hkpPhysicsData::~hkpPhysicsData()
{
    if (m_worldCinfo)
    {
        m_worldCinfo->removeReference();
    }
    for (int i = 0; i < m_systems.getSize(); ++i)
    {
        m_systems[i]->removeReference();
    }
}

hkpWorld * hkpPhysicsData::createWorld(hkBool registerAllAgents)
{
    hkpWorldCinfo defaultCinfo;
    hkpWorld * world = 0;
    if (!m_worldCinfo)
    {
        world = new hkpWorld(defaultCinfo);
    }
    else
    {
        world = new hkpWorld(*m_worldCinfo);
    }

    world->markForWrite();
    if (registerAllAgents)
    {
        hkpAgentRegisterUtil::registerAllAgents(world->getCollisionDispatcher());
    }

    for (int i = 0; i < m_systems.getSize(); ++i)
    {
        world->addPhysicsSystem(m_systems[i]);
        if (m_systems[i]->hasContacts())
        {
            hkpSaveContactPointsUtil::LoadPointsInput loadPointsInput;
            hkpPhysicsSystemWithContacts * systemWithContacts = static_cast<hkpPhysicsSystemWithContacts *>(m_systems[i]);
            hkpSaveContactPointsUtil::loadContactPoints(loadPointsInput, systemWithContacts, world);
        }
    }

    if (m_worldCinfo && m_worldCinfo->m_collisionFilter)
    {
        world->updateCollisionFilterOnWorld(HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK,
            HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
    }

    world->unmarkForWrite();
    return world;
}

void tryMoveEntity(hkpPhysicsSystem * from, hkpPhysicsSystem * to, hkpEntity * entity)
{
    hkpRigidBody * body = static_cast<hkpRigidBody *>(entity);
    int fromIndex = from->getRigidBodies().indexOf(body);
    int toIndex = to->getRigidBodies().indexOf(body);
    if (toIndex == -1 && fromIndex != -1)
    {
        to->setActive(to->isActive() || body->isActive());
        to->addRigidBody(body);
        from->removeRigidBody(fromIndex);
    }
}

hkpPhysicsSystem * hkpPhysicsData::findPhysicsSystemByName(char const * name) const
{
    for (int i = 0; i < m_systems.getSize(); ++i)
    {
        char const * systemName = m_systems[i]->getName();
        if (systemName && hkString::strCasecmp(systemName, name) == 0)
        {
            return m_systems[i];
        }
    }
    return 0;
}

hkpRigidBody * hkpPhysicsData::findRigidBodyByName(char const * name) const
{
    for (int i = 0; i < m_systems.getSize(); ++i)
    {
        hkpPhysicsSystem * system = m_systems[i];
        for (int j = 0; j < system->getRigidBodies().getSize(); ++j)
        {
            hkpRigidBody * body = system->getRigidBodies()[j];
            char const * rbName = body->getName();
            if (rbName && hkString::strCasecmp(rbName, name) == 0)
            {
                return body;
            }
        }
    }
    return 0;
}

// Both physics system types store the requested allocation size for operator delete.
void * hkpPhysicsSystemWithContacts::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    void * memory = hkMemoryRouter::getInstance().heap().blockAlloc(size);
    static_cast<hkReferencedObject *>(memory)->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return memory;
}

void * hkpPhysicsSystem::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    void * memory = hkMemoryRouter::getInstance().heap().blockAlloc(size);
    static_cast<hkReferencedObject *>(memory)->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return memory;
}

// Build a working copy so that each connected component can be removed as it is found.
void hkpPhysicsData::splitPhysicsSystems(hkpPhysicsSystem const * system, SplitPhysicsSystemsOutput & output)
{
    hkpPhysicsSystem * inputSystem = new hkpPhysicsSystem;
    for (int i = 0; i < system->getRigidBodies().getSize(); ++i)
    {
        inputSystem->addRigidBody(system->getRigidBodies()[i]);
    }
    for (int i = 0; i < system->getActions().getSize(); ++i)
    {
        inputSystem->addAction(system->getActions()[i]);
    }
    for (int i = 0; i < system->getConstraints().getSize(); ++i)
    {
        inputSystem->addConstraint(system->getConstraints()[i]);
    }
    for (int i = 0; i < system->getPhantoms().getSize(); ++i)
    {
        inputSystem->addPhantom(system->getPhantoms()[i]);
    }

    hkArray<hkpRigidBody *> const & rigidBodies = inputSystem->getRigidBodies();

    hkpPhysicsSystem * unconstrained = new hkpPhysicsSystem;
    unconstrained->setName("Unconstrained Rigid Bodies");
    unconstrained->setUserData(inputSystem->getUserData());
    unconstrained->setActive(false);

    hkpPhysicsSystem * fixedBodies = new hkpPhysicsSystem;
    fixedBodies->setName("Fixed Rigid Bodies");
    fixedBodies->setUserData(inputSystem->getUserData());
    fixedBodies->setActive(false);

    hkpPhysicsSystem * keyframed = new hkpPhysicsSystem;
    keyframed->setName("Keyframed Rigid Bodies");
    keyframed->setUserData(inputSystem->getUserData());
    keyframed->setActive(false);

    hkArray<hkpConstraintInstance *> const & constraints = inputSystem->getConstraints();
    hkArray<hkpAction *> const & actions = inputSystem->getActions();
    while (rigidBodies.getSize() > 0)
    {
        hkpPhysicsSystem * constrained = new hkpPhysicsSystem;
        constrained->setName("Constrained System");
        constrained->setUserData(inputSystem->getUserData());
        constrained->setActive(rigidBodies[0]->isActive());
        constrained->addRigidBody(rigidBodies[0]);
        inputSystem->removeRigidBody(0);

        bool changed = true;
        while (changed)
        {
            changed = false;
            for (int i = 0; i < constrained->getRigidBodies().getSize(); ++i)
            {
                hkpRigidBody * body = constrained->getRigidBodies()[i];
                for (int j = 0; j < constraints.getSize();)
                {
                    if (constraints[j]->getEntityA() == body || constraints[j]->getEntityB() == body)
                    {
                        changed = true;
                        constrained->addConstraint(constraints[j]);
                        hkpEntity * other = constraints[j]->getOtherEntity(body);
                        if (other && !other->isFixed())
                        {
                            tryMoveEntity(inputSystem, constrained, other);
                        }
                        inputSystem->removeConstraint(j);
                    }
                    else
                    {
                        ++j;
                    }
                }

                for (int j = 0; j < actions.getSize();)
                {
                    hkArray<hkpEntity *> actionEntities;
                    actions[j]->getEntities(actionEntities);
                    bool found = false;
                    for (int k = 0; k < actionEntities.getSize(); ++k)
                    {
                        if (actionEntities[k] == body)
                        {
                            changed = true;
                            constrained->addAction(actions[j]);
                            inputSystem->removeAction(j);
                            found = true;
                            for (int l = 0; l < actionEntities.getSize(); ++l)
                            {
                                if (actionEntities[l] != body && !actionEntities[l]->isFixed())
                                {
                                    tryMoveEntity(inputSystem, constrained, actionEntities[l]);
                                }
                            }
                        }
                    }
                    if (!found)
                    {
                        ++j;
                    }
                }
            }
        }

        if (constrained->getConstraints().getSize() == 0 && constrained->getActions().getSize() == 0)
        {
            hkpRigidBody * body = constrained->getRigidBodies()[0];
            bool isActive = (!body->getSimulationIsland() || body->isActive()) ? true : false;
            if (body->getMotionType() == hkpMotion::MOTION_KEYFRAMED)
            {
                keyframed->setActive(keyframed->isActive() || isActive);
                keyframed->addRigidBody(body);
            }
            else if (body->isFixed())
            {
                fixedBodies->addRigidBody(body);
            }
            else
            {
                unconstrained->setActive(unconstrained->isActive() || isActive);
                unconstrained->addRigidBody(body);
            }
            delete constrained;
        }
        else
        {
            output.m_constrainedSystems.pushBack(constrained);
        }
    }

    HK_ASSERT(0xaa928746, inputSystem->getConstraints().getSize() == 0);
    HK_ASSERT(0xaa928746, inputSystem->getActions().getSize() == 0);

    if (keyframed->getRigidBodies().getSize())
    {
        output.m_unconstrainedKeyframedBodies = keyframed;
    }
    else
    {
        delete keyframed;
        output.m_unconstrainedKeyframedBodies = 0;
    }
    if (fixedBodies->getRigidBodies().getSize())
    {
        output.m_unconstrainedFixedBodies = fixedBodies;
    }
    else
    {
        delete fixedBodies;
        output.m_unconstrainedFixedBodies = 0;
    }
    if (unconstrained->getRigidBodies().getSize())
    {
        output.m_unconstrainedMovingBodies = unconstrained;
    }
    else
    {
        delete unconstrained;
        output.m_unconstrainedMovingBodies = 0;
    }

    hkArray<hkpPhantom *> const & phantoms = inputSystem->getPhantoms();
    if (phantoms.getSize() > 0)
    {
        hkpPhysicsSystem * phantomSystem = new hkpPhysicsSystem;
        phantomSystem->setName("Phantoms");
        phantomSystem->setUserData(inputSystem->getUserData());
        output.m_phantoms = phantomSystem;
        for (int i = 0; i < phantoms.getSize(); ++i)
        {
            phantomSystem->addPhantom(phantoms[i]);
        }
    }
    else
    {
        output.m_phantoms = 0;
    }
    delete inputSystem;
}

template <typename T>
inline T hkSelectOther(T entity, T first, T second)
{
    return reinterpret_cast<T>(reinterpret_cast<hkUlong>(entity) ^ reinterpret_cast<hkUlong>(first) ^ reinterpret_cast<hkUlong>(second));
}

hkpEntity * hkpConstraintInstance::getOtherEntity(hkpEntity const * entity) const
{
    return hkSelectOther(const_cast<hkpEntity *>(entity), m_entities[0], m_entities[1]);
}
