#pragma once
#ifndef __HKPMOPPBVTREESTREAMAGENT_H__
#define __HKPMOPPBVTREESTREAMAGENT_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpBvTreeStreamAgent.h"
#include "havok/hkpcollide/hkpMoppAgent.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;

class hkpMoppBvTreeStreamAgent
{
public:
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPBVTREESTREAMAGENT_H__

