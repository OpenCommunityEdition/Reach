#pragma once
#ifndef __HKPACTIONCLASS_H__
#define __HKPACTIONCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkClass.h"

class hkStepInfo;
class hkpEntity;
class hkpPhantom;
class hkpSimulationIsland;
class hkpWorld;

class hkpAction : public hkReferencedObject
{
public:
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int size);
    hkpWorld * getWorld() { return m_world; }
    void setWorld(hkpWorld * world) { m_world = world; }
    hkpSimulationIsland * getSimulationIsland() { return m_island; }
    void setSimulationIsland(hkpSimulationIsland * island) { m_island = island; }

    explicit hkpAction(unsigned long userData);
    explicit hkpAction(hkFinishLoadedObjectFlag flag);
    virtual ~hkpAction();

    static void * operator new(unsigned int size, void * storage);
    static void operator delete(void * object);

    virtual void applyAction(hkStepInfo const & step) = 0;
    virtual void getEntities(hkArray<hkpEntity *> & entities) = 0;
    virtual void getPhantoms(hkArray<hkpPhantom *> & phantoms);
    virtual void entityRemovedCallback(hkpEntity * entity) = 0;
    virtual hkpAction * clone(hkArray<hkpEntity *> const & entities, hkArray<hkpPhantom *> const & phantoms) const = 0;

    hkpWorld * m_world;
    hkpSimulationIsland * m_island;
    unsigned long m_userData;
    hkStringPtr m_name;
};

class hkpNullAction : public hkpAction
{
public:
    static hkpNullAction * getNullAction();
};

extern hkClass const hkpActionClass;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPACTIONCLASS_H__


