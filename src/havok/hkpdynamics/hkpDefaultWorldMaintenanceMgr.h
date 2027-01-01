#pragma once
#ifndef __HKPDEFAULTWORLDMAINTENANCEMGR_H__
#define __HKPDEFAULTWORLDMAINTENANCEMGR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"

class hkpWorld;
class hkStepInfo;

class hkpWorldMaintenanceMgr : public hkReferencedObject
{
public:
    virtual void init(hkpWorld * world) = 0;
    virtual void performMaintenance(hkpWorld * world, hkStepInfo & stepInfo) = 0;
    virtual void performMaintenanceNoSplit(hkpWorld * world, hkStepInfo & stepInfo) = 0;
};

class hkpDefaultWorldMaintenanceMgr : public hkpWorldMaintenanceMgr
{
public:
    hkpDefaultWorldMaintenanceMgr();
    virtual void init(hkpWorld * world);
    virtual void performMaintenance(hkpWorld * world, hkStepInfo & stepInfo);
    virtual void performMaintenanceNoSplit(hkpWorld * world, hkStepInfo & stepInfo);

private:
    void resetWorldTime(hkpWorld * world, hkStepInfo & stepInfo);

    float m_minAllowedTime;
    float m_maxAllowedTime;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPDEFAULTWORLDMAINTENANCEMGR_H__

