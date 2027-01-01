#pragma once
#ifndef __HKPITERATIVELINEARCASTAGENT_H__
#define __HKPITERATIVELINEARCASTAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionAgent.h"

class hkpIterativeLinearCastAgent : public hkpCollisionAgent
{
public:
    explicit hkpIterativeLinearCastAgent(hkpContactMgr * manager);
    virtual ~hkpIterativeLinearCastAgent() {}
    static void * operator new(unsigned int size);
    static void operator delete(void * p);
    virtual void linearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *);
    static void staticLinearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPITERATIVELINEARCASTAGENT_H__

