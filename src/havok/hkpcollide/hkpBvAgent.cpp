#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkpcollide/hkpBvAgent.h"
#include "havok/hkpcollide/hkpBvShapeClass.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpFlagCdBodyPairCollector.h"
#include "havok/hkpcollide/hkpSimpleClosestContactCollector.h"
#include "havok/hkbase/hkMonitorStream.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\MiscAgent\\Bv\\hkpBvAgent.cpp"

hkpBvAgent::hkpBvAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
    : hkpCollisionAgent(mgr)
{
    hkpBvShape const * bv = static_cast<hkpBvShape const *>(bodyA.getShape());
    hkpCdBody bvBody(&bodyA);
    bvBody.setShape(bv->getBoundingVolumeShape(), HK_INVALID_SHAPE_KEY);
    m_bvAgent = input.m_dispatcher->getNewCollisionAgent(bvBody, bodyB, input, mgr);
    m_childAgent = HK_NULL;
}

hkpBvAgent::~hkpBvAgent()
{
}

void hkpBvAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpBvAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createShapeBvAgent;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_ALL, HK_SHAPE_BV);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createBvShapeAgent;
        funcs.m_getPenetrationsFunc = hkpBvAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpBvAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpBvAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_BV, HK_SHAPE_ALL);
    }
}

hkpCollisionAgent * hkpBvAgent::createBvShapeAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpBvAgent(bodyA, bodyB, input, mgr);
    return agent;
}

hkpCollisionAgent * hkpBvAgent::createShapeBvAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgent<hkpBvAgent>(bodyA, bodyB, input, mgr);
    return agent;
}

void hkpBvAgent::cleanup(hkpConstraintOwner & owner)
{
    m_bvAgent->cleanup(owner);
    if (m_childAgent)
    {
        m_childAgent->cleanup(owner);
        m_childAgent = HK_NULL;
    }
    delete this;
}

void hkpBvAgent::invalidateTim(hkpCollisionInput const & input)
{
    m_bvAgent->invalidateTim(input);
    if (m_childAgent)
    {
        m_childAgent->invalidateTim(input);
    }
}

void hkpBvAgent::warpTime(float oldTime, float newTime, hkpCollisionInput const & input)
{
    m_bvAgent->warpTime(oldTime, newTime, input);
    if (m_childAgent)
    {
        m_childAgent->warpTime(oldTime, newTime, input);
    }
}

void hkpBvAgent::removePoint(unsigned short id)
{
    if (m_childAgent)
    {
        m_childAgent->removePoint(id);
    }
}

void hkpBvAgent::commitPotential(unsigned short id)
{
    if (m_childAgent)
    {
        m_childAgent->commitPotential(id);
    }
}

void hkpBvAgent::createZombie(unsigned short id)
{
    if (m_childAgent)
    {
        m_childAgent->createZombie(id);
    }
}

void hkpBvAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 136
    HK_ASSERT2(0x325d7b4b, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    HK_MONITOR_TIMER_LIST("LthkpBvAgent", "StcheckBvShape");
    hkpBvShape const * shapeA = static_cast<hkpBvShape const *>(bodyA.getShape());
    hkpCdBody bvBody(&bodyA);
    bvBody.setShape(shapeA->getBoundingVolumeShape(), HK_INVALID_SHAPE_KEY);
    hkpFlagCdBodyPairCollector bvCollector;
    m_bvAgent->getPenetrations(bvBody, bodyB, input, bvCollector);
    if (bvCollector.hasHit())
    {
        HK_MONITOR_TIMER("Stchild");
        bvBody.setShape(shapeA->getChildShape(), 0);
        if (!m_childAgent)
        {
            m_childAgent = input.m_dispatcher->getNewCollisionAgent(bvBody, bodyB, input, m_contactMgr);
        }
        m_childAgent->processCollision(bvBody, bodyB, input, output);
    }
    else if (m_childAgent)
    {
        m_childAgent->cleanup(*output.m_constraintOwner);
        m_childAgent = HK_NULL;
    }
    HK_MONITOR_TIMER("lt");
}

void hkpBvAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER_LIST("LthkpBvAgent", "StcheckBvShape");
    {
        hkpBvShape const * bv = static_cast<hkpBvShape const *>(bodyA.getShape());
        hkpCdBody bvBody(&bodyA);
        bvBody.setShape(bv->getBoundingVolumeShape(), HK_INVALID_SHAPE_KEY);
        {
            hkpFlagCdBodyPairCollector bvTest;
            m_bvAgent->getPenetrations(bvBody, bodyB, input, bvTest);
            if (bvTest.hasHit())
            {
                HK_MONITOR_TIMER("Stchild");
                bvBody.setShape(bv->getChildShape(), 0);
                if (!m_childAgent)
                {
                    m_childAgent = input.m_dispatcher->getNewCollisionAgent(bvBody, bodyB, input, m_contactMgr);
                }
                m_childAgent->getPenetrations(bvBody, bodyB, input, collector);
            }
        }
    }
    HK_MONITOR_TIMER("lt");
}

void hkpBvAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER_LIST("LthkpBvAgent", "StcheckBvShape");
    {
        hkpBvShape const * shapeAPtr = static_cast<hkpBvShape const *>(bodyA.getShape());
        hkpCdBody bvBody(&bodyA);
        bvBody.setShape(shapeAPtr->getBoundingVolumeShape(), HK_INVALID_SHAPE_KEY);
        hkpShapeType typeA = bvBody.getShape()->getType();
        hkpShapeType typeB = bodyB.getShape()->getType();
        hkpCollisionDispatcher::GetPenetrationsFunc testFunc = input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB);
        hkpFlagCdBodyPairCollector bvTest;
        testFunc(bvBody, bodyB, input, bvTest);
        if (bvTest.hasHit())
        {
            HK_MONITOR_TIMER("Stchild");
            bvBody.setShape(shapeAPtr->getChildShape(), 0);
            typeA = bvBody.getShape()->getType();
            hkpCollisionDispatcher::GetPenetrationsFunc childFunc = input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB);
            childFunc(bvBody, bodyB, input, collector);
        }
    }
    HK_MONITOR_TIMER("lt");
}

void hkpBvAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER_LIST("LthkpBvAgent", "StcheckBvShape");
    {
        hkpBvShape const * bv = static_cast<hkpBvShape const *>(bodyA.getShape());
        hkpCdBody bvBody(&bodyA);
        bvBody.setShape(bv->getBoundingVolumeShape(), HK_INVALID_SHAPE_KEY);
        {
            hkpFlagCdBodyPairCollector bvTest;
            m_bvAgent->getPenetrations(bvBody, bodyB, input, bvTest);
            if (bvTest.hasHit())
            {
                HK_MONITOR_TIMER("Stchild");
                bvBody.setShape(bv->getChildShape(), 0);
                if (!m_childAgent)
                {
                    m_childAgent = input.m_dispatcher->getNewCollisionAgent(bvBody, bodyB, input, m_contactMgr);
                }
                m_childAgent->getClosestPoints(bvBody, bodyB, input, collector);
            }
        }
    }
    HK_MONITOR_TIMER("lt");
}

void hkpBvAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER_LIST("LthkpBvAgent", "StcheckBvShape");
    {
        hkpBvShape const * shapeAPtr = static_cast<hkpBvShape const *>(bodyA.getShape());
        hkpCdBody bvBody(&bodyA);
        bvBody.setShape(shapeAPtr->getBoundingVolumeShape(), HK_INVALID_SHAPE_KEY);
        hkpShapeType typeA = bvBody.getShape()->getType();
        hkpShapeType typeB = bodyB.getShape()->getType();
        hkpCollisionDispatcher::GetPenetrationsFunc testFunc = input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB);
        hkpFlagCdBodyPairCollector bvTest;
        testFunc(bvBody, bodyB, input, bvTest);
        if (bvTest.hasHit())
        {
            HK_MONITOR_TIMER("Stchild");
            bvBody.setShape(shapeAPtr->getChildShape(), 0);
            typeA = bvBody.getShape()->getType();
            hkpCollisionDispatcher::GetClosestPointsFunc childFunc = input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB);
            childFunc(bvBody, bodyB, input, collector);
            if (typeA == HK_SHAPE_PHANTOM_CALLBACK)
            {
                collector.add_phantom_callback_shape(bvBody);
            }
        }
    }
    HK_MONITOR_TIMER("lt");
}

