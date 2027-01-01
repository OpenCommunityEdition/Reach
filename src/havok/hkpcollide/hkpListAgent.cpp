#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkpcollide/hkpListAgent.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpShapeCollectionAgent.h"
#include "havok/hkpcollide/hkpAgentMachineUtil.h"
#include "havok/hkpcollide/hkpListShapeClass.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkStatisticsCollector.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\CompoundAgent\\List\\hkpListAgent.cpp"

void hkpListAgent::initAgentFunc(hkpCollisionDispatcher::AgentFuncs & funcs)
{
    funcs.m_createFunc = createListAAgent;
    funcs.m_getPenetrationsFunc = hkpShapeCollectionAgent::staticGetPenetrations;
    funcs.m_getClosestPointFunc = hkpShapeCollectionAgent::staticGetClosestPoints;
    funcs.m_linearCastFunc = hkpShapeCollectionAgent::staticLinearCast;
    funcs.m_isFlipped = true;
    funcs.m_isPredictive = true;
}

void hkpListAgent::initAgentFuncInverse(hkpCollisionDispatcher::AgentFuncs & funcs)
{
    funcs.m_createFunc = createListBAgent;
    funcs.m_getPenetrationsFunc = hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent>::staticGetPenetrations;
    funcs.m_getClosestPointFunc = hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent>::staticGetClosestPoints;
    funcs.m_linearCastFunc = hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent>::staticLinearCast;
    funcs.m_isFlipped = false;
    funcs.m_isPredictive = true;
}

void hkpListAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    {
        __declspec(align(16)) hkpCollisionDispatcher::AgentFuncs funcs;
        initAgentFunc(funcs);
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_LIST, HK_SHAPE_ALL);
    }
    {
        __declspec(align(16)) hkpCollisionDispatcher::AgentFuncs funcs;
        initAgentFuncInverse(funcs);
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_ALL, HK_SHAPE_LIST);
    }
}

hkpCollisionAgent * hkpListAgent::createListAAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgent<hkpListAgent>(bodyA, bodyB, input, mgr);
    return agent;
}

hkpCollisionAgent * hkpListAgent::createListBAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpListAgent(bodyA, bodyB, input, mgr);
    return agent;
}

hkpListAgent::hkpListAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const & input, hkpContactMgr * mgr)
    : hkpCollisionAgent(mgr)
{
    m_dispatcher = input.m_dispatcher;
    hkAgent1nMachine_Create(&m_track);
}

void hkpListAgent::cleanup(hkpConstraintOwner & owner)
{
    hkAgent1nMachine_Destroy(&m_track, m_dispatcher, m_contactMgr, owner);
    delete this;
}

void hkpListAgent::invalidateTim(hkpCollisionInput const & input)
{
    hkAgent1nMachine_InvalidateTim(&m_track, input);
}

void hkpListAgent::warpTime(float oldTime, float newTime, hkpCollisionInput const & input)
{
    hkAgent1nMachine_WarpTime(&m_track, oldTime, newTime, input);
}

void hkpListAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 143
    HK_ASSERT2(0x158d6356, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    hkpListShape const * shape = static_cast<hkpListShape const *>(bodyB.getShape());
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

    int numChildren = shape->m_childInfo.getSize();
    hkLocalBuffer<hkpShapeKey> enabledKeys(numChildren + 1, HK_NULL);
    {
        int numKeys = 0;
        for (int i = 0; i < numChildren; ++i)
        {
            if (shape->isChildEnabled(i))
            {
                enabledKeys[numKeys++] = i;
            }
        }
        enabledKeys[numKeys] = HK_INVALID_SHAPE_KEY;
    }
    hkAgent1nMachine_Process(&m_track, agentInput, shape, enabledKeys.begin(), output);
}

void hkpListAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent>::staticGetPenetrations(bodyA, bodyB, input, collector);
}

void hkpListAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    staticGetPenetrations(bodyA, bodyB, input, collector);
}

void hkpListAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent>::staticGetClosestPoints(bodyA, bodyB, input, collector);
}

void hkpListAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    staticGetClosestPoints(bodyA, bodyB, input, collector);
}

void hkpListAgent::staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent>::staticLinearCast(bodyA, bodyB, input, collector, startCollector);
}

void hkpListAgent::linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    staticLinearCast(bodyA, bodyB, input, collector, startCollector);
}

void hkpListAgent::updateShapeCollectionFilter(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & owner)
{
    hkpAgent1nMachine_VisitorInput filterInput;
    filterInput.m_bodyA = &bodyA;
    filterInput.m_bodyB = &bodyB;
    filterInput.m_input = &input;
    filterInput.m_contactMgr = m_contactMgr;
    filterInput.m_constraintOwner = &owner;
    filterInput.m_containerB = bodyB.getShape()->getContainer();
    hkAgent1nMachine_UpdateShapeCollectionFilter(&m_track, filterInput);
}

void hkpListAgent::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    hkpCollisionInput const * input = static_cast<hkpCollisionInput const *>(collector->m_currentObject);
    hkpAgentMachineUtil::calc1nStatistics(m_track, *input, collector);
}
