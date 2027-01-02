#pragma once
#ifndef __HKPCOLLIDABLEMEDIATOR_H__
#define __HKPCOLLIDABLEMEDIATOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkinternal/hkKdTreeBuildingUtils.h"

class hkpCollidable;
class hkpWorld;

class hkpCollidableMediator : public hkKdTreeBuildInput::Mediator
{
public:
    hkpCollidableMediator(hkArray<hkpCollidable const *> & collidables, hkpWorld const * world);
    virtual int getNumPrimitives() const;
    virtual void projectPrimitive(unsigned long primitiveId, hkKdTreeProjectedEntry & bounds);
    virtual unsigned long getPrimitiveId(int primitiveIdx) const;

private:
    hkArray<hkpCollidable const *> * m_collidables;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLIDABLEMEDIATOR_H__

