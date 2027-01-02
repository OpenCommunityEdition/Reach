#define HK_COLLECTION_COLLECTION_AGENT3_INTERNAL
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAabbUtilInline.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hk1AxisSweep.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCollectionCollectionAgent3.h"
#include "havok/hkpcollide/hkpBvTreeAgent3.h"
#include "havok/hkpcollide/hkpListAgent3.h"
#include "havok/hkpcollide/hkpAgent1nMachine.h"
#include "havok/hkpcollide/hkpAgent1nMachineProcess.h"
#include "havok/hkpcollide/hkpAgentMachineUtil.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpListShapeClass.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

#define HK_MAX_NUM_HITS_PER_AABB_QUERY 4096

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent3\\CollectionCollection3\\hkpCollectionCollectionAgent3.cpp"

bool hkpCollectionCollectionAgent3::g_agentRegistered;

void hkpCollectionCollectionAgent3::initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs)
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

void hkpCollectionCollectionAgent3::registerAgent3(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::Agent3Funcs funcs;
    initAgentFunc(funcs);
    dispatcher->registerAgent3(funcs, HK_SHAPE_BV_TREE, HK_SHAPE_BV_TREE);
    funcs.m_ignoreSymmetricVersion = true;
    funcs.m_reusePreviousEntry = true;
    dispatcher->registerAgent3(funcs, HK_SHAPE_COLLECTION, HK_SHAPE_BV_TREE);
    dispatcher->registerAgent3(funcs, HK_SHAPE_BV_TREE, HK_SHAPE_COLLECTION);
    dispatcher->registerAgent3(funcs, HK_SHAPE_COLLECTION, HK_SHAPE_COLLECTION);
    dispatcher->m_agent2Registered = true;
    g_agentRegistered = true;
}

int hkCollectionBvTreeAgent3_extractCachedAabbsOrRecalculate(
    hkpCdBody const * body,
    hkpCdBody const * bodyB,
    hkpShapeContainer const * shapeContainer,
    hkpProcessCollisionInput const & input,
    hk1AxisSweep::AabbInt * aabbsOut,
    int aabbsCapacity,
    int)
{
    int useContinuous = input.m_collisionQualityInfo->m_useContinuousPhysics;
    int numChildAabbs = 0;
    hkpCollidable::BoundingVolumeData const * bvData = HK_NULL;

    if (!body->getParent())
    {
        bvData = &static_cast<hkpCollidable const *>(body)->m_boundingVolumeData;
        if (bvData->m_childShapeAabbs != HK_NULL && bvData->isValid())
        {
            if (bvData->m_numChildShapeAabbs == 0)
            {
                return 0;
            }
            hkAabbUint32 const * src = bvData->m_childShapeAabbs;
            {
                unsigned int const * keys = bvData->m_childShapeKeys;
                for (int i = 0; i < bvData->m_numChildShapeAabbs; ++i)
                {
                    hk1AxisSweep::AabbInt * aabbOut = &aabbsOut[i];
                    if (useContinuous)
                    {
                        hkVector4Util::uncompressExpandedAabbUint32(*src, *reinterpret_cast<hkAabbUint32 *>(aabbOut));
                    }
                    else
                    {
                        *reinterpret_cast<hkAabbUint32 *>(aabbOut) = *src;
                    }
                    aabbOut->getKey() = *keys;
                    ++src;
                    ++keys;
                    ++numChildAabbs;
                }
            }
            if (!useContinuous)
            {
                goto check;
            }
            goto sort;
        }
    }

    if (bvData != HK_NULL && bvData->isValid() && bodyB != HK_NULL)
    {
        hkAabbUint32 const * src;
        {
            hk1AxisSweep::AabbInt * aabbOut;
#line 166
            HK_ASSERT2(0xad873433, bvData->m_childShapeAabbs == HK_NULL && aabbsCapacity == 1, "We're assuming this block is for a hkpCdBody coming from the hkpCollectionAgent3.");
            aabbOut = aabbsOut;
#line 170
            HK_ASSERT2(0x46aefcee, (((hkUlong)bvData) & 0xF) == 0, "Unaligned bounding volume data!");
            src = reinterpret_cast<hkAabbUint32 const *>(bvData);
            if (useContinuous)
            {
                hkVector4Util::uncompressExpandedAabbUint32(*src, *reinterpret_cast<hkAabbUint32 *>(aabbOut));
            }
            else
            {
                *reinterpret_cast<hkAabbUint32 *>(aabbOut) = *src;
            }
            aabbOut->getKey() = 0;
        }
        ++numChildAabbs;
        goto check;
    }
    else
    {
        hkAabbUtil::OffsetAabbInput offsetInput;
        if (useContinuous)
        {
            hkAabbUtil::initOffsetAabbInput(body->getRootCollidable()->getMotionState(), offsetInput);
        }
        hkpShapeBuffer buffer;
        for (hkpShapeKey key = shapeContainer->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = shapeContainer->getNextKey(key))
        {
            hkpShape const * child = shapeContainer->getChildShape(key, buffer);
            {
                hkAabb aabb;
                child->getAabb(body->getTransform(), input.m_tolerance, aabb);
                if (useContinuous)
                {
                    hkAabbUtil::sweepOffsetAabb(offsetInput, aabb, aabb);
                }
                {
                    hk1AxisSweep::AabbInt * aabbOut = &aabbsOut[numChildAabbs++];
                    hkVector4Util::convertAabbToUint32(aabb, input.m_aabb32Info.m_bitOffsetLow, input.m_aabb32Info.m_bitOffsetHigh, input.m_aabb32Info.m_bitScale, *reinterpret_cast<hkAabbUint32 *>(aabbOut));
                    aabbOut->getKey() = key;
                }
            }
        }
    }

sort:
    hkAlgorithm::quickSort(aabbsOut, numChildAabbs);

check:
#line 241
    HK_ASSERT2(0xad9755ba, numChildAabbs <= aabbsCapacity, "AABB array size & num elements don't match.");
    return numChildAabbs;
}

void hkCollectionBvTreeAgent3_calcAabbs(
    hkpAgent3ProcessInput const & input,
    hkpShapeContainer const * shapeContainer,
    hkpCdBody const * body,
    unsigned int const * hitList,
    int numHits,
    hk1AxisSweep::AabbInt * __restrict aabbsOut)
{
    hkAabbUtil::OffsetAabbInput offsetInput;
    int i;
    {
        int useContinuous = input.m_input->m_collisionQualityInfo->m_useContinuousPhysics.val();
        if (useContinuous)
        {
            hkAabbUtil::initOffsetAabbInput(body->getRootCollidable()->getMotionState(), offsetInput);
        }
        for (i = 0; i < numHits; ++i)
        {
            hkpShapeKey key = hitList[i];
            hkpShapeBuffer buffer;
            hkpShape const * child = shapeContainer->getChildShape(key, buffer);
            {
                hkAabb aabb;
                child->getAabb(body->getTransform(), input.m_input->m_tolerance, aabb);
                if (useContinuous)
                {
                    hkAabbUtil::sweepOffsetAabb(offsetInput, aabb, aabb);
                }
                hkVector4Util::convertAabbToUint32(aabb,
                    input.m_input->m_aabb32Info.m_bitOffsetLow,
                    input.m_input->m_aabb32Info.m_bitOffsetHigh,
                    input.m_input->m_aabb32Info.m_bitScale,
                    reinterpret_cast<hkAabbUint32 &>(aabbsOut[i]));
                aabbsOut[i].getKey() = key;
            }
        }
    }
}

void * hkpCollectionCollectionAgent3::process(hkpAgent3ProcessInput const & input, hkpAgentEntry *, void * agentData, hkVector4 *, hkpProcessCollisionOutput & output)
{
    HK_MONITOR_TIMER_LIST("LtCollColl3", "StInit");
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    bool const shapeAisCollection = (0 == input.m_input->m_dispatcher->hasAlternateType(input.m_bodyA->getShape()->getType(), HK_SHAPE_BV_TREE));
    bool const shapeBisCollection = (0 == input.m_input->m_dispatcher->hasAlternateType(input.m_bodyB->getShape()->getType(), HK_SHAPE_BV_TREE));
    bool bIsFirst;

    if (shapeAisCollection | shapeBisCollection)
    {
        bIsFirst = shapeAisCollection;
        if ((shapeAisCollection && input.m_bodyA->getShape()->getType() != HK_SHAPE_LIST) ||
            (shapeBisCollection && input.m_bodyB->getShape()->getType() != HK_SHAPE_LIST))
        {
#line 303
            HK_WARN_ONCE(0xad744aa3, "For perfomance reasons, it's advised to only use hkListShapes for compound moving bodies. Other collections are too slow. If you use a different collection be sure to wrap it with an hkpBvTreeShape.");
        }
    }
    else
    {
        bool isRootWithAllocA = (!input.m_bodyA->m_parent && static_cast<hkpCollidable const *>(input.m_bodyA.val())->m_boundingVolumeData.m_childShapeAabbs != HK_NULL) ? true : false;
        bool isRootWithAllocB = (!input.m_bodyB->m_parent && static_cast<hkpCollidable const *>(input.m_bodyB.val())->m_boundingVolumeData.m_childShapeAabbs != HK_NULL) ? true : false;
        if (isRootWithAllocA == isRootWithAllocB)
        {
            bool isListA;
            {
                __declspec(align(16)) hkpShapeBuffer bvBufferA;
                {
                    hkpShapeCollection const * collectionA;
                    {
                        hkpShapeCollection const * collectionB;
                        collectionA = hkBvTreeAgent3::getShapeCollectionIfBvTreeSupportsAabbQueries(input.m_bodyA, bvBufferA);
                        {
                            __declspec(align(16)) hkpShapeBuffer bvBufferB;
                            collectionB = hkBvTreeAgent3::getShapeCollectionIfBvTreeSupportsAabbQueries(input.m_bodyB, bvBufferB);
                            isListA = (collectionA != HK_NULL) ? (collectionA->getType() == HK_SHAPE_LIST) : false;
                            {
                                bool isListB = (collectionB != HK_NULL) ? (collectionB->getType() == HK_SHAPE_LIST) : false;
                                if (isListA && isListB)
                                {
                                    bIsFirst = static_cast<hkpListShape const *>(collectionA)->hkpListShape::getNumChildShapes() <=
                                               static_cast<hkpListShape const *>(collectionB)->hkpListShape::getNumChildShapes();
                                }
                                else if (isListA | isListB)
                                {
                                    bIsFirst = isListA;
                                }
                                else
                                {
                                    bIsFirst = input.m_bodyA->getMotionState()->m_objectRadius <= input.m_bodyB->getMotionState()->m_objectRadius;
#line 350
                                    HK_WARN_ONCE(0xad744aa3, "Colliding two hkBvTreeShapes where neither contains a hkpListShape collections. For perfomance reasons, it's advised for one to have a hkpListShape collection. Other collections are too slow.");
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            bIsFirst = isRootWithAllocA;
        }
    }

    __declspec(align(16)) hkpShapeBuffer bufferA;
    hkpShapeContainer const * shapeContainerA = hkBvTreeAgent3::getShapeContainerFrom(input.m_bodyA, bufferA);
    __declspec(align(16)) hkpShapeBuffer bufferB;
    hkpShapeContainer const * shapeContainerB = hkBvTreeAgent3::getShapeContainerFrom(input.m_bodyB, bufferB);

    hkShapeKeyPair * shapeKeyPairs = hkAllocateStack<hkShapeKeyPair>(4096, "ShapeKeyPairs");
    int numShapeKeyPairs;
    {
        hkpCdBody const * firstCdBody;
        {
            hk1AxisSweep::AabbInt * aabbsFirst;
            {
                hk1AxisSweep::AabbInt * aabbsSecond;
                {
                    int shrinkCount;
                    {
                        int numFirst;
                        {
                            int numSecond;
                            {
                                hkpShapeContainer const * secondContainer;
                                {
                                    hkpCdBody const * secondCdBody;
                                    numFirst = 0;
                                    numSecond = 0;

        if (!(shapeAisCollection & shapeBisCollection))
        {
            HK_MONITOR_TIMER("StqueryTree");
            aabbsFirst = hkAllocateStack<hk1AxisSweep::AabbInt>(4100, "aabbsFirst");
            unsigned int * hitList = hkAllocateStack<unsigned int>(4096, HK_NULL);
            hkpShapeContainer const * firstContainer;
            if (bIsFirst)
            {
#line 404
                HK_ASSERT2(0xadb9a762, !shapeBisCollection, "Trying to perform Aabb query on a non-bvtree shape.");
                hkTransform bTa;
                bTa.setInverse(input.m_aTb);
                numFirst = hkBvTreeAgent3::calcAabbAndQueryTree(*input.m_bodyA, *input.m_bodyB, bTa, input.m_linearTimInfo, *input.m_input, HK_NULL, hitList, 4096);
                firstCdBody = input.m_bodyB;
                firstContainer = shapeContainerB;
                secondCdBody = input.m_bodyA;
                secondContainer = shapeContainerA;
            }
            else
            {
#line 415
                HK_ASSERT2(0xadb9a762, !shapeAisCollection, "Trying to perform Aabb query on a non-bvtree shape.");
                hkVector4 negLinearTimInfo;
                negLinearTimInfo.setNeg3(input.m_linearTimInfo);
                numFirst = hkBvTreeAgent3::calcAabbAndQueryTree(*input.m_bodyB, *input.m_bodyA, input.m_aTb, negLinearTimInfo, *input.m_input, HK_NULL, hitList, 4096);
                firstCdBody = input.m_bodyA;
                firstContainer = shapeContainerA;
                secondCdBody = input.m_bodyB;
                secondContainer = shapeContainerB;
            }
            HK_MONITOR_TIMER("StConvertHitlist");
            hkCollectionBvTreeAgent3_calcAabbs(input, firstContainer, firstCdBody, hitList, numFirst, aabbsFirst);
            hkDeallocateStack(hitList);
            hkShrinkAllocatedStack(aabbsFirst, numFirst + 4);
            HK_MONITOR_TIMER("StSortHitList");
            hkAlgorithm::quickSort(aabbsFirst, numFirst);
        }
        else
        {
            numFirst = shapeContainerA->getNumChildShapes();
            {
                hkpCdBody const * body = input.m_bodyA.val();
                if (!body->getParent() && static_cast<hkpCollidable const *>(body)->m_boundingVolumeData.hasAllocations() && static_cast<hkpCollidable const *>(body)->m_boundingVolumeData.isValid())
                {
                    numFirst = hkMath::max2(numFirst, static_cast<int>(static_cast<hkpCollidable const *>(body)->m_boundingVolumeData.m_numChildShapeAabbs));
                }
            }
            int maxNumFirst = numFirst;
            int allocFirst = maxNumFirst + 4;
            aabbsFirst = hkAllocateStack<hk1AxisSweep::AabbInt>(allocFirst, "aabbsFirst");
            numFirst = hkCollectionBvTreeAgent3_extractCachedAabbsOrRecalculate(
                input.m_bodyA, input.m_bodyBInWorld, shapeContainerA, *input.m_input.val(), aabbsFirst, numFirst, allocFirst * sizeof(hk1AxisSweep::AabbInt));
            firstCdBody = input.m_bodyA;
            secondCdBody = input.m_bodyB;
            secondContainer = shapeContainerB;
        }

        if (numFirst != 0)
        {
            numSecond = secondContainer->getNumChildShapes();
            {
                hkpCdBody const * body = secondCdBody;
                if (!body->getParent() && static_cast<hkpCollidable const *>(body)->m_boundingVolumeData.hasAllocations() && static_cast<hkpCollidable const *>(body)->m_boundingVolumeData.isValid())
                {
                    numSecond = hkMath::max2(numSecond, static_cast<int>(static_cast<hkpCollidable const *>(body)->m_boundingVolumeData.m_numChildShapeAabbs));
                }
            }
            int maxNumSecond = numSecond;
            int numAllocSecond = maxNumSecond + 4;
            aabbsSecond = hkAllocateStack<hk1AxisSweep::AabbInt>(numAllocSecond, "aabbsSecond");
            if (!((firstCdBody == input.m_bodyA) || (input.m_bodyBInWorld == HK_NULL)))
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << "(firstCdBody == input.m_bodyA) || (input.m_overrideBodyA == HK_NULL)" << "\n";
                ostr << "When called from the hkpCollectionAgent3::process(), this function can only handle list vs list shapes (no bvTrees).";
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xad634323, buf, __FILE_HAVOK__, 504))
                {
                    __debugbreak();
                }
            }
            numSecond = hkCollectionBvTreeAgent3_extractCachedAabbsOrRecalculate(
                secondCdBody, HK_NULL, secondContainer, *input.m_input.val(), aabbsSecond, numSecond, numAllocSecond * sizeof(hk1AxisSweep::AabbInt));
        }
        else
        {
            numSecond = 0;
            aabbsSecond = hkAllocateStack<hk1AxisSweep::AabbInt>(4, "aabbsSecond");
        }

        for (int i = numFirst; i < numFirst + 4; ++i)
        {
            aabbsFirst[i].m_min[0] = 0xffffffff;
        }
        for (int i = numSecond; i < numSecond + 4; ++i)
        {
            aabbsSecond[i].m_min[0] = 0xffffffff;
        }

        {
            HK_MONITOR_TIMER("St1-Axis");
            hkPadSpu<int> numSkipped(0);
            if (firstCdBody == input.m_bodyA)
            {
                numShapeKeyPairs = hk1AxisSweep::collide(aabbsFirst, numFirst, aabbsSecond, numSecond, reinterpret_cast<hkKeyPair *>(shapeKeyPairs), 4095, numSkipped);
            }
            else
            {
                numShapeKeyPairs = hk1AxisSweep::collide(aabbsSecond, numSecond, aabbsFirst, numFirst, reinterpret_cast<hkKeyPair *>(shapeKeyPairs), 4095, numSkipped);
            }
            hkDeallocateStack(aabbsSecond);
            hkDeallocateStack(aabbsFirst);

            HK_MONITOR_TIMER("StSortHits");
            {
                hkMonitorStream & stream = hkMonitorStream::getInstance();
                if (stream.memoryAvailable())
                {
                    hkMonitorStream::AddValueCommand * command = reinterpret_cast<hkMonitorStream::AddValueCommand *>(stream.getEnd());
                    command->m_commandAndMonitor = "MiNumHits";
                    command->m_value = static_cast<float>(numShapeKeyPairs);
                    stream.setEnd(reinterpret_cast<char *>(command + 1));
                }
            }

            hkAlgorithm::quickSort(shapeKeyPairs, numShapeKeyPairs);
#line 545
            HK_ASSERT2(0xad9755bc, numShapeKeyPairs < HK_MAX_NUM_HITS_PER_AABB_QUERY, "Num hkShapeKeyPairs exceeded");

            hkShapeKeyPair * endPair = &shapeKeyPairs[numShapeKeyPairs];
            endPair->m_keyA = HK_INVALID_SHAPE_KEY;
            endPair->m_keyB = HK_INVALID_SHAPE_KEY;

            shrinkCount = numShapeKeyPairs + 1;
            if (shrinkCount < 4096)
            {
                hkShrinkAllocatedStack(shapeKeyPairs, shrinkCount);
            }
        }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    HK_MONITOR_TIMER("StNarrow");
    if (input.m_bodyBInWorld == HK_NULL)
    {
        hkAgentNmMachine_Process(agent, input, shapeContainerA, shapeContainerB, shapeKeyPairs, output);
    }
    else
    {
        unsigned int * keyList = hkAllocateStack<unsigned int>(numShapeKeyPairs + 1, "ShapeKeyPairs");
        hkShapeKeyPair const * p = shapeKeyPairs;
        for (int i = 0; i <= numShapeKeyPairs; ++i)
        {
            keyList[i] = p[i].m_keyB;
        }
        hkpAgent3ProcessInput newInput(input);
        newInput.m_bodyA = input.m_bodyBInWorld;
        newInput.m_bodyBInWorld = HK_NULL;
        hkAgent1nMachine_Process(agent, newInput, shapeContainerB, keyList, output);
        hkDeallocateStack(keyList);
    }

    hkDeallocateStack(shapeKeyPairs);
    HK_MONITOR_TIMER("lt");
    return hkAddByteOffset(agentData, 16);
}

void hkpCollectionCollectionAgent3::updateFilter(hkpAgentEntry *, void * agentData, hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr, hkpConstraintOwner & constraintOwner)
{
    hkpAgent1nMachine_VisitorInput filterInput;
    {
        hkpShapeCollection const * shapeA = static_cast<hkpShapeCollection const *>(bodyA.getShape());
        {
            hkpShapeCollection const * shapeB = static_cast<hkpShapeCollection const *>(bodyB.getShape());
            filterInput.m_bodyA = &bodyA;
            filterInput.m_bodyB = &bodyB;
            filterInput.m_input = &input;
            filterInput.m_contactMgr = mgr;
            filterInput.m_constraintOwner = &constraintOwner;
            filterInput.m_containerA = shapeA->getContainer();
            filterInput.m_containerB = shapeB->getContainer();
            hkpAgent1nTrack * track = static_cast<hkpAgent1nTrack *>(agentData);
            hkAgentNmMachine_UpdateShapeCollectionFilter(track, filterInput);
        }
    }
}

void hkpCollectionCollectionAgent3::calcStatistics(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input, hkStatisticsCollector * collector)
{
    collector->pushDir("hkpCollectionCollectionAgent3");
    hkpAgent1nTrack * track = static_cast<hkpAgent1nTrack *>(agentData);
    hkpAgentMachineUtil::calc1nStatistics(*track, input, collector);
    collector->popDir();
}

void hkpCollectionCollectionAgent3::invalidateTim(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input)
{
    hkpAgent1nTrack * track = static_cast<hkpAgent1nTrack *>(agentData);
    hkAgent1nMachine_InvalidateTim(track, input);
}

void hkpCollectionCollectionAgent3::warpTime(hkpAgentEntry *, void * agentData, float oldTime, float newTime, hkpCollisionInput const & input)
{
    hkpAgent1nTrack * track = static_cast<hkpAgent1nTrack *>(agentData);
    hkAgent1nMachine_WarpTime(track, oldTime, newTime, input);
}
