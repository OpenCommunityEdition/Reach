#pragma once
#ifndef __HKPWORLDOPERATIONUTIL_H__
#define __HKPWORLDOPERATIONUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpWorld;
class hkpConstraintInstance;

class hkpWorldOperationUtil
{
public:
    static void splitSimulationIslands(hkpWorld * world);
    static void addPhantomBP(hkpWorld * world, class hkpPhantom * phantom);
    static void removePhantomBP(hkpWorld * world, hkpPhantom * phantom);
    static void splitSimulationIsland(hkpWorld * world, class hkpSimulationIsland * island);
    static void addConstraintToCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * constraint);
    static void removeConstraintFromCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * instance);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDOPERATIONUTIL_H__

