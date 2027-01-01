#pragma once
#ifndef __HKPENTITY_H__
#define __HKPENTITY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpWorldObject.h"

class hkpEntity : public hkpWorldObject
{
public:
    virtual ~hkpEntity();
    int getNumConstraints() const;
    class hkpConstraintInstance * getConstraint(int index);
    virtual void deallocateInternalArrays();
    virtual hkMotionState * getMotionState();
};

class hkpEntityListener
{
public:
    virtual ~hkpEntityListener() {}
    virtual void entityAddedCallback(hkpEntity *) {}
    virtual void entityRemovedCallback(hkpEntity *) {}
    virtual void entityShapeSetCallback(hkpEntity * entity)
    {
        if (entity->getWorld())
        {
            entityRemovedCallback(entity);
            entityAddedCallback(entity);
        }
    }
    virtual void entitySetMotionTypeCallback(hkpEntity *) {}
    virtual void entityDeletedCallback(hkpEntity *) {}
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPENTITY_H__

