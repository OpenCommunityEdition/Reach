#pragma once
#ifndef __HKAABBTREERAYCASTUTIL_H__
#define __HKAABBTREERAYCASTUTIL_H__

/* ---------- headers */

#include "havok/hkinternal/hkAabbTree.h"

/* ---------- constants */

/* ---------- definitions */

class hkCpuWorldRayCastCollector;
class hkpCollisionFilter;
class hkpFixedBufferRayHitCollector;
struct hkpWorldRayCastCommand;

template<class Aabb, class hkIdxType>
struct hkAabbTreeRayCastUtil
{
    static void castRayFiltering(hkAabbTree<Aabb, hkIdxType> const * tree, hkAabbTreeData::Ray const * rays,
        hkpWorldRayCastCommand * commands, hkpCollisionFilter const * filter,
        hkCpuWorldRayCastCollector * const collectors, hkpFixedBufferRayHitCollector * fixedBufferCollectors,
        int numCommands);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKAABBTREERAYCASTUTIL_H__


