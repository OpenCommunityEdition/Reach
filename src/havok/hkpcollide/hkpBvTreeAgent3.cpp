#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkpcollide/hkpBvTreeAgent3.h"
#include "havok/hkpcollide/hkpAgentMachineUtil.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpcollide/hkpListAgent3.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpMoppBvTreeShapeClass.h"
#include "havok/hkpcollide/hkpTriSampledHeightFieldBvTreeShape.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent3\\BvTree3\\hkpBvTreeAgent3.cpp"

void hkBvTreeAgent3::initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs)
{
    funcs.m_createFunc = hkListAgent3::create;
    funcs.m_processFunc = process;
    funcs.m_sepNormalFunc = HK_NULL;
    funcs.m_cleanupFunc = HK_NULL;
    funcs.m_removePointFunc = HK_NULL;
    funcs.m_commitPotentialFunc = HK_NULL;
    funcs.m_createZombieFunc = HK_NULL;
    funcs.m_updateFilterFunc = updateFilter;
    funcs.m_calcStatisticsFunc = calcStatistics;
    funcs.m_invalidateTimFunc = invalidateTim;
    funcs.m_warpTimeFunc = warpTime;
    funcs.m_destroyFunc = hkListAgent3::destroy;
    funcs.m_isPredictive = true;
}

void hkBvTreeAgent3::registerAgent3(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::Agent3Funcs funcs;
    initAgentFunc(funcs);
    dispatcher->registerAgent3(funcs, HK_SHAPE_ALL, HK_SHAPE_BV_TREE);
}

void * hkBvTreeAgent3::process(hkpAgent3ProcessInput const & input, hkpAgentEntry *, void * agentData, hkVector4 *, hkpProcessCollisionOutput & output)
{
    {
        hkMonitorStream & stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerBeginListCommand * command = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(stream.getEnd());
            command->m_commandAndMonitor = "LtBvTree3";
            command->m_firstSplit = "StQueryTree";
            command->setTime();
            stream.setEnd(reinterpret_cast<char *>(command + 1));
        }
    }

    hkLocalBuffer<hkpShapeKey> hitList(4096, HK_NULL);
    int numHits;
    {
        hkTransform bTa;
        bTa.setInverse(input.m_aTb);
        numHits = calcAabbAndQueryTree(*input.m_bodyA, *input.m_bodyB, bTa, input.m_linearTimInfo,
            *input.m_input, HK_NULL, hitList.begin(), 4096);
    }
#line 100
    HK_ASSERT2(0xf0432345, numHits<0 || hitList[ numHits ] == HK_INVALID_SHAPE_KEY, "Your result from queryAabb deleted the HK_INVALID_SHAPE_KEY entry");

    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpShapeContainer const * shapeContainer = getShapeContainerFrom(input.m_bodyB, buffer);
    HK_MONITOR_TIMER("StNarrow");
    hkpShapeKey * hits = numHits >= 0 ? hitList.begin() : HK_NULL;
    hkAgent1nMachine_Process(agent, input, shapeContainer, hits, output);
    HK_MONITOR_TIMER("lt");
    return hkAddByteOffset(agentData, (sizeof(hkpAgent1nTrack) + 15) & ~15);
}

void hkBvTreeAgent3::updateFilter(hkpAgentEntry *, void * agentData, hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr, hkpConstraintOwner & owner)
{
#line 123
    HK_ASSERT(0xf031ed45, bodyB.getShape()->getType() == HK_SHAPE_BV_TREE || bodyB.getShape()->getType() == HK_SHAPE_MOPP);
    hkpBvTreeShape const * bvTreeShape = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
    hkpShapeContainer const * container = bvTreeShape->getContainer();
    hkpAgent1nMachine_VisitorInput filterInput;
    filterInput.m_bodyA = &bodyA;
    filterInput.m_bodyB = &bodyB;
    filterInput.m_input = &input;
    filterInput.m_contactMgr = mgr;
    filterInput.m_constraintOwner = &owner;
    filterInput.m_containerB = container;
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    hkAgent1nMachine_UpdateShapeCollectionFilter(agent, filterInput);
}

void hkBvTreeAgent3::calcStatistics(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input, hkStatisticsCollector * collector)
{
    collector->pushDir("hkBvTreeAgent3");
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    hkpAgentMachineUtil::calc1nStatistics(*agent, input, collector);
    collector->popDir();
}

void hkBvTreeAgent3::invalidateTim(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input)
{
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    hkAgent1nMachine_InvalidateTim(agent, input);
}

void hkBvTreeAgent3::warpTime(hkpAgentEntry *, void * agentData, float oldTime, float newTime, hkpCollisionInput const & input)
{
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    hkAgent1nMachine_WarpTime(agent, oldTime, newTime, input);
}

int hkBvTreeAgent3::calcAabbAndQueryTree(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkTransform const & bTa,
        hkVector4 const & linearTimInfo, hkpProcessCollisionInput const & input, hkAabb * cachedAabb,
        unsigned int * hitList, int maxHits)
{
    int numHits;
    hkAabb bounds;
    {
        hkMotionState const * motionA = bodyA.getMotionState();
        hkMotionState const * motionStateB = bodyB.getMotionState();
        hkVector4 relativeTim;
        relativeTim._setRotatedInverseDir(bodyB.getTransform().getRotation(), linearTimInfo);
        hkVector4 size;
        if (input.m_collisionQualityInfo->m_useContinuousPhysics.val())
        {
            hkVector4 center;
            float deltaA = (motionA->m_deltaAngle(3) + motionStateB->m_deltaAngle(3)) * motionA->m_objectRadius;
            float expB = motionStateB->m_deltaAngle(3) * motionStateB->m_deltaAngle(3) * motionStateB->m_objectRadius;
            float linTol = input.m_tolerance * 0.5f + (deltaA + expB);
            bodyA.getShape()->getAabb(bTa, linTol, bounds);
    
            // The swept shape cannot extend beyond its bounding sphere.
            hkVector4 sphereRad, pMax, minPos;
            sphereRad.setAll3(motionA->m_objectRadius + input.m_tolerance * 0.5f + expB);
            center._setTransformedInversePos(bodyB.getTransform(), motionA->getSweptTransform().m_centerOfMass1);
            pMax.setAdd4(center, sphereRad);
            minPos.setSub4(center, sphereRad);
            bounds.m_min.setMax4(bounds.m_min, minPos);
            bounds.m_max.setMin4(bounds.m_max, pMax);
            size.setSub4(bounds.m_max, bounds.m_min);
    
            if (motionStateB->m_deltaAngle(3) > 0.0f)
            {
                hkVector4 relativePosition, additionalTim;
                relativePosition.setSub4(center, motionStateB->getSweptTransform().m_centerOfMassLocal);
                additionalTim.setCross(relativePosition, motionStateB->m_deltaAngle);
                float timeScale = input.m_stepInfo.m_deltaTime * motionStateB->getSweptTransform().getInvDeltaTime();
                relativeTim.addMul4(timeScale, additionalTim);
            }
    
            hkVector4 negativeSweep, moveMax, zeroVec;
            zeroVec.setZero4();
            negativeSweep.setMin4(zeroVec, relativeTim);
            moveMax.setMax4(zeroVec, relativeTim);
            bounds.m_min.add4(negativeSweep);
            bounds.m_max.add4(moveMax);
        }
        else
        {
            float tolerance = input.m_tolerance * 0.5f;
            bodyA.getShape()->getAabb(bTa, tolerance, bounds);
            size.setSub4(bounds.m_max, bounds.m_min);
        }
    
        if (cachedAabb)
        {
            if (cachedAabb->contains(bounds))
            {
                return -1;
            }
    
            hkVector4 zeroVec, negativeSweep, moveMax, tolerance;
            zeroVec.setZero4();
            negativeSweep.setMin4(zeroVec, relativeTim);
            moveMax.setMax4(zeroVec, relativeTim);
            tolerance.setAll3(input.m_tolerance * 0.5f);
            bounds.m_min.sub4(tolerance);
            bounds.m_max.add4(tolerance);
    
            // Limit the extra query region to a timeScale of the body's size.
            float expFactor = 0.4f;
            float negScale = -2.0f;
            hkVector4 lowerExpansion, maxExt, halfExt, minExpansion;
            lowerExpansion.setMul4(negScale, moveMax);
            maxExt.setMul4(negScale, negativeSweep);
            halfExt.setMul4(expFactor, size);
            maxExt.setMin4(maxExt, halfExt);
            minExpansion.setNeg4(halfExt);
            lowerExpansion.setMax4(lowerExpansion, minExpansion);
            bounds.m_min.add4(lowerExpansion);
            bounds.m_max.add4(maxExt);
            *cachedAabb = bounds;
        }
    }

    {
        hkpBvTreeShape const * tree = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
        numHits = tree->queryAabb(bounds, hitList, maxHits);
    }
    if (numHits > 256)
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "Peformance warning: hkpBvTreeShape::queryAabb() returned more than 256 hkpShapeKey hits.";
#line 372
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xad345a23, buf, __FILE_HAVOK__, __LINE__);
    }
    if (numHits >= maxHits)
    {
        hkpBvTreeShape const * tree = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
        numHits = input.m_filter->numShapeKeyHitsLimitBreached(input, bodyA, bodyB, tree, bounds, hitList, maxHits);
        numHits = hkMath::min2(numHits, maxHits - 1);
    }
    hkAlgorithm::quickSort(hitList, numHits);
    hitList[numHits] = HK_INVALID_SHAPE_KEY;
    return numHits;
}

hkpShapeContainer const * hkBvTreeAgent3::getShapeContainerFrom(hkpCdBody const * parent, hkpShapeBuffer &)
{
    hkpShape const * shape = parent->getShape();
    return shape->getContainer();
}

hkpShapeCollection const * hkBvTreeAgent3::getShapeCollectionIfBvTreeSupportsAabbQueries(hkpCdBody const * body, hkpShapeBuffer &)
{
    hkpBvTreeShape const * shape = static_cast<hkpBvTreeShape const *>(body->getShape());
    switch (shape->getType())
    {
    case HK_SHAPE_MOPP:
        {
            hkpMoppBvTreeShape const * mopp = static_cast<hkpMoppBvTreeShape const *>(shape);
            return mopp->getShapeCollection();
        }
    case HK_SHAPE_BV_TREE:
        if (shape->m_bvTreeType == hkpBvTreeShape::BVTREE_TRISAMPLED_HEIGHTFIELD)
        {
            hkpTriSampledHeightFieldBvTreeShape const * field = static_cast<hkpTriSampledHeightFieldBvTreeShape const *>(shape);
            return field->getShapeCollection();
        }
        return HK_NULL;
    default:
        return HK_NULL;
    }
}

unsigned int hkpBvTreeShape::queryAabb(hkAabb const & aabb, unsigned int * hits, int maxHits) const
{
    return queryAabbImpl(aabb, hits, maxHits);
}
