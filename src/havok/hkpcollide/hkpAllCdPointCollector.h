#pragma once
#ifndef __HKPALLCDPOINTCOLLECTOR_H__
#define __HKPALLCDPOINTCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkbase/hkArrayUtil.h"

class hkpAllCdPointCollector : public hkpCdPointCollector
{
public:
    virtual void addCdPoint(hkpCdPoint const & point);
    void sortHits();

    __declspec(align(16)) hkArray<hkpRootCdPoint> m_hits;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPALLCDPOINTCOLLECTOR_H__

