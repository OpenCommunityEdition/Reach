#pragma once
#ifndef __HKPPREDGSKFAGENT_H__
#define __HKPPREDGSKFAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpGskfAgent.h"
class hkpCollisionDispatcher;

class hkpPredGskfAgent
    : public hkpGskfAgent
{
public:
    hkpPredGskfAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    virtual void processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &);
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    static hkpCollisionAgent * createPredGskfAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPREDGSKFAGENT_H__

