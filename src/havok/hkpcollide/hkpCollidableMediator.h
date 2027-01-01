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
    virtual ~hkpCollidableMediator();
    virtual int getNumPrimitives() const;

private:
    hkArray<hkpCollidable const *> * m_collidables;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLIDABLEMEDIATOR_H__

