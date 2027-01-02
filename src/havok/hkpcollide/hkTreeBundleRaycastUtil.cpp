/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_TREE_BUNDLE_RAYCAST_UTIL_INTERNAL

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Multithreaded\\RayCastQuery\\Util\\hkTreeBundleRaycastUtil.cpp"

#include "havok/hkpcollide/hkTreeBundleRaycastUtil.h"
#include "havok/hkpcollide/hkTreeBundleRaycastUtilInternal.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkJobThreadPool.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkWin32Semaphore.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Multithreaded\\RayCastQuery\\Util\\hkTreeBundleRaycastUtil.cpp"

/* ---------- public code */

inline hkSimdReal hkVector4::fastNormalizeWithLength3()
{
    return normalizeWithLength3();
}

void hkTreeBundleRayCastUtil::startWorldRayCastWithAutoBundleJobs(
    hkVector4 const * rayFrom,
    hkVector4 const * rayTo,
    int numRays,
    float angleVariance,
    float distanceVariance2,
    hkpWorldRayCastJob * worldRayCastJob,
    hkJobQueue * jobQueue,
    hkJobThreadPool * jobThreadPool,
    hkpWorldRayCastOutput * resultBuffer,
    bool scanAllInJobs)
{
    if (scanAllInJobs)
    {
        HK_MONITOR_TIMER_LIST("LtAutoJob", "StAddJobs");
        hkpWorldRayCastCommand * singleCommands = const_cast<hkpWorldRayCastCommand *>(worldRayCastJob->m_commandArray);
        hkpWorldRayCastBundleCommand * bundledCommands = reinterpret_cast<hkpWorldRayCastBundleCommand *>(const_cast<void *>(worldRayCastJob->m_rayBundleThreshold));

        for (int i = 0; i < 8; i++)
        {
            hkpWorldRayCastWithAutoBundleJob autoJob;
            autoJob.m_rayIndices = HK_NULL;
            autoJob.m_octantIdx = i;
            autoJob.m_numIndices = 0;
            autoJob.m_rayFrom = rayFrom;
            autoJob.m_rayTo = rayTo;
            autoJob.m_numRays = numRays;
            autoJob.m_angleVariance = angleVariance;
            autoJob.m_distanceVariance2 = distanceVariance2;
            autoJob.m_resultBuffer = resultBuffer;
            autoJob.m_singleCommands = singleCommands;
            autoJob.m_bundledCommands = bundledCommands;
            autoJob.m_collisionInput = worldRayCastJob->m_collisionInput;
            autoJob.m_jobHeader = worldRayCastJob->m_jobHeader;
            autoJob.m_semaphore = worldRayCastJob->m_semaphore;
            autoJob.m_broadPhase = worldRayCastJob->m_broadPhase;
            autoJob.m_aabbTreeFp = worldRayCastJob->m_kdTree;
            autoJob.m_aabbTreeInt16 = worldRayCastJob->m_aabbTree;
            autoJob.m_kdTree = static_cast<hkKdTree const *>(worldRayCastJob->m_extraTree);
            jobQueue->addJob(autoJob, hkJobQueue::JOB_PRIORITY_LOW);
            singleCommands += numRays;
            bundledCommands += numRays;
        }

        jobThreadPool->processAllJobs(jobQueue);
        HK_MONITOR_TIMER("StWaitThreads");
        jobThreadPool->waitForCompletion();
        HK_MONITOR_TIMER("lt");
        worldRayCastJob->m_semaphore->acquire();
        return;
    }

    HK_MONITOR_TIMER("TtCPUSplit");
    hkArray<hkVector4> rayVectorNormalized(numRays);
    hkArray<hkSimdReal> rayLength(numRays);
    hkArray<hkArray<int> > divided(8);
    int octCounts[8];

    splitToOctant(rayFrom, rayTo, numRays, rayVectorNormalized.begin(), rayLength.begin(), divided.begin(), octCounts);

    hkArray<int> numSingleCommands(8);
    hkArray<int> numBundledCommands(8);

    hkpWorldRayCastCommand * curSingle = const_cast<hkpWorldRayCastCommand *>(worldRayCastJob->m_commandArray);
    hkpWorldRayCastBundleCommand * bundleArr = reinterpret_cast<hkpWorldRayCastBundleCommand *>(const_cast<void *>(worldRayCastJob->m_rayBundleThreshold));

    for (int i = 0; i < 8; i++)
    {
        if (divided[i].getSize() == 0)
        {
            continue;
        }
        hkpWorldRayCastWithAutoBundleJob autoJob;
        autoJob.m_rayIndices = divided[i].begin();
        autoJob.m_numIndices = divided[i].getSize();
        autoJob.m_rayFrom = rayFrom;
        autoJob.m_rayTo = rayTo;
        autoJob.m_numRays = numRays;
        autoJob.m_angleVariance = angleVariance;
        autoJob.m_distanceVariance2 = distanceVariance2;
        autoJob.m_resultBuffer = resultBuffer;
        autoJob.m_singleCommands = curSingle;
        autoJob.m_bundledCommands = bundleArr;
        autoJob.m_collisionInput = worldRayCastJob->m_collisionInput;
        autoJob.m_jobHeader = worldRayCastJob->m_jobHeader;
        autoJob.m_semaphore = worldRayCastJob->m_semaphore;
        autoJob.m_broadPhase = worldRayCastJob->m_broadPhase;
        autoJob.m_aabbTreeFp = worldRayCastJob->m_kdTree;
        autoJob.m_aabbTreeInt16 = worldRayCastJob->m_aabbTree;
        autoJob.m_kdTree = static_cast<hkKdTree const *>(worldRayCastJob->m_extraTree);
        jobQueue->addJob(autoJob, hkJobQueue::JOB_PRIORITY_LOW);
        curSingle += numRays;
        bundleArr += numRays;
    }

    HK_MONITOR_TIMER("Et");
    HK_MONITOR_TIMER("TtAutoBundleJobs");
    jobThreadPool->processAllJobs(jobQueue);
    jobThreadPool->waitForCompletion();
    worldRayCastJob->m_semaphore->acquire();
    HK_MONITOR_TIMER("Et");
}

