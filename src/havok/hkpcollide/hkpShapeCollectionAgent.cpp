#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpcollide/hkpShapeCollectionAgent.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkbase/hkMonitorStream.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\CompoundAgent\\ShapeCollection\\hkpShapeCollectionAgent.cpp"

void hkpShapeCollectionAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createListBAgent;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_ALL, HK_SHAPE_COLLECTION);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createListAAgent;
        funcs.m_getPenetrationsFunc = hkpShapeCollectionAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpShapeCollectionAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpShapeCollectionAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_COLLECTION, HK_SHAPE_ALL);
    }
}

hkpCollisionAgent * hkpShapeCollectionAgent::createListAAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpShapeCollectionAgent(bodyA, bodyB, input, mgr);
    return agent;
}

hkpCollisionAgent * hkpShapeCollectionAgent::createListBAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgent<hkpShapeCollectionAgent>(bodyA, bodyB, input, mgr);
    return agent;
}

hkpShapeCollectionAgent::hkpShapeCollectionAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
    : hkpCollisionAgent(mgr)
{
    hkpCdBody newOperandA(&bodyA);
    hkpShapeContainer const * shapeContainer = bodyA.getShape()->getContainer();
#line 69
    HK_ASSERT2(0x75845342, shapeContainer != HK_NULL, "Shape collection agent called where bodyA is not a shape container");
    __declspec(align(16)) hkpShapeBuffer buffer;
    int numChildren = shapeContainer->getNumChildShapes();
    m_agentArray.reserve(numChildren);
    for (hkpShapeKey key = shapeContainer->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = shapeContainer->getNextKey(key))
    {
        newOperandA.setShape(shapeContainer->getChildShape(key, buffer), key);
        if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *shapeContainer, key))
        {
            KeyAgentPair * agent = m_agentArray.expandByUnchecked(1);
            agent->m_agent = input.m_dispatcher->getNewCollisionAgent(newOperandA, bodyB, input, mgr);
            agent->m_key = key;
        }
    }
}

void hkpShapeCollectionAgent::cleanup(hkpConstraintOwner & owner)
{
    for (int i = 0; i < m_agentArray.getSize(); ++i)
    {
        m_agentArray[i].m_agent->cleanup(owner);
    }
    delete this;
}

void hkpShapeCollectionAgent::invalidateTim(hkpCollisionInput const & input)
{
    for (int i = 0; i < m_agentArray.getSize(); ++i)
    {
        m_agentArray[i].m_agent->invalidateTim(input);
    }
}

void hkpShapeCollectionAgent::warpTime(float oldTime, float newTime, hkpCollisionInput const & input)
{
    for (int i = 0; i < m_agentArray.getSize(); ++i)
    {
        m_agentArray[i].m_agent->warpTime(oldTime, newTime, input);
    }
}

void hkpShapeCollectionAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 118
    HK_ASSERT2(0x1a969a32, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    if (bodyA.getShape()->getType() != HK_SHAPE_CONVEX_LIST && bodyA.getShape()->getContainer() &&
        bodyA.getShape()->getContainer()->getNumChildShapes() > 10)
    {
#line 121
        HK_WARN_ONCE(0x5607bb49, "hkpShapeCollection used without an hkpBvTreeShape, possible huge performance loss");
    }

    HK_MONITOR_TIMER("TtShapeCollection");
    hkpShapeContainer const * shapeContainer = bodyA.getShape()->getContainer();
#line 126
    HK_ASSERT2(0xefee9806, shapeContainer != HK_NULL, "hkpShapeCollectionAgent called on a shape which is not a shape container");
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpCdBody newOperandA(&bodyA);
    KeyAgentPair * shapeAgent = m_agentArray.begin();
    for (int i = m_agentArray.getSize() - 1; i >= 0; --i)
    {
        newOperandA.setShape(shapeContainer->getChildShape(shapeAgent->m_key, buffer), shapeAgent->m_key);
        shapeAgent->m_agent->processCollision(newOperandA, bodyB, input, output);
        ++shapeAgent;
    }
    HK_MONITOR_TIMER("Et");
}

void hkpShapeCollectionAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER("TtShapeCollection");
    hkpShapeContainer const * shapeContainer = bodyA.getShape()->getContainer();
#line 269
    HK_ASSERT2(0xefee9806, shapeContainer != HK_NULL, "hkpShapeCollectionAgent called on a shape which is not a shape container");
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpCdBody newOperandA(&bodyA);
    KeyAgentPair * shapeAgent = m_agentArray.begin();
    for (int i = m_agentArray.getSize() - 1; i >= 0; --i)
    {
        newOperandA.setShape(shapeContainer->getChildShape(shapeAgent->m_key, buffer), shapeAgent->m_key);
#line 280
        HK_ASSERT2(0x24bd34bf, newOperandA.getShape() != HK_NULL, "No shape exists for corresponding agent");
        shapeAgent->m_agent->getPenetrations(newOperandA, bodyB, input, collector);
        if (collector.getEarlyOut())
        {
            break;
        }
        ++shapeAgent;
    }
    HK_MONITOR_TIMER("Et");
}

void hkpShapeCollectionAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER("TtShapeCollection");
    hkpShapeContainer const * shapeContainer = bodyA.getShape()->getContainer();
