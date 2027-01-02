/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkpcollide/hkpRayCastQueryJobUtils.h"
#include "havok/hkpcollide/hkpCpuKdTreeRayCastJob.h"
#include "havok/hkpcollide/hkpCpuWorldRaycastJob.h"
#include "havok/hkpcollide/hkpFixedBufferRayHitCollector.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"
#include "havok/hkinternal/hkAabbTreeQueryUtils.h"
#include "havok/hkinternal/hkKdTreeUtils.h"

/* ---------- constants */

/* ---------- definitions */

#define HK_TRANSPOSE4(v0, v1, v2, v3)                \
    do {                                             \
        __vector4 tmp0 = __vmrghw((v0), (v2));       \
        __vector4 tmp1 = __vmrghw((v1), (v3));       \
        __vector4 tmp2 = __vmrglw((v0), (v2));       \
        __vector4 tmp3 = __vmrglw((v1), (v3));       \
        (v0) = __vmrghw(tmp0, tmp1);                 \
        (v1) = __vmrglw(tmp0, tmp1);                 \
        (v2) = __vmrghw(tmp2, tmp3);                 \
        (v3) = __vmrglw(tmp2, tmp3);                 \
    } while (0)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkKdTreeRayCastJobUtil::initializeBuildSetupJobs(hkpCollidable const * * collidables, int numCollidables, hkKdTreeProjectedEntry * projectedEntries, hkSemaphore * semaphore, int numJobs, hkpKdTreeBuildSetupJob * jobsOut)
{
    if (numJobs > numCollidables)
    {
        numJobs = numCollidables;
    }

    int collidablesPerJob = numCollidables / numJobs;

    jobsOut[0].m_semaphore = semaphore;
    jobsOut[0].m_collidables = collidables;
    jobsOut[0].m_projectedEntries = projectedEntries;
    jobsOut[0].m_numNodes = 0;
    jobsOut[0].m_numCollidables = collidablesPerJob;

    for (int i = 1; i < numJobs; i++)
    {
        jobsOut[i] = jobsOut[0];
        jobsOut[i].m_numNodes = i * collidablesPerJob;
        jobsOut[i].m_numCollidables = (i + 1) * collidablesPerJob;
    }

    jobsOut[numJobs - 1].m_numCollidables = numCollidables;
}

void hkKdTreeRayCastJobUtil::makeBundleFromInputs(hkpWorldRayCastInput * inputs, hkKdTreeUtils::RayBundle & fromBundle, hkKdTreeUtils::RayBundle & toBundle)
{
    fromBundle.m_vec[0] = inputs[0].m_from;
    toBundle.m_vec[0] = inputs[0].m_to;
    fromBundle.m_vec[1] = inputs[1].m_from;
    toBundle.m_vec[1] = inputs[1].m_to;
    fromBundle.m_vec[2] = inputs[2].m_from;
    toBundle.m_vec[2] = inputs[2].m_to;
    hkVector4 fromVec3;
    hkVector4 toVec3;
    fromVec3 = inputs[3].m_from;
    toVec3 = inputs[3].m_to;

    HK_TRANSPOSE4(fromBundle.m_vec[0], fromBundle.m_vec[1], fromBundle.m_vec[2], fromVec3);
    HK_TRANSPOSE4(toBundle.m_vec[0], toBundle.m_vec[1], toBundle.m_vec[2], toVec3);
}

void hkTreeRayCastJobUtil::castRayKdTree(hkKdTree const * tree, hkpWorldRayCastCommand * command, hkpCollisionFilter const * filter,
    hkpFixedBufferRayHitCollector * fixedBufferCollector, hkSpu4WayCache * nodeCache, hkSpu4WayCache * dataCache,
    hkSpu4WayCache * leafCache, hkpWorldRayCastOutput * resultsOut)
{
    if (!tree)
    {
        return;
    }

    hkCpuWorldRayCastCollector collector;
    collector.m_result = command->m_results;
    collector.m_nextFreeResult = command->m_results;
    collector.m_filter = filter;
    collector.m_input = &command->m_rayInput;
    collector.m_shapeInput.m_filterInfo = command->m_rayInput.m_filterInfo;
    collector.m_command = command;
    collector.m_shapeInput.m_rayShapeCollectionFilter = command->m_rayInput.m_enableShapeCollectionFilter ? filter : HK_NULL;

    if (command->m_useCollector)
    {
        collector.m_fixedBufferCollector = new (fixedBufferCollector) hkpFixedBufferRayHitCollector(command->m_results, command->m_resultsCapacity);
        registerFixedBufferRayHitCollectorAddRayHitCallbackFunction(&hkpFixedBufferRayHitCollector::addRayHitImplementation);
    }
    else
    {
        collector.m_fixedBufferCollector = HK_NULL;
    }

    hkKdTreeUtils::castRayIterative(tree, command->m_rayInput.m_from, command->m_rayInput.m_to, &collector);
}