void hkTreeBundleRayCastUtil::splitToOctant(
    hkVector4 const * rayFrom,
    hkVector4 const * rayTo,
    int numRays,
    hkVector4 * rayVectorNormalized,
    hkSimdReal * rayLength,
    hkArray<int> * dividedRayIdx,
    int * numRaysEachOctant)
{
    for (int i = 0; i < numRays; i++)
    {
        hkVector4 * rayVec = &rayVectorNormalized[i];
        rayVec->setSub4(rayTo[i], rayFrom[i]);
        rayLength[i] = rayVec->fastNormalizeWithLength3();
        rayLength[i] = hkMath::pow(rayLength[i], 2.0f);
    }

    for (int i = 0; i < 8; i++)
    {
        numRaysEachOctant[i] = 0;
        dividedRayIdx[i].reserve(numRays);
    }

    for (int i = 0; i < numRays; i++)
    {
        hkVector4Comparison comp = rayVectorNormalized[i].compareLessThanZero4();
        int octIdx = 0;
        octIdx += comp.anyIsSet(hkVector4Comparison::MASK_X) ? 1 : 0;
        octIdx += comp.anyIsSet(hkVector4Comparison::MASK_Y) ? 2 : 0;
        octIdx += comp.anyIsSet(hkVector4Comparison::MASK_Z) ? 4 : 0;
        numRaysEachOctant[octIdx]++;
        dividedRayIdx[octIdx].pushBackUnchecked(i);
    }
}

