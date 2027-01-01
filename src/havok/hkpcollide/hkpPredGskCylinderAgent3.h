#pragma once
#ifndef __HKPPREDGSKCYLINDERAGENT3_H__
#define __HKPPREDGSKCYLINDERAGENT3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpPredGskAgent3.h"

namespace hkPredGskCylinderAgent3
{
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
    void * create(hkpAgent3Input const &, hkpAgentEntry *, void *);
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}

class hkpCollisionDispatcher;

namespace hkPredGskCylinderAgent3
{
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPREDGSKCYLINDERAGENT3_H__

