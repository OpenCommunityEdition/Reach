#pragma once
#ifndef __HKPMOPPAGENT_H__
#define __HKPMOPPAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpBvTreeAgent.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;

class hkpMoppAgent
    : public hkpBvTreeAgent
{
public:

    static hkpCollisionAgent * createBvBvAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static void staticLinearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    static void registerAgent(hkpCollisionDispatcher * dispatcher);

protected:
    explicit hkpMoppAgent(hkpContactMgr * manager);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPAGENT_H__

