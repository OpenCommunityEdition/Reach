#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpcollide/hkpMultiSphereAgent.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"
#include "havok/hkpcollide/hkpMultiSphereShapeClass.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkbase/hkMotionState.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\Deprecated\\MultiSphere\\hkpMultiSphereAgent.cpp"

void hkpMultiSphereAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpMultiSphereAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createListBAgent;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_ALL, HK_SHAPE_MULTI_SPHERE);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createListAAgent;
        funcs.m_getPenetrationsFunc = hkpMultiSphereAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpMultiSphereAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpMultiSphereAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_MULTI_SPHERE, HK_SHAPE_ALL);
    }
}

hkpCollisionAgent * hkpMultiSphereAgent::createListAAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpMultiSphereAgent(bodyA, bodyB, input, mgr);
    return agent;
}

hkpCollisionAgent * hkpMultiSphereAgent::createListBAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgent<hkpMultiSphereAgent>(bodyA, bodyB, input, mgr);
    return agent;
}

hkpMultiSphereAgent::hkpMultiSphereAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
    : hkpCollisionAgent(mgr)
{
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    int numChildren = shape->getNumSpheres();
    m_agentArray.reserve(numChildren);
    hkpSphereShape sphereShape(0.0f);
    hkMotionState motion(*bodyA.getMotionState());
    hkpCdBody sphereBody(&bodyA, &motion);
    hkVector4 const * spheres = shape->getSpheres();
    for (int i = 0; i < numChildren; ++i)
    {
        hkVector4 offset;
        offset._setRotatedDir(motion.getTransform().getRotation(), *spheres);
        motion.getTransform().getTranslation().setAdd4(bodyA.getTransform().getTranslation(), offset);
        motion.getSweptTransform().m_centerOfMass0.setAdd4(bodyA.getMotionState()->getSweptTransform().m_centerOfMass0, offset);
        motion.getSweptTransform().m_centerOfMass1.setAdd4(bodyA.getMotionState()->getSweptTransform().m_centerOfMass1, offset);
        sphereShape.setRadius((*spheres)(3));
        sphereBody.setShape(&sphereShape, i);
        KeyAgentPair * agent = m_agentArray.expandByUnchecked(1);
        agent->m_agent = input.m_dispatcher->getNewCollisionAgent(sphereBody, bodyB, input, mgr);
        agent->m_key = i;
        ++spheres;
    }
}

void hkpMultiSphereAgent::cleanup(hkpConstraintOwner & owner)
{
    for (int i = 0; i < m_agentArray.getSize(); ++i)
    {
        m_agentArray[i].m_agent->cleanup(owner);
    }
    delete this;
}

void hkpMultiSphereAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 111
    HK_ASSERT2(0x2cadb41e, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkpSphereShape sphereShape(0.0f);
    hkpCdBody sphereBody(&bodyA, &motion);
    KeyAgentPair * agent = m_agentArray.begin();
    for (int i = m_agentArray.getSize() - 1; i >= 0; --i)
    {
        hkVector4 const * sphere = &shape->getSpheres()[agent->m_key];
        hkVector4 offset;
        offset._setRotatedDir(motion.getTransform().getRotation(), *sphere);
        motion.getTransform().getTranslation().setAdd4(bodyA.getTransform().getTranslation(), offset);
        motion.getSweptTransform().m_centerOfMass0.setAdd4(bodyA.getMotionState()->getSweptTransform().m_centerOfMass0, offset);
        motion.getSweptTransform().m_centerOfMass1.setAdd4(bodyA.getMotionState()->getSweptTransform().m_centerOfMass1, offset);
        sphereShape.setRadius((*sphere)(3));
        sphereBody.setShape(&sphereShape, i);
        agent->m_agent->processCollision(sphereBody, bodyB, input, output);
        ++agent;
    }
}

void hkpMultiSphereAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkpSphereShape sphereShape(0.0f);
    hkpCdBody sphereBody(&bodyA, &motion);
    KeyAgentPair * agent = m_agentArray.begin();
    for (int i = m_agentArray.getSize() - 1; i >= 0; --i)
    {
        hkVector4 const * sphere = &shape->getSpheres()[agent->m_key];
        hkVector4 offset;
        offset._setRotatedDir(motion.getTransform().getRotation(), *sphere);
        motion.getTransform().getTranslation().setAdd4(bodyA.getTransform().getTranslation(), offset);
        sphereShape.setRadius((*sphere)(3));
        sphereBody.setShape(&sphereShape, i);
        agent->m_agent->getPenetrations(sphereBody, bodyB, input, collector);
        if (collector.getEarlyOut())
        {
            break;
        }
        ++agent;
    }
}

void hkpMultiSphereAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkpSphereShape sphereShape(0.0f);
    hkpCdBody sphereBody(&bodyA, &motion);
    hkpShapeType typeB = bodyB.getShape()->getType();
    for (int i = 0; i < shape->getNumSpheres(); ++i)
    {
        hkVector4 const * sphere = &shape->getSpheres()[i];
        hkVector4 offset;
        offset._setRotatedDir(motion.getTransform().getRotation(), *sphere);
        motion.getTransform().getTranslation().setAdd4(bodyA.getTransform().getTranslation(), offset);
        sphereShape.setRadius((*sphere)(3));
        sphereBody.setShape(&sphereShape, i);
        hkpShapeType typeSphere = sphereShape.getType();
        hkpCollisionDispatcher::GetPenetrationsFunc getPenetrationsFunc = input.m_dispatcher->getGetPenetrationsFunc(typeSphere, typeB);
        getPenetrationsFunc(sphereBody, bodyB, input, collector);
        if (collector.getEarlyOut())
        {
            break;
        }
    }
}

void hkpMultiSphereAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkpSphereShape sphereShape(0.0f);
    hkpCdBody sphereBody(&bodyA, &motion);
    KeyAgentPair * agent = m_agentArray.begin();
    for (int i = m_agentArray.getSize() - 1; i >= 0; --i)
    {
        hkVector4 const * sphere = &shape->getSpheres()[agent->m_key];
        hkVector4 offset;
        offset._setRotatedDir(motion.getTransform().getRotation(), *sphere);
        motion.getTransform().getTranslation().setAdd4(bodyA.getTransform().getTranslation(), offset);
        sphereShape.setRadius((*sphere)(3));
        sphereBody.setShape(&sphereShape, i);
        agent->m_agent->getClosestPoints(sphereBody, bodyB, input, collector);
        ++agent;
    }
}

void hkpMultiSphereAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkpSphereShape sphereShape(0.0f);
    hkpCdBody sphereBody(&bodyA, &motion);
    hkpShapeType typeB = bodyB.getShape()->getType();
    for (int i = 0; i < shape->getNumSpheres(); ++i)
    {
        hkVector4 const * sphere = &shape->getSpheres()[i];
        hkVector4 offset;
        offset._setRotatedDir(motion.getTransform().getRotation(), *sphere);
        motion.getTransform().getTranslation().setAdd4(bodyA.getTransform().getTranslation(), offset);
        sphereShape.setRadius((*sphere)(3));
        sphereBody.setShape(&sphereShape, i);
        hkpShapeType typeSphere = sphereShape.getType();
        hkpCollisionDispatcher::GetClosestPointsFunc getClosestPointsFunc = input.m_dispatcher->getGetClosestPointsFunc(typeSphere, typeB);
        getClosestPointsFunc(sphereBody, bodyB, input, collector);
    }
}

void hkpMultiSphereAgent::linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkpSphereShape sphereShape(0.0f);
    hkpCdBody sphereBody(&bodyA, &motion);
    KeyAgentPair * agent = m_agentArray.begin();
    for (int i = m_agentArray.getSize() - 1; i >= 0; --i)
    {
        hkVector4 const * sphere = &shape->getSpheres()[i];
        hkVector4 offset;
        offset._setRotatedDir(motion.getTransform().getRotation(), *sphere);
        motion.getTransform().getTranslation().setAdd4(bodyA.getTransform().getTranslation(), offset);
        sphereShape.setRadius((*sphere)(3));
        sphereBody.setShape(&sphereShape, i);
        agent->m_agent->linearCast(sphereBody, bodyB, input, collector, startCollector);
    }
}

void hkpMultiSphereAgent::staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkpSphereShape sphereShape(0.0f);
    hkpCdBody sphereBody(&bodyA, &motion);
    hkpShapeType typeB = bodyB.getShape()->getType();
    for (int i = 0; i < shape->getNumSpheres(); ++i)
    {
        hkVector4 const * sphere = &shape->getSpheres()[i];
        hkVector4 offset;
        offset._setRotatedDir(motion.getTransform().getRotation(), *sphere);
        motion.getTransform().getTranslation().setAdd4(bodyA.getTransform().getTranslation(), offset);
        sphereShape.setRadius((*sphere)(3));
        sphereBody.setShape(&sphereShape, i);
        hkpShapeType typeSphere = sphereShape.getType();
        hkpCollisionDispatcher::LinearCastFunc castFunction = input.m_dispatcher->getLinearCastFunc(typeSphere, typeB);
        castFunction(sphereBody, bodyB, input, collector, startCollector);
    }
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
