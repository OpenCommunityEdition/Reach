#define HK_LIBRARY_BUILD
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpSphereTriangleAgent.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCastInline.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"
#include "havok/hkpcollide/hkpTriangleShape.h"

#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\SphereTriangle\\hkpSphereTriangleAgent.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpSphereTriangleAgent::hkpSphereTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
    : hkpIterativeLinearCastAgent(mgr), m_contactPointId(0xffff)
{
    hkpTriangleShape const * triangle = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkpCollideTriangleUtil::setupClosestPointTriangleCache(triangle->getVertices(), m_closestPointTriangleCache);
}

void hkpSphereTriangleAgent::initAgentFunc(hkpCollisionDispatcher::AgentFuncs & f)
{
    f.m_createFunc = createSphereTriangleAgent;
    f.m_getPenetrationsFunc = staticGetPenetrations;
    f.m_getClosestPointFunc = staticGetClosestPoints;
    f.m_linearCastFunc = staticLinearCast;
    f.m_isFlipped = false;
    f.m_isPredictive = false;
}

void hkpSphereTriangleAgent::initAgentFuncInverse(hkpCollisionDispatcher::AgentFuncs & f)
{
    f.m_createFunc = createTriangleSphereAgent;
    f.m_getPenetrationsFunc = hkpSymmetricAgentLinearCast<hkpSphereTriangleAgent>::staticGetPenetrations;
    f.m_getClosestPointFunc = hkpSymmetricAgentLinearCast<hkpSphereTriangleAgent>::staticGetClosestPoints;
    f.m_linearCastFunc = hkpSymmetricAgentLinearCast<hkpSphereTriangleAgent>::staticLinearCast;
    f.m_isFlipped = true;
    f.m_isPredictive = false;
}

void hkpSphereTriangleAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::AgentFuncs f;
    initAgentFuncInverse(f);
    dispatcher->registerCollisionAgent(f, HK_SHAPE_TRIANGLE, HK_SHAPE_SPHERE);

    hkpCollisionDispatcher::AgentFuncs f2;
    initAgentFunc(f2);
    dispatcher->registerCollisionAgent(f2, HK_SHAPE_SPHERE, HK_SHAPE_TRIANGLE);
}

void hkpSphereTriangleAgent::registerAgent2(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::AgentFuncs f;
    initAgentFuncInverse(f);
    dispatcher->registerCollisionAgent2(f, HK_SHAPE_TRIANGLE, HK_SHAPE_SPHERE);

    hkpCollisionDispatcher::AgentFuncs f2;
    initAgentFunc(f2);
    dispatcher->registerCollisionAgent2(f2, HK_SHAPE_SPHERE, HK_SHAPE_TRIANGLE);
}

hkpCollisionAgent * hkpSphereTriangleAgent::createTriangleSphereAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgentLinearCast<hkpSphereTriangleAgent>(bodyA, bodyB, input, mgr);
    return agent;
}

hkpCollisionAgent * hkpSphereTriangleAgent::createSphereTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    return new hkpSphereTriangleAgent(bodyA, bodyB, input, mgr);
}

void hkpSphereTriangleAgent::cleanup(hkpConstraintOwner & info)
{
    if (m_contactPointId != 0xffff)
    {
        m_contactMgr->removeContactPoint(m_contactPointId, info);
    }
    delete this;
}

hkpSphereTriangleAgent::ClosestPointResult hkpSphereTriangleAgent::getClosestPointInl(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input,
    hkpCollideTriangleUtil::ClosestPointTriangleCache & cache, hkContactPoint & cpoint,
    hkpFeatureOutput * featureOutput)
{
    hkpSphereShape const * sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
    hkpTriangleShape const * triB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkVector4 const & spherePos = bodyA.getTransform().getTranslation();
    hkVector4 vertices[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), triB->getVertices(), 3, vertices);
    hkpCollideTriangleUtil::ClosestPointTriangleResult cpResult;
    hkpCollideTriangleUtil::ClosestPointTriangleStatus stat = hkpCollideTriangleUtil::closestPointTriangle(spherePos, vertices, cache, cpResult, featureOutput);
    float radiusSum = sphereA->getRadius() + triB->getRadius();
    if (cpResult.m_distance < radiusSum + input.getTolerance())
    {
        cpoint.getPosition().setAddMul4(spherePos, cpResult.m_hitDirection, triB->getRadius() - cpResult.m_distance);
        cpoint.setSeparatingNormal(cpResult.m_hitDirection, cpResult.m_distance - radiusSum);
        if (stat == hkpCollideTriangleUtil::HIT_TRIANGLE_FACE)
        {
            return ST_CP_FACE;
        }
        else
        {
            return ST_CP_EDGE;
        }
    }
    return ST_CP_MISS;
}

hkpSphereTriangleAgent::ClosestPointResult hkpSphereTriangleAgent::getClosestPoint(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input,
    hkpCollideTriangleUtil::ClosestPointTriangleCache & cache, hkContactPoint & cpoint)
{
    return getClosestPointInl(bodyA, bodyB, input, cache, cpoint, HK_NULL);
}

void hkpSphereTriangleAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
    {
#line 178
        HK_ASSERT2(0x611dfe18, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
        HK_MONITOR_TIMER("TtSphereTri");
        hkpProcessCdPoint * point = output.reserveContactPoints(1);
        hkpFeatureOutput feature;
        if (getClosestPointInl(bodyA, bodyB, input, m_closestPointTriangleCache, point->m_contact, &feature))
        {
            unsigned char numFeaturePoints = feature.numFeatures;
            if (numFeaturePoints > 0)
            {
                hkpSphereShape const * sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
                hkpTriangleShape const * tri = static_cast<hkpTriangleShape const *>(bodyB.getShape());
                hkVector4 normal;
                reinterpret_cast<__vector4 &>(normal) = reinterpret_cast<__vector4 const &>(point->m_contact.getSeparatingNormal());
                hkVector4 contactPosition;
                reinterpret_cast<__vector4 &>(contactPosition) = reinterpret_cast<__vector4 const &>(point->m_contact.getPosition());
                hkpConvexShape::WeldResult weldResult = tri->weldContactPoint(
                    feature.featureIds, numFeaturePoints, contactPosition, &bodyB.getTransform(),
                    sphereA, &bodyA.getTransform(), normal);
                if (weldResult == hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT)
                {
                    output.abortContactPoints(1);
                    if (m_contactPointId != 0xffff)
                    {
                        m_contactMgr->removeContactPoint(m_contactPointId, *output.m_constraintOwner.val());
                        m_contactPointId = 0xffff;
                    }
                    return;
                }
                else if (weldResult == hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED)
                {
                    point->m_contact.setNormal(normal);
                }
            }
            if (m_contactPointId == 0xffff)
            {
                m_contactPointId = m_contactMgr->addContactPoint(bodyA, bodyB, input, output, HK_NULL, point->m_contact);
            }
            if (m_contactPointId != 0xffff)
            {
                point->m_contactPointId = m_contactPointId;
                output.commitContactPoints(1);
            }
            else
            {
                output.abortContactPoints(1);
            }
        }
        else
        {
            output.abortContactPoints(1);
            if (m_contactPointId != 0xffff)
            {
                m_contactMgr->removeContactPoint(m_contactPointId, *output.m_constraintOwner.val());
                m_contactPointId = 0xffff;
            }
        }
        HK_MONITOR_TIMER("Et");
    }
}

void hkpSphereTriangleAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereTri");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPointInl(bodyA, bodyB, input, m_closestPointTriangleCache, point.m_contact, HK_NULL))
    {
        collector.addCdPoint(point);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpSphereTriangleAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereTri");
    hkTimeFunctionHelper timing;
    hkpTriangleShape const * tri = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkpCollideTriangleUtil::ClosestPointTriangleCache triCache;
    hkpCollideTriangleUtil::setupClosestPointTriangleCache(tri->getVertices(), triCache);
    hkpCdPoint cdPoint(bodyA, bodyB);
    hkpFeatureOutput feature;
    if (getClosestPointInl(bodyA, bodyB, input, triCache, cdPoint.m_contact, &feature))
    {
        unsigned char numFeaturePoints = feature.numFeatures;
        if (input.m_weldClosestPoints.val() == true && numFeaturePoints > 0)
        {
            hkpSphereShape const * sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
            hkVector4 normal;
            reinterpret_cast<__vector4 &>(normal) = reinterpret_cast<__vector4 const &>(cdPoint.m_contact.getSeparatingNormal());
            hkVector4 contactPosition;
            reinterpret_cast<__vector4 &>(contactPosition) = reinterpret_cast<__vector4 const &>(cdPoint.m_contact.getPosition());
            hkpConvexShape::WeldResult weldResult = tri->weldContactPoint(
                feature.featureIds, numFeaturePoints, contactPosition, &bodyB.getTransform(),
                sphereA, &bodyA.getTransform(), normal);
            if (weldResult == hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT)
            {
                return;
            }
            else if (weldResult == hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED)
            {
                cdPoint.m_contact.setNormal(normal);
            }
        }
        collector.addCdPoint(cdPoint);
    }
}

void hkpSphereTriangleAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereTri");
    hkpSphereShape const * sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
    hkpTriangleShape const * triB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkVector4 const & spherePos = bodyA.getTransform().getTranslation();
    hkVector4 localSpherePos;
    localSpherePos._setTransformedInversePos(bodyB.getTransform(), spherePos);
    hkpCollideTriangleUtil::ClosestPointTriangleResult result;
    hkpCollideTriangleUtil::closestPointTriangle(localSpherePos, &triB->getVertex(0), m_closestPointTriangleCache, result, HK_NULL);
    float radiusSum = sphereA->getRadius() + triB->getRadius();
    if (result.m_distance < radiusSum)
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpSphereTriangleAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereTri");
    hkpSphereShape const * sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
    hkpTriangleShape const * triB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkpCollideTriangleUtil::ClosestPointTriangleCache c;
    hkpCollideTriangleUtil::setupClosestPointTriangleCache(triB->getVertices(), c);
    hkVector4 const & spherePos = bodyA.getTransform().getTranslation();
    hkVector4 localSpherePos;
    localSpherePos._setTransformedInversePos(bodyB.getTransform(), spherePos);
    hkpCollideTriangleUtil::ClosestPointTriangleResult result;
    hkpCollideTriangleUtil::closestPointTriangle(localSpherePos, &triB->getVertex(0), c, result, HK_NULL);
    float radiusSum = sphereA->getRadius() + triB->getRadius();
    if (result.m_distance < radiusSum)
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_MONITOR_TIMER("Et");
}

/* ---------- private code */