#line 297
    HK_ASSERT2(0xefee9806, shapeContainer != HK_NULL, "hkpShapeCollectionAgent called on a shape which is not a shape container");
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpCdBody newOperandA(&bodyA);
    hkpShapeType typeB = bodyB.getShape()->getType();
    for (hkpShapeKey key = shapeContainer->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = shapeContainer->getNextKey(key))
    {
        if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *shapeContainer, key))
        {
            newOperandA.setShape(shapeContainer->getChildShape(key, buffer), key);
            hkpShapeType typeA = newOperandA.getShape()->getType();
            hkpCollisionDispatcher::GetPenetrationsFunc func = input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB);
            func(newOperandA, bodyB, input, collector);
            if (collector.getEarlyOut())
            {
                break;
            }
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpShapeCollectionAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtShapeCollection");
    hkpShapeContainer const * shapeContainer = bodyA.getShape()->getContainer();
#line 155
    HK_ASSERT2(0xefee9806, shapeContainer != HK_NULL, "hkpShapeCollectionAgent called on a shape which is not a shape container");
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpCdBody newOperandA(&bodyA);
    KeyAgentPair * shapeAgent = m_agentArray.begin();
    for (int i = m_agentArray.getSize() - 1; i >= 0; --i)
    {
        newOperandA.setShape(shapeContainer->getChildShape(shapeAgent->m_key, buffer), shapeAgent->m_key);
        shapeAgent->m_agent->getClosestPoints(newOperandA, bodyB, input, collector);
        ++shapeAgent;
    }
    HK_MONITOR_TIMER("Et");
}

void hkpShapeCollectionAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtShapeCollection");
    hkpShapeContainer const * shapeContainer = bodyA.getShape()->getContainer();
#line 181
    HK_ASSERT2(0xefee9806, shapeContainer != HK_NULL, "hkpShapeCollectionAgent called on a shape which is not a shape container");
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpCdBody newOperandA(&bodyA);
    hkpShapeType typeB = bodyB.getShape()->getType();
    for (hkpShapeKey key = shapeContainer->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = shapeContainer->getNextKey(key))
    {
        if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *shapeContainer, key))
        {
            newOperandA.setShape(shapeContainer->getChildShape(key, buffer), key);
            hkpShapeType typeA = newOperandA.getShape()->getType();
            hkpCollisionDispatcher::GetClosestPointsFunc getClosestPointsFunc = input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB);
            getClosestPointsFunc(newOperandA, bodyB, input, collector);
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpShapeCollectionAgent::linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    HK_MONITOR_TIMER("TtShapeCollection");
    hkpShapeContainer const * shapeContainer = bodyA.getShape()->getContainer();
#line 214
    HK_ASSERT2(0xefee9806, shapeContainer != HK_NULL, "hkpShapeCollectionAgent called on a shape which is not a shape container");
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpCdBody newOperandA(&bodyA);
    KeyAgentPair * shapeAgent = m_agentArray.begin();
    for (int i = m_agentArray.getSize() - 1; i >= 0; --i)
    {
        newOperandA.setShape(shapeContainer->getChildShape(shapeAgent->m_key, buffer), shapeAgent->m_key);
        shapeAgent->m_agent->linearCast(newOperandA, bodyB, input, collector, startCollector);
        ++shapeAgent;
    }
    HK_MONITOR_TIMER("Et");
}

void hkpShapeCollectionAgent::staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    HK_MONITOR_TIMER("TtShapeCollection");
    hkpShapeContainer const * shapeContainer = bodyA.getShape()->getContainer();
#line 239
    HK_ASSERT2(0xefee9806, shapeContainer != HK_NULL, "hkpShapeCollectionAgent called on a shape which is not a shape container");
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpCdBody newOperandA(&bodyA);
    hkpShapeType typeB = bodyB.getShape()->getType();
    for (hkpShapeKey key = shapeContainer->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = shapeContainer->getNextKey(key))
    {
        if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *shapeContainer, key))
        {
            newOperandA.setShape(shapeContainer->getChildShape(key, buffer), key);
            hkpShapeType typeA = newOperandA.getShape()->getType();
            hkpCollisionDispatcher::LinearCastFunc func = input.m_dispatcher->getLinearCastFunc(typeA, typeB);
            func(newOperandA, bodyB, input, collector, startCollector);
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpShapeCollectionAgent::updateShapeCollectionFilter(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & owner)
{
    hkpCdBody newOperandA(&bodyA);
    hkpShapeContainer const * shapeContainer = bodyA.getShape()->getContainer();
#line 344
    HK_ASSERT2(0xefee9806, shapeContainer != HK_NULL, "hkpShapeCollectionAgent called on a shape which is not a shape container");
    __declspec(align(16)) hkpShapeBuffer buffer;
    for (hkpShapeKey key = shapeContainer->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = shapeContainer->getNextKey(key))
    {
        int index = getAgentIndex(key);
        if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *shapeContainer, key))
        {
            newOperandA.setShape(shapeContainer->getChildShape(key, buffer), key);
            if (index == -1)
            {
                KeyAgentPair & agent = m_agentArray.expandOne();
                agent.m_key = key;
                agent.m_agent = input.m_dispatcher->getNewCollisionAgent(newOperandA, bodyB, input, m_contactMgr);
            }
            else
            {
                m_agentArray[index].m_agent->updateShapeCollectionFilter(newOperandA, bodyB, input, owner);
            }
        }
        else if (index != -1)
        {
            m_agentArray[index].m_agent->cleanup(owner);
            m_agentArray.removeAt(index);
        }
    }
}

int hkpShapeCollectionAgent::getAgentIndex(unsigned int key)
{
    for (int i = 0; i < m_agentArray.getSize(); ++i)
    {
        if (m_agentArray[i].m_key == key)
        {
            return i;
        }
    }
    return -1;
}
