#pragma once
#ifndef __HKPPHYSICSCONTEXT_H__
#define __HKPPHYSICSCONTEXT_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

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
    virtual ~hkProcessContext();
    virtual char const * getType() = 0;
    virtual void setOwner(hkVisualDebugger * owner);
};

class hkpPhysicsContext : public hkReferencedObject, public hkProcessContext
{
public:
    virtual char const * getType();
    void addWorldAddedListener(hkpPhysicsContextWorldListener * listener);
    void removeWorldAddedListener(hkpPhysicsContextWorldListener * listener);
    int getNumWorlds();
    hkpWorld * getWorld(int index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHYSICSCONTEXT_H__