void hkpBvAgent::linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    HK_MONITOR_TIMER_LIST("LthkpBvAgent", "StcheckBvShape");
    hkpBvShape const * shapeA = static_cast<hkpBvShape const *>(bodyA.getShape());
    hkpCdBody bvBody(&bodyA);
    bvBody.setShape(shapeA->getBoundingVolumeShape(), HK_INVALID_SHAPE_KEY);
    hkpSimpleClosestContactCollector bvCollector;
    m_bvAgent->linearCast(bvBody, bodyB, input, bvCollector, &bvCollector);
    if (bvCollector.hasHit())
    {
        HK_MONITOR_TIMER("Stchild");
        bvBody.setShape(shapeA->getChildShape(), 0);
        if (!m_childAgent)
        {
            m_childAgent = input.m_dispatcher->getNewCollisionAgent(bvBody, bodyB, input, m_contactMgr);
        }
        m_childAgent->linearCast(bvBody, bodyB, input, collector, startCollector);
    }
    HK_MONITOR_TIMER("lt");
}

void hkpBvAgent::staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    HK_MONITOR_TIMER_LIST("LthkpBvAgent", "StcheckBvShape");
    {
        hkpBvShape const * shapeAPtr = static_cast<hkpBvShape const *>(bodyA.getShape());
        hkpCdBody bvBody(&bodyA);
        bvBody.setShape(shapeAPtr->getBoundingVolumeShape(), HK_INVALID_SHAPE_KEY);
        hkpShapeType typeA = bvBody.getShape()->getType();
        hkpShapeType typeB = bodyB.getShape()->getType();
        hkpCollisionDispatcher::LinearCastFunc cast = input.m_dispatcher->getLinearCastFunc(typeA, typeB);
        hkpSimpleClosestContactCollector bvTest;
        cast(bvBody, bodyB, input, bvTest, &bvTest);
        if (bvTest.hasHit())
        {
            HK_MONITOR_TIMER("Stchild");
            bvBody.setShape(shapeAPtr->getChildShape(), 0);
            typeA = bvBody.getShape()->getType();
            hkpCollisionDispatcher::LinearCastFunc childFunc = input.m_dispatcher->getLinearCastFunc(typeA, typeB);
            childFunc(bvBody, bodyB, input, collector, startCollector);
        }
    }
    HK_MONITOR_TIMER("lt");
}

void hkpBvAgent::updateShapeCollectionFilter(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & owner)
{
    hkpBvShape const * bv = static_cast<hkpBvShape const *>(bodyA.getShape());
    hkpCdBody bvBody(&bodyA);
    bvBody.setShape(bv->getBoundingVolumeShape(), HK_INVALID_SHAPE_KEY);
    m_bvAgent->updateShapeCollectionFilter(bvBody, bodyB, input, owner);
    if (m_childAgent)
    {
        bvBody.setShape(bv->getChildShape(), 0);
        m_childAgent->updateShapeCollectionFilter(bvBody, bodyB, input, owner);
    }
}

template<typename T>
hkPadSpu<T>::operator T() const
{
    return val();
}

template<class Agent>
void hkpSymmetricAgentLinearCast<Agent>::staticGetPenetrations(
    const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpCollisionInput & input,
    hkpCdBodyPairCollector & collector)
{
    hkpSymmetricAgentFlipBodyCollector flipped(collector);
    Agent::staticGetPenetrations(bodyB, bodyA, input, flipped);
}

template<class Agent>
void hkpSymmetricAgentLinearCast<Agent>::staticGetClosestPoints(
    const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpCollisionInput & input,
    hkpCdPointCollector & collector)
{
    hkpSymmetricAgentFlipCollector flipped(collector);
    Agent::staticGetClosestPoints(bodyB, bodyA, input, flipped);
}

template<class Agent>
void hkpSymmetricAgentLinearCast<Agent>::staticLinearCast(
    const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpLinearCastCollisionInput & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkpLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkpSymmetricAgentFlipCastCollector flipped(input.m_path, collector);
    if (startCollector)
    {
        hkpSymmetricAgentFlipCastCollector flippedStart(input.m_path, *startCollector);
        Agent::staticLinearCast(bodyB, bodyA, flippedInput, flipped, &flippedStart);
    }
    else
    {
        Agent::staticLinearCast(bodyB, bodyA, flippedInput, flipped, HK_NULL);
    }
}
