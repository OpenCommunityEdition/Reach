#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpcollide/hkpBvTreeStreamAgent.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpBvTreeAgent.h"
#include "havok/hkpcollide/hkpShapeCollectionAgent.h"
#include "havok/hkpcollide/hkpConvexListFilterClass.h"
#include "havok/hkpcollide/hkpAgentMachineUtil.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkAlgorithm.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\CompoundAgent\\BvTreeStream\\hkpBvTreeStreamAgent.cpp"

hkpBvTreeStreamAgent::hkpBvTreeStreamAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const & input, hkpContactMgr * mgr)
    : hkpCollisionAgent(mgr)
{
    m_dispatcher = input.m_dispatcher;
    m_cachedAabb.m_min.setZero4();
    m_cachedAabb.m_max.setZero4();
    hkAgent1nMachine_Create(&m_track);
}

hkpBvTreeStreamAgent::~hkpBvTreeStreamAgent()
{
}

hkpAgent1nTrack::~hkpAgent1nTrack()
{
}

template<typename T>
T hkPadSpu<T>::operator->() const
{
    return m_value;
}

void hkpBvTreeStreamAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpBvTreeAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createBvTreeShapeAgent;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_BV_TREE, HK_SHAPE_CONVEX);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createShapeBvAgent;
        funcs.m_getPenetrationsFunc = hkpBvTreeAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpBvTreeAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpBvTreeAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_CONVEX, HK_SHAPE_BV_TREE);
    }
}

void hkpBvTreeStreamAgent::registerConvexListAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpBvTreeAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = dispatchBvTreeConvexList;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_BV_TREE, HK_SHAPE_CONVEX_LIST);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = dispatchConvexListBvTree;
        funcs.m_getPenetrationsFunc = hkpBvTreeAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpBvTreeAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpBvTreeAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_CONVEX_LIST, HK_SHAPE_BV_TREE);
    }
}

void hkpBvTreeStreamAgent::registerMultiRayAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpBvTreeAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createBvTreeShapeAgent;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_BV_TREE, HK_SHAPE_MULTI_RAY);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createShapeBvAgent;
        funcs.m_getPenetrationsFunc = hkpBvTreeAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpBvTreeAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpBvTreeAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_MULTI_RAY, HK_SHAPE_BV_TREE);
    }
}

hkpCollisionAgent * hkpBvTreeStreamAgent::dispatchBvTreeConvexList(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent;
    if (mgr)
    {
        hkpConvexListFilter::ConvexListCollisionType type = input.m_convexListFilter->getConvexListCollisionType(bodyB, bodyA, input);
        switch (type)
        {
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_NORMAL:
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_CONVEX:
            agent = new hkpSymmetricAgent<hkpBvTreeStreamAgent>(bodyA, bodyB, input, mgr);
            break;
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_LIST:
            agent = new hkpSymmetricAgent<hkpShapeCollectionAgent>(bodyA, bodyB, input, mgr);
            break;
        default:
            agent = HK_NULL;
#line 154
            HK_ASSERT2(0xeaf09646, 0, "Unknown ConvexListCollisionType returned");
        }
    }
    else
    {
        agent = new hkpSymmetricAgent<hkpBvTreeStreamAgent>(bodyA, bodyB, input, mgr);
    }
    return agent;
}

hkpCollisionAgent * hkpBvTreeStreamAgent::dispatchConvexListBvTree(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent;
    if (mgr)
    {
        hkpConvexListFilter::ConvexListCollisionType type = input.m_convexListFilter->getConvexListCollisionType(bodyA, bodyB, input);
        switch (type)
        {
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_NORMAL:
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_CONVEX:
            agent = new hkpBvTreeStreamAgent(bodyA, bodyB, input, mgr);
            break;
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_LIST:
            agent = new hkpShapeCollectionAgent(bodyA, bodyB, input, mgr);
            break;
        default:
            agent = HK_NULL;
#line 193
            HK_ASSERT2(0xeaf09646, 0, "Unknown ConvexListCollisionType returned");
        }
    }
    else
    {
        agent = new hkpSymmetricAgent<hkpBvTreeStreamAgent>(bodyA, bodyB, input, mgr);
    }
    return agent;
}

hkpCollisionAgent * hkpBvTreeStreamAgent::createShapeBvAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpBvTreeStreamAgent(bodyA, bodyB, input, mgr);
    return agent;
}

hkpCollisionAgent * hkpBvTreeStreamAgent::createBvTreeShapeAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgent<hkpBvTreeStreamAgent>(bodyA, bodyB, input, mgr);
    return agent;
}

void hkpBvTreeStreamAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    hkpBvTreeAgent::staticGetPenetrations(bodyA, bodyB, input, collector);
}

void hkpBvTreeStreamAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    hkpBvTreeAgent::staticGetClosestPoints(bodyA, bodyB, input, collector);
}

void hkpBvTreeStreamAgent::linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkpBvTreeAgent::staticLinearCast(bodyA, bodyB, input, collector, startCollector);
}

void hkpBvTreeStreamAgent::cleanup(hkpConstraintOwner & owner)
{
    hkAgent1nMachine_Destroy(&m_track, m_dispatcher, m_contactMgr, owner);
    delete this;
}

void hkpBvTreeStreamAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
    HK_MONITOR_TIMER_LIST("LtBvTree3", "StQueryTree");
    hkpAgent3ProcessInput agentInput;
    agentInput.m_bodyA = &bodyA;
    agentInput.m_bodyB = &bodyB;
    agentInput.m_contactMgr = m_contactMgr;
    agentInput.m_input = &input;
    {
        hkMotionState const * motionA = bodyA.getMotionState();
        hkMotionState const * motionB = bodyB.getMotionState();
        hkSweptTransformUtil::calcTimInfo(*motionA, *motionB, input.m_stepInfo.m_deltaTime, agentInput.m_linearTimInfo);
        agentInput.m_aTb.setMulInverseMul(motionA->getTransform(), motionB->getTransform());
    }

    hkInplaceArray<hkpShapeKey, 128> hitList;
    hitList.pushBackUnchecked(hkpShapeKey(HK_INVALID_SHAPE_KEY));
    hkResult queryResult;
    {
        hkTransform bTa;
        bTa.setInverse(agentInput.m_aTb);
        queryResult = hkpBvTreeAgent::calcAabbAndQueryTree(bodyA, bodyB, bTa, agentInput.m_linearTimInfo, input, &m_cachedAabb, hitList);
    }

    HK_MONITOR_TIMER("StNarrow");
    if (queryResult == HK_SUCCESS)
    {
        int bytes = (hitList.getSize() / 4 + 1 - m_track.m_sectors.getSize()) * sizeof(hkpAgent1nSector);
        if (!hkHasMemoryAvailable(3, bytes))
        {
            hkSetOutOfMemoryState(static_cast<hkMemoryAllocator::MemoryState>(1));
            HK_MONITOR_TIMER("lt");
            return;
        }
        hkAlgorithm::quickSort(hitList.begin(), hitList.getSize());
#line 329
        HK_ASSERT2(0xf0487345, hitList[ hitList.getSize()-1 ] == HK_INVALID_SHAPE_KEY, "Your result from queryAabb deleted the HK_INVALID_SHAPE_KEY entry");
        hkpShape const * bvTreeShape = bodyB.getShape();
        hkpShapeContainer const * shape = bvTreeShape->getContainer();
        hkAgent1nMachine_Process(&m_track, agentInput, shape, hitList.begin(), output);
    }
    else
    {
        hkpShape const * bvTreeShape = bodyB.getShape();
        hkpShapeContainer const * shape = bvTreeShape->getContainer();
        hkAgent1nMachine_Process(&m_track, agentInput, shape, HK_NULL, output);
    }
    HK_MONITOR_TIMER("lt");
}

void hkpBvTreeStreamAgent::updateShapeCollectionFilter(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & owner)
{
    m_cachedAabb.m_min.setZero4();
    m_cachedAabb.m_max.setZero4();
    hkpShape const * bvTreeShape = bodyB.getShape();
    hkpShapeContainer const * shape = bvTreeShape->getContainer();
    hkpAgent1nMachine_VisitorInput filterInput;
    filterInput.m_bodyA = &bodyA;
    filterInput.m_bodyB = &bodyB;
    filterInput.m_input = &input;
    filterInput.m_contactMgr = m_contactMgr;
    filterInput.m_constraintOwner = &owner;
    filterInput.m_containerB = shape;
    hkAgent1nMachine_UpdateShapeCollectionFilter(&m_track, filterInput);
}

void hkpBvTreeStreamAgent::invalidateTim(hkpCollisionInput const & input)
{
    hkAgent1nMachine_InvalidateTim(&m_track, input);
}

void hkpBvTreeStreamAgent::warpTime(float oldTime, float newTime, hkpCollisionInput const & input)
{
    hkAgent1nMachine_WarpTime(&m_track, oldTime, newTime, input);
}

void hkpBvTreeStreamAgent::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    collector->addArray("SectorPtrs", m_track.m_sectors);
    hkpCollisionInput const * input = static_cast<hkpCollisionInput const *>(collector->m_currentObject);
    hkpAgentMachineUtil::calc1nStatistics(m_track, *input, collector);
}
