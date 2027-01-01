#pragma once
#ifndef __HKPFLAGCDBODYPAIRCOLLECTOR_H__
#define __HKPFLAGCDBODYPAIRCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCdPointCollector.h"

class hkpFlagCdBodyPairCollector : public hkpCdBodyPairCollector
{
public:
    virtual ~hkpFlagCdBodyPairCollector() {}
    hkpFlagCdBodyPairCollector();
    void operator delete(void * ptr);
protected:
    virtual void addCdBodyPair(hkpCdBody const &, hkpCdBody const &);
public:
    hkBool hasHit() const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPFLAGCDBODYPAIRCOLLECTOR_H__

