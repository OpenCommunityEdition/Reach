#pragma once
#ifndef __HKPBVTREEAGENT_H__
#define __HKPBVTREEAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCollisionAgent.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;

class hkpBvTreeAgent
{
public:

    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREEAGENT_H__

