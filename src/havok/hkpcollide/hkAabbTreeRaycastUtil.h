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
    enum
    {
        ACTIVESTACK_MAX = 250,
        TASK_MAX = 10
    };

    static void castRayFiltering(hkAabbTree<Aabb, hkIdxType> const * tree, hkAabbTreeData::Ray const * rays,
        hkpWorldRayCastCommand * commands, hkpCollisionFilter const * filter,
        hkCpuWorldRayCastCollector * const collectors, hkpFixedBufferRayHitCollector * fixedBufferCollectors,
        int numCommands);

private:
    static void filterRays(hkAabbTree<Aabb, hkIdxType> const * tree,
        typename hkAabbTree<Aabb, hkIdxType>::Node const * node,
        typename hkAabbTree<Aabb, hkIdxType>::Node const * skipNode,
        hkAabbTreeData::Ray const * rays,
        hkCpuWorldRayCastCollector * const collectors,
        hkpFixedBufferRayHitCollector * fixedBufferCollectors,
        hkpWorldRayCastCommand * commandArray,
        hkpCollisionFilter const * filter,
        float * earlyHitFractionArray,
        int * raysIdx, int numRays,
        int taskCap, int raysIdxOutCap0, int raysIdxOutCap1,
        int * raysIdxOut0, int & numRaysOut0,
        int * raysIdxOut1, int & numRaysOut1,
        typename hkAabbTree<Aabb, hkIdxType>::Node & child0Out,
        typename hkAabbTree<Aabb, hkIdxType>::Node & child1Out);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKAABBTREERAYCASTUTIL_H__


