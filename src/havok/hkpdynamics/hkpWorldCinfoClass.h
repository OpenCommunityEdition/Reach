#pragma once
#ifndef __HKPWORLDCINFOCLASS_H__
#define __HKPWORLDCINFOCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpWorldCinfo.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClassEnum const * hkpWorldCinfoSolverTypeEnum;
extern hkClassEnum const * hkpWorldCinfoSimulationTypeEnum;
extern hkClassEnum const * hkpWorldCinfoContactPointGenerationEnum;
extern hkClassEnum const * hkpWorldCinfoBroadPhaseBorderBehaviourEnum;
extern hkClassEnum const * hkpWorldCinfoTreeUpdateTypeEnum;

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkAabbClass;
extern hkClass const hkpCollisionFilterClass;
extern hkClass const hkpConvexListFilterClass;
extern hkClass const hkWorldMemoryAvailableWatchDogClass;
extern hkClass const hkpWorldCinfoClass;
extern hkTypeInfo const hkpWorldCinfoTypeInfo;

struct hkpWorldCinfoDefaultStruct
{
    int offsets[52];
    float gravity[4];
    int broadPhaseQuerySize;
    bool autoUpdateKdTree;
    float collisionTolerance;
    float expectedMaxLinearVelocity;
    int sizeOfToiEventQueue;
    float expectedMinPsiDeltaTime;
    float solverDamp;
    int solverIterations;
    int solverMicrosteps;
    float snapCollisionToConvexEdgeThreshold;
    float snapCollisionToConcaveEdgeThreshold;
    float iterativeLinearCastEarlyOutDistance;
    int iterativeLinearCastMaxIterations;
    bool shouldActivateOnRigidBodyTransformChange;
    float deactivationReferenceDistance;
    float toiCollisionResponseRotateNormal;
    int maxSectorsPerCollideTask;
    bool processToisMultithreaded;
    int maxEntriesPerToiCollideTask;
    int maxNumToiCollisionPairsSinglethreaded;
    float numToisTillAllowedPenetrationSimplifiedToi;
    float numToisTillAllowedPenetrationToi;
    float numToisTillAllowedPenetrationToiHigher;
    float numToisTillAllowedPenetrationToiForced;
    bool enableDeactivation;
    bool enableSimulationIslands;
    unsigned int minDesiredIslandSize;
    bool processActionsInSingleThread;
    float frameMarkerPsiSnap;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDCINFOCLASS_H__