void writeCommands(
    hkLocalArray<int4> const & clusters,
    hkVector4 const * rayFrom,
    hkVector4 const * rayTo,
    hkpWorldRayCastOutput * resultBuffer,
    hkpWorldRayCastCommand * singleCommandsOut,
    int & numSingleCommandsOut,
    hkpWorldRayCastBundleCommand * bundledCommandsOut,
    int & nBundledCommandsOut)
{
    hkpWorldRayCastOutput * resultPtr = resultBuffer;
    int numSingle = 0;
    int nBundled = 0;
    hkpWorldRayCastCommand * singleOut = singleCommandsOut;
    hkpWorldRayCastBundleCommand * curBundle = bundledCommandsOut;
    int nClusters = clusters.getSize();

    for (int i = 0; i < nClusters; i++)
    {
        int4 const & cluster = clusters[i];
        if (cluster.getSize() == 1)
        {
            int rayIdx = cluster[0];
            singleOut->m_rayInput.m_from = rayFrom[rayIdx];
            singleOut->m_rayInput.m_to = rayTo[rayIdx];
            singleOut->m_rayInput.m_filterInfo = 0;
            singleOut->m_rayInput.m_enableShapeCollectionFilter = false;
            singleOut->m_results = resultPtr + rayIdx;
            singleOut->m_resultsCapacity = 1;
            singleOut->m_numResultsOut = 0;
            singleOut->m_stopAfterFirstHit = false;
            singleOut++;
            numSingle++;
        }
        else
        {
            int numActiveRays = cluster.getSize();
#line 257
            HK_ASSERT(0x52b99457, numActiveRays <= 4);
#line 258
            HK_ASSERT(0x04961824, numActiveRays > 0);
            for (int j = 0; j < numActiveRays; j++)
            {
                int rayIdx = cluster[j];
                curBundle->m_rayInput[j].m_from = rayFrom[rayIdx];
                curBundle->m_rayInput[j].m_to = rayTo[rayIdx];
                curBundle->m_rayInput[j].m_filterInfo = 0;
                curBundle->m_rayInput[j].m_enableShapeCollectionFilter = false;
                curBundle->m_results[j] = resultPtr + rayIdx;
                curBundle->m_numResultsOut[j] = 0;
            }
            curBundle->m_numActiveRays = numActiveRays;
            curBundle->m_stopAfterFirstHit = false;
            curBundle++;
            nBundled++;
        }
    }

    numSingleCommandsOut = numSingle;
    nBundledCommandsOut = nBundled;
}

void hkTreeBundleRayCastUtil::autoBundleFromList(
    int * indices,
    int numIndices,
    hkVector4 const * rayFrom,
    hkVector4 const * rayTo,
    int numRays,
    float angleVariance,
    float distanceVariance2,
    hkpWorldRayCastOutput * resultBuffer,
    hkpWorldRayCastCommand * singleCommandsOut,
    int & numSingleCommandsOut,
    hkpWorldRayCastBundleCommand * bundledCommandsOut,
    int & numBundledCommandsOut)
{
    float angleAllowance = hkMath::fabs(hkMath::cos(angleVariance));
    hkLocalArray<int4> clusters(numIndices);
    int * indexPtr = indices;

    for (int i = 0; i < numIndices; i++)
    {
        int rayIdx = *indexPtr++;
        hkVector4 pStart;
        reinterpret_cast<__vector4 &>(pStart) = reinterpret_cast<__vector4 const &>(rayFrom[rayIdx]);
        hkVector4 pEnd0;
        reinterpret_cast<__vector4 &>(pEnd0) = reinterpret_cast<__vector4 const &>(rayTo[rayIdx]);
        hkVector4 ray;
        ray.setSub4(pEnd0, pStart);
        hkSimdReal rayLength2 = hkMath::pow(ray.fastNormalizeWithLength3(), 2.0f);

        for (int j = 0; j < clusters.getSize(); j++)
        {
            int4 & cluster = clusters[j];
            if (cluster.isFull())
            {
                continue;
            }
#line 337
            HK_ASSERT(0x4c5c2bed, cluster.getSize() < 4);
            for (int k = 0; k < 1; k++)
            {
                int otherIdx = cluster[k];
                hkVector4 a0;
                reinterpret_cast<__vector4 &>(a0) = reinterpret_cast<__vector4 const &>(rayFrom[otherIdx]);
                hkVector4 otherN;
                reinterpret_cast<__vector4 &>(otherN) = reinterpret_cast<__vector4 const &>(rayTo[otherIdx]);
                hkVector4 otherVec;
                otherVec.setSub4(otherN, a0);
                otherVec.fastNormalize3();
                bool isClose = similaritiy(pStart, pEnd0, ray, a0, otherN, otherVec, angleAllowance, rayLength2 * hkSimdReal(distanceVariance2));
                if (isClose)
                {
                    cluster.pushBack(rayIdx);
                    goto next_ray;
                }
            }
        }
        {
            int4 newCluster;
            newCluster.pushBack(rayIdx);
            clusters.pushBackUnchecked(newCluster);
        }
    next_ray:;
    }

    writeCommands(clusters, rayFrom, rayTo, resultBuffer, singleCommandsOut, numSingleCommandsOut, bundledCommandsOut, numBundledCommandsOut);
}

