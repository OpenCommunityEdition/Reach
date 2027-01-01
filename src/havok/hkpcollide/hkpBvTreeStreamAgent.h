#pragma once
#ifndef __HKPBVTREESTREAMAGENT_H__
#define __HKPBVTREESTREAMAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCollisionDispatcher.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;

class hkpBvTreeStreamAgent
{
public:

    static hkpCollisionAgent * createBvTreeShapeAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent * createShapeBvAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    static void registerMultiRayAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREESTREAMAGENT_H__

