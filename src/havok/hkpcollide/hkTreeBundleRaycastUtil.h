#pragma once
#ifndef __HKTREEBUNDLERAYCASTUTIL_H__
#define __HKTREEBUNDLERAYCASTUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkArrayUtil.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpWorldRayCastOutput;
struct hkpWorldRayCastCommand;
struct hkpWorldRayCastBundleCommand;
struct hkpWorldRayCastJob;
class hkJobQueue;
class hkJobThreadPool;

class hkTreeBundleRayCastUtil
{
public:
    static void startWorldRayCastWithAutoBundleJobs(
        hkVector4 const * rayFrom,
        hkVector4 const * rayTo,
        int numRays,
        float angleVariance,
        float distanceVariance2,
        hkpWorldRayCastJob * worldRayCastJob,
        hkJobQueue * jobQueue,
        hkJobThreadPool * jobThreadPool,
        hkpWorldRayCastOutput * resultBuffer,
        bool scanAllInJobs = false);

    static void splitToOctant(
        hkVector4 const * rayFrom,
        hkVector4 const * rayTo,
        int numRays,
        hkVector4 * rayVectorNormalized,
        hkSimdReal * rayLength,
        hkArray<int> * dividedRayIdx,
        int * numRaysEachOctant);

    static void autoBundleFromList(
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
        int & numBundledCommandsOut);

    static void autoBundleScanAll(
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
        int & numBundledCommandsOut);

private:
    static bool similaritiy(
        hkVector4 const & points00,
        hkVector4 const & points01,
        hkVector4 const & rayVector0,
        hkVector4 const & points10,
        hkVector4 const & points11,
        hkVector4 const & rayVector1,
        float angleAllowance,
        float distanceAllowance);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKTREEBUNDLERAYCASTUTIL_H__

