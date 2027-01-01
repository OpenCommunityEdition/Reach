#pragma once
#ifndef __HKPPHYSICSDATA_H__
#define __HKPPHYSICSDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpPhysicsSystem;
class hkpWorld;
class hkpRigidBody;
class hkpWorldCinfo;

class hkpPhysicsData : public hkReferencedObject
{
public:
    struct SplitPhysicsSystemsOutput
    {
        hkpPhysicsSystem * m_unconstrainedFixedBodies;
        hkpPhysicsSystem * m_unconstrainedKeyframedBodies;
        hkpPhysicsSystem * m_unconstrainedMovingBodies;
        hkpPhysicsSystem * m_phantoms;
        hkArray<hkpPhysicsSystem *> m_constrainedSystems;
    };

    hkpPhysicsData();
    void populateFromWorld(hkpWorld const * world, bool saveContactPoints);
    hkpWorld * createWorld(hkBool registerAllAgents);
    static void splitPhysicsSystems(hkpPhysicsSystem const * system, SplitPhysicsSystemsOutput & output);
    hkpPhysicsSystem * findPhysicsSystemByName(char const * name) const;
    hkpRigidBody * findRigidBodyByName(char const * name) const;

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * object)
    {
        hkReferencedObject * referenced = static_cast<hkReferencedObject *>(object);
        hkMemoryRouter::getInstance().heap().blockFree(object, referenced->m_memSizeAndFlags);
    }

    explicit hkpPhysicsData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_systems(flag)
    {
    }

    virtual ~hkpPhysicsData();

    hkpWorldCinfo * m_worldCinfo;
    hkArray<hkpPhysicsSystem *> m_systems;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHYSICSDATA_H__

