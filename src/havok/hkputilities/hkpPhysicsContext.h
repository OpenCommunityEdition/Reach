#pragma once
#ifndef __HKPPHYSICSCONTEXT_H__
#define __HKPPHYSICSCONTEXT_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"

class hkpWorld;

class hkpPhysicsContextWorldListener
{
public:
    virtual ~hkpPhysicsContextWorldListener() {}
    virtual void worldAddedCallback(hkpWorld * world) = 0;
    virtual void worldRemovedCallback(hkpWorld * world) = 0;
};

class hkVisualDebugger;

class hkProcessContext
{
public:
    hkProcessContext();
    virtual ~hkProcessContext();
    virtual char const * getType() = 0;
    virtual void setOwner(hkVisualDebugger * owner);

    hkVisualDebugger * m_owner;
    hkInplaceArray<char const *, 6> m_monitorStreamBegins;
    hkInplaceArray<char const *, 6> m_monitorStreamEnds;
};

class hkpPhysicsContext : public hkReferencedObject, public hkProcessContext
    , public hkpWorldDeletionListener, public hkpEntityListener, public hkpPhantomListener
    , public hkpConstraintListener, public hkpActionListener
{
public:
    hkpPhysicsContext();
    static void registerAllPhysicsProcesses();
    static void operator delete(void * p);
    virtual char const * getType();
    virtual void setOwner(hkVisualDebugger * owner);
    void addWorld(hkpWorld * world);
    void removeWorld(hkpWorld * world);
    int findWorld(hkpWorld * world);
    virtual void worldDeletedCallback(hkpWorld * world);
    virtual void entityAddedCallback(hkpEntity * entity);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void phantomAddedCallback(hkpPhantom * phantom);
    virtual void phantomRemovedCallback(hkpPhantom * phantom);
    virtual void constraintAddedCallback(hkpConstraintInstance * constraint);
    virtual void constraintRemovedCallback(hkpConstraintInstance * constraint);
    virtual void actionAddedCallback(hkpAction * action);
    virtual void actionRemovedCallback(hkpAction * action);
    void addWorldAddedListener(hkpPhysicsContextWorldListener * listener);
    void removeWorldAddedListener(hkpPhysicsContextWorldListener * listener);
    int getNumWorlds();
    hkpWorld * getWorld(int index);

protected:
    virtual ~hkpPhysicsContext();
    void addForInspection(hkpWorld * world);
    void removeFromInspection(hkpWorld * world);

    hkArray<hkpWorld *> m_worlds;
    hkArray<hkpWorldCinfo> m_worldCinfos;
    hkArray<hkpPhysicsContextWorldListener *> m_worldListeners;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHYSICSCONTEXT_H__