void hkTreeBundleRayCastUtil::autoBundleScanAll(
    int octIdx,
    hkVector4 const * rayFrom,
    hkVector4 const * rayTo,
    int numRays,
    float angleVariance,
    float distanceVariance2,
    hkpWorldRayCastOutput * resultBuffer,
    hkpWorldRayCastCommand * singleCommandsOut,
    int & numSingleCommandsOut,
    hkpWorldRayCastBundleCommand * bundledCommandsOut,
    int & numBundledCommandsOut)
{
    float angleAllowance = hkMath::fabs(hkMath::cos(angleVariance));
    hkLocalArray<int4> clusters(numRays);
    hkVector4 const * fromPtr = rayFrom;
    hkVector4 const * curT = rayTo;

    for (int i = 0; i < numRays; i++, fromPtr++, curT++)
    {
        hkVector4 srcFrom;
        reinterpret_cast<__vector4 &>(srcFrom) = reinterpret_cast<__vector4 const &>(*fromPtr);
        hkVector4 pEnd;
        reinterpret_cast<__vector4 &>(pEnd) = reinterpret_cast<__vector4 const &>(*curT);
        hkVector4 rayV;
        rayV.setSub4(pEnd, srcFrom);
        hkVector4Comparison comp = rayV.compareLessThanZero4();
        int octant = 0;
        octant += comp.anyIsSet(hkVector4Comparison::MASK_X) ? 1 : 0;
        octant += comp.anyIsSet(hkVector4Comparison::MASK_Y) ? 2 : 0;
        octant += comp.anyIsSet(hkVector4Comparison::MASK_Z) ? 4 : 0;

        if (octant == octIdx)
        {
            int rayIdx = i;
            hkVector4 const * rayP0 = &srcFrom;
            hkVector4 const * v0 = &pEnd;
            hkSimdReal rayLength2 = hkMath::pow(rayV.fastNormalizeWithLength3(), 2.0f);
            hkVector4 const * refDir = &rayV;

            for (int j = 0; j < clusters.getSize(); j++)
            {
                int4 & cluster = clusters[j];
                if (cluster.isFull())
                {
                    continue;
                }
#line 433
                HK_ASSERT(0x1171cb81, cluster.getSize() < 4);
                for (int k = 0; k < 1; k++)
                {
                    int otherIdx = cluster[k];
                    hkVector4 a0;
                    reinterpret_cast<__vector4 &>(a0) = reinterpret_cast<__vector4 const &>(rayFrom[otherIdx]);
                    hkVector4 otherN;
                    reinterpret_cast<__vector4 &>(otherN) = reinterpret_cast<__vector4 const &>(rayTo[otherIdx]);
                    hkVector4 otherVec;
                    otherVec.setSub4(otherN, a0);
                    otherVec.fastNormalize3();
                    bool isClose = similaritiy(*rayP0, *v0, *refDir, a0, otherN, otherVec, angleAllowance, rayLength2 * hkSimdReal(distanceVariance2));
                    if (isClose)
                {
                    cluster.pushBack(rayIdx);
                    goto next_ray;
                }
            }
        }
        {
            int4 newCluster;
            newCluster.pushBack(rayIdx);
            clusters.pushBackUnchecked(newCluster);
        }
        next_ray:;
        }
    }

    writeCommands(clusters, rayFrom, rayTo, resultBuffer, singleCommandsOut, numSingleCommandsOut, bundledCommandsOut, numBundledCommandsOut);
}

bool hkTreeBundleRayCastUtil::similaritiy(
    hkVector4 const & points00,
    hkVector4 const & points01,
    hkVector4 const & rayVector0,
    hkVector4 const & points10,
    hkVector4 const & points11,
    hkVector4 const & rayVector1,
    float angleAllowance,
    float distanceAllowance)
{
    float dot = rayVector0.dot3(rayVector1);
    if (dot < angleAllowance)
    {
        return false;
    }

    hkSimdReal maxDist(distanceAllowance);
    hkVector4 ab[2];
    hkSimdReal d;
    ab[0].setSub4(points10, points00);
    ab[1].setSub4(points11, points01);

    d = ab[0].dot3(ab[0]);
    if (static_cast<float>(d) > static_cast<float>(maxDist))
    {
        return false;
    }

    d = ab[1].dot3(ab[1]);
    if (static_cast<float>(d) > static_cast<float>(maxDist))
    {
        return false;
    }

    return true;
}
