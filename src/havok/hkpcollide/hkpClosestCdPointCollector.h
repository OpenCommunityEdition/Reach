#pragma once
#ifndef __HKPCLOSESTCDPOINTCOLLECTOR_H__
#define __HKPCLOSESTCDPOINTCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCdPointCollector.h"

class hkpClosestCdPointCollector : public hkpCdPointCollector
{
public:
    hkpClosestCdPointCollector();
    virtual ~hkpClosestCdPointCollector();
    hkContactPoint const & getHitContact() const;
    hkBool hasHit() const;
    hkpRootCdPoint const & getHit() const;

protected:
    virtual void addCdPoint(hkpCdPoint const & point);
    hkpRootCdPoint m_hit;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCLOSESTCDPOINTCOLLECTOR_H__