void hkTreeRayCastJobUtil::castRayBundleKdTree(hkKdTree const * tree, hkpWorldRayCastBundleCommand * command, hkpCollisionFilter const * filter,
    hkVector4 & earlyOutHitFraction, hkSpu4WayCache * nodeCache, hkSpu4WayCache * dataCache,
    hkSpu4WayCache * leafCache, hkpWorldRayCastOutput * resultsOut, int * numHits)
{
    if (!tree)
    {
        return;
    }

    hkpWorldRayCastOutput localResults[4];
    for (int i = 0; i < command->m_numActiveRays; ++i)
    {
        localResults[i] = *command->m_results[i];
    }

    hkKdTreeRayCastBundleCommand kdTreeCmd;
    kdTreeCmd.m_stopAfterFirstHit = command->m_stopAfterFirstHit;
    kdTreeCmd.m_results = localResults;

    for (int i = 0; i < command->m_numActiveRays; ++i)
    {
        kdTreeCmd.m_rayInput[i] = command->m_rayInput[i];
        kdTreeCmd.m_results[i].m_hitFraction = earlyOutHitFraction(i);
        kdTreeCmd.m_numResultsOut[i] = command->m_numResultsOut[i];
    }

    hkKdTreeCpuBroadphaseBundleCastCollector kdTreeCollector;
    kdTreeCollector.m_filter = filter;
    kdTreeCollector.m_command = &kdTreeCmd;
    kdTreeCollector.m_originalInput = command->m_rayInput;
    kdTreeCollector.m_workInput.m_filterInfo = command->m_rayInput[0].m_filterInfo;

    for (int i = 0; i < 4; ++i)
    {
        kdTreeCollector.m_numHits[i] = command->m_numResultsOut[i];
    }

    hkKdTreeUtils::RayBundle fromRayBundle;
    hkKdTreeUtils::RayBundle rayBundleTo;
    hkKdTreeRayCastJobUtil::makeBundleFromInputs(command->m_rayInput, fromRayBundle, rayBundleTo);

    hkVector4Comparison::Mask activeRayMask = hkAabbTreeQueryUtilsData::s_numRaysToMask[command->m_numActiveRays];
    hkKdTreeUtils::castRayBundleIterative(tree, fromRayBundle, rayBundleTo, &kdTreeCollector, activeRayMask);

    for (int i = 0; i < command->m_numActiveRays; ++i)
    {
        *command->m_results[i] = localResults[i];
        command->m_numResultsOut[i] = kdTreeCmd.m_numResultsOut[i];
    }

    kdTreeCollector.getHitFractions(earlyOutHitFraction);
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Multithreaded\\RayCastQuery\\hkpRayCastQueryJobUtils.cpp"

template<class Aabb>
void hkTreeRayCastJobUtil::castRayBundleAabbTree(hkAabbTree<Aabb, unsigned short> const * tree, hkpWorldRayCastBundleCommand * command,
    hkpCollisionFilter const * filter, hkVector4 & earlyOutHitFraction, hkSpu4WayCache * nodeCache, hkSpu4WayCache * dataCache,
    hkSpu4WayCache * leafCache, hkpWorldRayCastOutput * resultsOut, int * numHits)
{
    if (!tree)
    {
        return;
    }

    hkAabbTreeData::RayBundle bundle = hkAabbTreeQueryUtilsData::bundleRays(
        command->m_rayInput[0].m_from, command->m_rayInput[0].m_to,
        command->m_rayInput[1].m_from, command->m_rayInput[1].m_to,
        command->m_rayInput[2].m_from, command->m_rayInput[2].m_to,
        command->m_rayInput[3].m_from, command->m_rayInput[3].m_to,
        static_cast<hkVector4Comparison::Mask>(15));

    hkpWorldRayCastCommand singleCommands[4];
    hkCpuWorldRayCastCollector aabbCollectors[4];
    typename hkAabbTreeQueryUtils<Aabb, unsigned short>::Collector * collectorPtrs[4];
    float hitFractions[4];

    for (int i = 0; i < 4; ++i)
    {
        singleCommands[i].m_results = command->m_results[i];
        aabbCollectors[i].m_result = singleCommands[i].m_results;
        aabbCollectors[i].m_nextFreeResult = singleCommands[i].m_results;
        singleCommands[i].m_rayInput = command->m_rayInput[i];
        singleCommands[i].m_stopAfterFirstHit = command->m_stopAfterFirstHit;
        singleCommands[i].m_resultsCapacity = 1;
        singleCommands[i].m_numResultsOut = 0;
        aabbCollectors[i].m_filter = filter;
        aabbCollectors[i].m_input = &singleCommands[i].m_rayInput;
        aabbCollectors[i].m_command = &singleCommands[i];
        hitFractions[i] = earlyOutHitFraction(i);
        collectorPtrs[i] = &aabbCollectors[i];
    }

#line 183
    HK_ASSERT(0x397a8c17, command->m_numActiveRays != 0);
    bundle.m_mask = hkAabbTreeQueryUtilsData::s_numRaysToMask[command->m_numActiveRays];

    hkAabbTreeQueryUtils<Aabb, unsigned short>::castRayBundle(tree, tree->getRootNode(), HK_NULL, bundle, collectorPtrs, hitFractions);

    for (int i = 0; i < 4; ++i)
    {
        command->m_numResultsOut[i] = singleCommands[i].m_numResultsOut;
    }

    earlyOutHitFraction.set(hitFractions[0], hitFractions[1], hitFractions[2], hitFractions[3]);
}

void hkTreeRayCastJobUtil::castRayByCommands(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short> * aabbTree,
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * aabbTree16, hkKdTree * kdTree,
    hkpWorldRayCastCommand * commandArray, int numCommands, hkpCollisionFilter * filter,
    hkSpu4WayCache * collidableCache, hkSpu4WayCache * shapeCache, hkSpu4WayCache * transformCache)
{
    if (!numCommands)
    {
        return;
    }
#line 461
    HK_ASSERT(0x3f3048d6, 0);
}

void hkTreeRayCastJobUtil::castRayBundleByCommands(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short> * aabbTree,
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * aabbTree16, hkKdTree * kdTree,
    hkpWorldRayCastBundleCommand * commandArray, int numCommands, hkpCollisionFilter * filter,
    hkSpu4WayCache * collidableCache, hkSpu4WayCache * shapeCache, hkSpu4WayCache * transformCache)
{
    if (!numCommands)
    {
        return;
    }
#line 545
    HK_ASSERT(0x2a6644f7, 0);
}

#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

template void hkTreeRayCastJobUtil::castRayBundleAabbTree<hkAabbTreeData::hkAabbTreeAabb>(
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short> const * tree, hkpWorldRayCastBundleCommand * command,
    hkpCollisionFilter const * filter, hkVector4 & earlyOutHitFraction, hkSpu4WayCache * nodeCache, hkSpu4WayCache * dataCache,
    hkSpu4WayCache * leafCache, hkpWorldRayCastOutput * resultsOut, int * numHits);

template void hkTreeRayCastJobUtil::castRayBundleAabbTree<hkAabbTreeData::hkAabbTreeAabb16>(
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const * tree, hkpWorldRayCastBundleCommand * command,
    hkpCollisionFilter const * filter, hkVector4 & earlyOutHitFraction, hkSpu4WayCache * nodeCache, hkSpu4WayCache * dataCache,
    hkSpu4WayCache * leafCache, hkpWorldRayCastOutput * resultsOut, int * numHits);

/* ---------- private code */
