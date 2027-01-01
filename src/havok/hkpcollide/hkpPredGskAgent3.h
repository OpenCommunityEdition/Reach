#pragma once
#ifndef __HKPPREDGSKAGENT3_H__
#define __HKPPREDGSKAGENT3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpinternal/hkpGskCache.h"

class hkpConstraintOwner;
class hkpCollisionDispatcher;

namespace hkPredGskAgent3
{
    void * create(hkpAgent3Input const &, hkpAgentEntry *, void *);
    void sepNormal(hkpAgent3Input const &, hkpAgentEntry *, void *, hkVector4 &);
    void * cleanup(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &);
    void removePoint(hkpAgentEntry *, void *, unsigned short);
    void commitPotential(hkpAgentEntry *, void *, unsigned short);
    void createZombie(hkpAgentEntry *, void *, unsigned short);
    void destroy(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *);
    void setGskFlagToFalse(void *, hkpGskCache::GskFlagValues);
    void setGskFlagToTrue(void *, hkpGskCache::GskFlagValues);
    int getGskFlag(void const *, hkpGskCache::GskFlagValues);
}

#include "havok/hkpcollide/hkpShapeType.h"

namespace hkPredGskAgent3
{
    void registerAgent3(hkpCollisionDispatcher * dispatcher, hkpShapeType typeA, hkpShapeType typeB);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPREDGSKAGENT3_H__

