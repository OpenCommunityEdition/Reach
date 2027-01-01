#pragma once
#ifndef __HKPWORLDOPERATIONUTIL_H__
#define __HKPWORLDOPERATIONUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<typename T, typename Allocator> class hkArray;
struct hkContainerHeapAllocator;
class hkpEntity;
class hkpWorld;
class hkpConstraintInstance;

class hkpWorldOperationUtil
{
public:
    static void splitSimulationIslands(hkpWorld * world);
    static void updateEntityBP(hkpWorld * world, hkpEntity * entity);
    static void addPhantomBP(hkpWorld * world, class hkpPhantom * phantom);
    static void removePhantomBP(hkpWorld * world, hkpPhantom * phantom);
    static void mergeIslandsIfNeeded(class hkpEntity * a, class hkpEntity * b);
    static void splitSimulationIsland(hkpWorld * world, class hkpSimulationIsland * island);
    static void splitSimulationIsland(hkpSimulationIsland * island, hkpWorld * world, hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> & newSplitIslands, hkArray<hkpEntity *, hkContainerHeapAllocator> * entitiesToReadd);
    static void addConstraintToCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * constraint);
    static void removeConstraintFromCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * instance);
    static void markIslandInactiveMt(hkpWorld * world, hkpSimulationIsland * island);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDOPERATIONUTIL_H__

