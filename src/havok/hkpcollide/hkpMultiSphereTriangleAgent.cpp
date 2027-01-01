#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpcollide/hkpMultiSphereTriangleAgent.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpMultiSphereShapeClass.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkMonitorStream.h"

#include "havok/hkpcollide/hkpAgentNnMachine.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\Deprecated\\MultiSphereTriangle\\hkpMultiSphereTriangleAgent.cpp"

void hkpMultiSphereTriangleAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpMultiSphereTriangleAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createTriangleMultiSphereAgent;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = false;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_TRIANGLE, HK_SHAPE_MULTI_SPHERE);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createMultiSphereTriangleAgent;
        funcs.m_getPenetrationsFunc = hkpMultiSphereTriangleAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpMultiSphereTriangleAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpMultiSphereTriangleAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = false;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_MULTI_SPHERE, HK_SHAPE_TRIANGLE);
    }
}

hkpCollisionAgent * hkpMultiSphereTriangleAgent::createMultiSphereTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    return new hkpMultiSphereTriangleAgent(bodyA, bodyB, input, mgr);
}

hkpCollisionAgent * hkpMultiSphereTriangleAgent::createTriangleMultiSphereAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    return new hkpSymmetricAgentLinearCast<hkpMultiSphereTriangleAgent>(bodyA, bodyB, input, mgr);
}

hkpMultiSphereTriangleAgent::hkpMultiSphereTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
    : hkpIterativeLinearCastAgent(mgr)
{
    for (int i = 0; i < 8; ++i)
    {
        m_contactPointIds[i] = 0xffff;
    }
    hkpTriangleShape const * triB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkVector4 const * verticesB = triB->getVertices();
    hkpCollideTriangleUtil::setupClosestPointTriangleCache(verticesB, m_cache);
}

void hkpMultiSphereTriangleAgent::cleanup(hkpConstraintOwner & owner)
{
    for (int i = 0; i < 8; ++i)
    {
        if (m_contactPointIds[i] != 0xffff)
        {
            m_contactMgr->removeContactPoint(m_contactPointIds[i], owner);
        }
    }
    delete this;
}

void hkContactPoint::setSeparatingNormal(hkVector4 const & normal)
{
    m_separatingNormal = normal;
}

void hkContactPoint::setSeparatingNormal(hkVector4 const & normal, float distance)
{
    m_separatingNormal = normal;
    m_separatingNormal(3) = distance;
}

void hkpMultiSphereTriangleAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtMultiSphereTriangle");
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkpTriangleShape const * triB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkVector4 const * verticesB = triB->getVertices();
    hkVector4 vertices[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), verticesB, 3, vertices);
    hkVector4 const * spheres = shape->getSpheres();
    int numSpheresA = shape->getNumSpheres();
    hkVector4 sphereCenters[8];
    hkVector4Util::transformPoints(bodyA.getTransform(), spheres, numSpheresA, sphereCenters);
    hkpCdPoint collisionPoint(bodyA, bodyB);
    for (int i = 0; i < numSpheresA; ++i)
    {
        hkVector4 const & centerWS = sphereCenters[i];
        float radius = spheres[i](3);
        float sum = radius + triB->getRadius();
        hkpCollideTriangleUtil::ClosestPointTriangleResult result;
        hkpCollideTriangleUtil::closestPointTriangle(centerWS, vertices, m_cache, result, HK_NULL);
        if (result.m_distance < sum + input.getTolerance())
        {
            collisionPoint.m_contact.getPosition().setAddMul4(centerWS, result.m_hitDirection, -result.m_distance + triB->getRadius());
            collisionPoint.m_contact.setSeparatingNormal(result.m_hitDirection, result.m_distance - sum);
            collector.addCdPoint(collisionPoint);
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpMultiSphereTriangleAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtMultiSphereTriangle");
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkpTriangleShape const * triB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkVector4 const * verticesB = triB->getVertices();
    hkVector4 vertices[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), verticesB, 3, vertices);
    hkVector4 const * spheres = shape->getSpheres();
    int numSpheresA = shape->getNumSpheres();
    hkVector4 sphereCenters[8];
    hkVector4Util::transformPoints(bodyA.getTransform(), spheres, numSpheresA, sphereCenters);
    hkpCdPoint collisionPoint(bodyA, bodyB);
    hkpCollideTriangleUtil::ClosestPointTriangleCache cache;
    {
        hkVector4 const * localVertices = triB->getVertices();
        hkpCollideTriangleUtil::setupClosestPointTriangleCache(localVertices, cache);
    }
    for (int i = 0; i < numSpheresA; ++i)
    {
        hkVector4 const & centerWS = sphereCenters[i];
        float radius = spheres[i](3);
        float sum = radius + triB->getRadius();
        hkpCollideTriangleUtil::ClosestPointTriangleResult result;
        hkpCollideTriangleUtil::closestPointTriangle(centerWS, vertices, cache, result, HK_NULL);
        if (result.m_distance < sum + input.getTolerance())
        {
            collisionPoint.m_contact.getPosition().setAddMul4(centerWS, result.m_hitDirection, triB->getRadius() - result.m_distance);
            collisionPoint.m_contact.setSeparatingNormal(result.m_hitDirection, result.m_distance - sum);
            collector.addCdPoint(collisionPoint);
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpMultiSphereTriangleAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkpTriangleShape const * triB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkVector4 const * verticesB = triB->getVertices();
    hkVector4 vertices[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), verticesB, 3, vertices);
    hkVector4 const * spheres = shape->getSpheres();
    int numSpheresA = shape->getNumSpheres();
    hkVector4 sphereCenters[8];
    hkVector4Util::transformPoints(bodyA.getTransform(), spheres, numSpheresA, sphereCenters);
    hkpCdPoint collisionPoint(bodyA, bodyB);
    for (int i = 0; i < numSpheresA; ++i)
    {
        hkVector4 const & centerWS = sphereCenters[i];
        float radius = spheres[i](3);
        float sum = radius + triB->getRadius();
        hkpCollideTriangleUtil::ClosestPointTriangleResult result;
        hkpCollideTriangleUtil::closestPointTriangle(centerWS, vertices, m_cache, result, HK_NULL);
        if (result.m_distance < sum)
        {
            collector.addCdBodyPair(bodyA, bodyB);
            break;
        }
    }
}

void hkpMultiSphereTriangleAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkpTriangleShape const * triB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkVector4 const * verticesB = triB->getVertices();
    hkVector4 vertices[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), verticesB, 3, vertices);
    hkVector4 const * spheres = shape->getSpheres();
    int numSpheresA = shape->getNumSpheres();
    hkVector4 sphereCenters[8];
    hkVector4Util::transformPoints(bodyA.getTransform(), spheres, numSpheresA, sphereCenters);
    hkpCollideTriangleUtil::ClosestPointTriangleCache cache;
    {
        hkVector4 const * localVertices = triB->getVertices();
        hkpCollideTriangleUtil::setupClosestPointTriangleCache(localVertices, cache);
    }
    hkpCdPoint collisionPoint(bodyA, bodyB);
    for (int i = 0; i < numSpheresA; ++i)
    {
        hkVector4 const & centerWS = sphereCenters[i];
        float radius = spheres[i](3);
        float sum = radius + triB->getRadius();
        hkpCollideTriangleUtil::ClosestPointTriangleResult result;
        hkpCollideTriangleUtil::closestPointTriangle(centerWS, vertices, cache, result, HK_NULL);
        if (result.m_distance < sum)
        {
            collector.addCdBodyPair(bodyA, bodyB);
            break;
        }
    }
}

void hkpMultiSphereTriangleAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 87
    HK_ASSERT2(0x70e70d18, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    HK_MONITOR_TIMER("TtMultiSphereTri");
    hkpMultiSphereShape const * shape = static_cast<hkpMultiSphereShape const *>(bodyA.getShape());
    hkpTriangleShape const * triB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkVector4 const * verticesB = triB->getVertices();
    hkVector4 triangleWorldVertices[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), verticesB, 3, triangleWorldVertices);
    hkVector4 const * sphereA = shape->getSpheres();
    int nSpheres = shape->getNumSpheres();
    hkVector4 sphereCenters[8];
    hkVector4Util::transformPoints(bodyA.getTransform(), sphereA, nSpheres, sphereCenters);
    hkVector4 const * position = sphereCenters;
    hkVector4 const * sphereIn = sphereA;
    for (int i = nSpheres - 1; i >= 0; ++position, ++sphereIn, --i)
    {
        float radius = (*sphereIn)(3);
        float sum = radius + triB->getRadius();
        hkpCollideTriangleUtil::ClosestPointTriangleResult result;
        hkpCollideTriangleUtil::closestPointTriangle(*position, triangleWorldVertices, m_cache, result, HK_NULL);
        if (result.m_distance < sum + input.getTolerance())
        {
            hkpProcessCdPoint * point = output.reserveContactPoints(1);
            point->m_contact.getPosition().setAddMul4(*position, result.m_hitDirection, triB->getRadius() - result.m_distance);
            point->m_contact.setSeparatingNormal(result.m_hitDirection);
            point->m_contact.setDistance(result.m_distance - sum);
            if (m_contactPointIds[i] == 0xffff)
            {
                m_contactPointIds[i] = m_contactMgr->addContactPoint(bodyA, bodyB, input, output, HK_NULL, point->m_contact);
            }
            if (m_contactPointIds[i] != 0xffff)
            {
                output.commitContactPoints(1);
                point->m_contactPointId = m_contactPointIds[i];
            }
            else
            {
                output.abortContactPoints(1);
            }
            continue;
        }
        if (m_contactPointIds[i] != 0xffff)
        {
            m_contactMgr->removeContactPoint(m_contactPointIds[i], *output.m_constraintOwner.val());
            m_contactPointIds[i] = 0xffff;
        }
    }
    HK_MONITOR_TIMER("Et");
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
