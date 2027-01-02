#pragma once
#ifndef __HKPRAYCASTQUERYJOBUTILS_H__
#define __HKPRAYCASTQUERYJOBUTILS_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkinternal/hkKdTreeUtils.h"

/* ---------- constants */

/* ---------- definitions */

class hkSemaphore;
class hkpCollidable;
struct hkKdTreeProjectedEntry;
struct hkpKdTreeBuildSetupJob;
struct hkpWorldRayCastInput;

namespace hkAabbTreeData
{
    struct hkAabbTreeAabb;
    struct hkAabbTreeAabb16;
}

class hkKdTreeRayCastJobUtil
{
public:
    static void initializeBuildSetupJobs(hkpCollidable const * * collidables, int numCollidables, hkKdTreeProjectedEntry * projectedEntries, hkSemaphore * semaphore, int numJobs, hkpKdTreeBuildSetupJob * jobsOut);
    static void makeBundleFromInputs(hkpWorldRayCastInput * inputs, hkKdTreeUtils::RayBundle & fromBundle, hkKdTreeUtils::RayBundle & toBundle);
};

class hkKdTree;
class hkSpu4WayCache;
class hkVector4;
class hkpCollisionFilter;
class hkpFixedBufferRayHitCollector;
struct hkpWorldRayCastBundleCommand;
struct hkpWorldRayCastCommand;
struct hkpWorldRayCastOutput;
template<class Aabb, class hkIdxType> class hkAabbTree;

template<class COMMAND, class OUTPUT>
struct hkpRayCastJobUtil
{
    static OUTPUT * getNextFreeResult(COMMAND * command, OUTPUT * resultsArray, OUTPUT * & nextFreeResult, float hitFraction, float & earlyOutHitFraction)
    {
        OUTPUT * result = HK_NULL;
        if (command->m_numResultsOut < command->m_resultsCapacity)
        {
            result = nextFreeResult;
            command->m_numResultsOut++;
            nextFreeResult++;
            earlyOutHitFraction = 1.0f;
        }
        else
        {
            OUTPUT * furthest = resultsArray;
            {
                OUTPUT * current = resultsArray + 1;
                for (int i = 1; i < command->m_numResultsOut; ++i)
                {
                    if (current->m_hitFraction > furthest->m_hitFraction)
                    {
                        furthest = current;
                    }
                    current++;
                }
            }
            if (hitFraction < furthest->m_hitFraction)
            {
                earlyOutHitFraction = furthest->m_hitFraction;
                result = furthest;
            }
        }
        return result;
    }
};

class hkTreeRayCastJobUtil
{
public:
    static void castRayKdTree(hkKdTree const * tree, hkpWorldRayCastCommand * command, hkpCollisionFilter const * filter,
        hkpFixedBufferRayHitCollector * fixedBufferCollector, hkSpu4WayCache * nodeCache, hkSpu4WayCache * dataCache,
        hkSpu4WayCache * leafCache, hkpWorldRayCastOutput * resultsOut);

    static void castRayBundleKdTree(hkKdTree const * tree, hkpWorldRayCastBundleCommand * command, hkpCollisionFilter const * filter,
        hkVector4 & earlyOutHitFraction, hkSpu4WayCache * nodeCache, hkSpu4WayCache * dataCache,
        hkSpu4WayCache * leafCache, hkpWorldRayCastOutput * resultsOut, int * numHits);

    static void castRayByCommands(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short> * aabbTree,
        hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * aabbTree16, hkKdTree * kdTree,
        hkpWorldRayCastCommand * commandArray, int numCommands, hkpCollisionFilter * filter,
        hkSpu4WayCache * collidableCache = HK_NULL, hkSpu4WayCache * shapeCache = HK_NULL, hkSpu4WayCache * transformCache = HK_NULL);

    static void castRayBundleByCommands(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short> * aabbTree,
        hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * aabbTree16, hkKdTree * kdTree,
        hkpWorldRayCastBundleCommand * commandArray, int numCommands, hkpCollisionFilter * filter,
        hkSpu4WayCache * collidableCache = HK_NULL, hkSpu4WayCache * shapeCache = HK_NULL, hkSpu4WayCache * transformCache = HK_NULL);

    template<class Aabb>
    static void castRayBundleAabbTree(hkAabbTree<Aabb, unsigned short> const * tree, hkpWorldRayCastBundleCommand * command,
        hkpCollisionFilter const * filter, hkVector4 & earlyOutHitFraction, hkSpu4WayCache * nodeCache, hkSpu4WayCache * dataCache,
        hkSpu4WayCache * leafCache, hkpWorldRayCastOutput * resultsOut, int * numHits);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRAYCASTQUERYJOBUTILS_H__



