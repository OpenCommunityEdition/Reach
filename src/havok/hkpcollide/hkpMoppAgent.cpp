#define HK_DISABLE_MATH_CONSTRUCTORS

/* ---------- headers */

#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpMoppAgent.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpMoppBvTreeShape.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpinternal/hkpMoppAabbCastVirtualMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkError.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\CompoundAgent\\BvTree\\hkpMoppAgent.cpp"

/* ---------- public code */

hkpMoppAgent::hkpMoppAgent(hkpContactMgr * manager)
    : hkpBvTreeAgent(manager)
{
}

void hkpMoppAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpMoppAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs f;
        f.m_createFunc = createBvTreeShapeAgent;
        f.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        f.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        f.m_linearCastFunc = FlippedAgent::staticLinearCast;
        f.m_isFlipped = true;
        f.m_isPredictive = false;
        dispatcher->registerCollisionAgent(f, HK_SHAPE_MOPP, HK_SHAPE_ALL);
    }
    {
        hkpCollisionDispatcher::AgentFuncs f;
        f.m_createFunc = createShapeBvAgent;
        f.m_getPenetrationsFunc = hkpBvTreeAgent::staticGetPenetrations;
        f.m_getClosestPointFunc = hkpBvTreeAgent::staticGetClosestPoints;
        f.m_linearCastFunc = hkpMoppAgent::staticLinearCast;
        f.m_isFlipped = false;
        f.m_isPredictive = false;
        dispatcher->registerCollisionAgent(f, HK_SHAPE_ALL, HK_SHAPE_MOPP);
    }
    {
        hkpCollisionDispatcher::AgentFuncs f;
        f.m_createFunc = hkpMoppAgent::createBvBvAgent;
        f.m_getPenetrationsFunc = hkpBvTreeAgent::staticGetPenetrations;
        f.m_getClosestPointFunc = hkpBvTreeAgent::staticGetClosestPoints;
        f.m_linearCastFunc = hkpMoppAgent::staticLinearCast;
        f.m_isFlipped = false;
        f.m_isPredictive = true;
        dispatcher->registerCollisionAgent(f, HK_SHAPE_MOPP, HK_SHAPE_MOPP);
    }
}

hkpCollisionAgent * hkpMoppAgent::createBvBvAgent(const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpCollisionInput & input, hkpContactMgr * mgr)
{
    const hkpMoppBvTreeShape * bvA = static_cast<const hkpMoppBvTreeShape *>(bodyA.getShape());
    const hkpMoppBvTreeShape * bvB = static_cast<const hkpMoppBvTreeShape *>(bodyB.getShape());
#line 80
    HK_ASSERT2(0xec6c2e4d, bvA->getMoppCode() && bvB->getMoppCode(), "No Mopp Code in a MoppBvTreeShape.");
    int sizeA = bvA->getMoppCode()->m_data.getSize();
    int sizeB = bvB->getMoppCode()->m_data.getSize();
    if (sizeA < sizeB)
    {
        hkpMoppAgent * agent = new hkpMoppAgent(mgr);
        return agent;
    }
    else
    {
        hkpSymmetricAgent<hkpMoppAgent> * agent = new hkpSymmetricAgent<hkpMoppAgent>(mgr);
        return agent;
    }
}

void hkpMoppAgent::staticLinearCast(const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpLinearCastCollisionInput & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    HK_MONITOR_TIMER("TtMopp");

    hkAabb aabb;
    {
        hkTransform bTa;
        const hkTransform & bTw = bodyB.getTransform();
        const hkTransform & aTw = bodyA.getTransform();
        bTa.setMulInverseMul(bTw, aTw);
        bodyA.getShape()->getAabb(bTa, input.m_tolerance, aabb);
    }

    hkVector4 pathB;
    pathB.setRotatedInverseDir(bodyB.getTransform().getRotation(), input.m_path);

    hkpMoppAabbCastVirtualMachine::hkpAabbCastInput castInput;
    castInput.m_bodyA = &bodyA;
    castInput.m_bodyB = &bodyB;
    castInput.m_from.setInterpolate4(aabb.m_min, aabb.m_max, 0.5f);
    castInput.m_to.setAdd4(castInput.m_from, pathB);
    castInput.m_halfExtents.setSub4(aabb.m_max, aabb.m_min);
    castInput.m_halfExtents.mul4(0.5f);
    hkVector4 tolerance;
    tolerance.setAll3(input.getTolerance());
    castInput.m_halfExtents.add4(tolerance);
    castInput.m_collisionInput = &input;

    hkpMoppAabbCastVirtualMachine machine;
    machine.aabbCast(castInput, collector, startCollector);

    HK_MONITOR_TIMER("Et");
}
