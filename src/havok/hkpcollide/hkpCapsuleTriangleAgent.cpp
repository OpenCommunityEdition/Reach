#define HK_LIBRARY_BUILD
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkpcollide/hkpCapsuleTriangleAgent.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCapsuleShapeClass.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpCollideCapsuleUtil.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCastInline.h"
#include "havok/hkpcollide/hkpTriangleShape.h"

#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\CapsuleTriangle\\hkpCapsuleTriangleAgent.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpCapsuleTriangleAgent::initAgentFunc(hkpCollisionDispatcher::AgentFuncs & f)
{
    f.m_createFunc = createCapsuleTriangleAgent;
    f.m_getPenetrationsFunc = staticGetPenetrations;
    f.m_getClosestPointFunc = staticGetClosestPoints;
    f.m_linearCastFunc = staticLinearCast;
    f.m_isFlipped = false;
    f.m_isPredictive = false;
}

void hkpCapsuleTriangleAgent::initAgentFuncInverse(hkpCollisionDispatcher::AgentFuncs & f)
{
    f.m_createFunc = createTriangleCapsuleAgent;
    f.m_getPenetrationsFunc = hkpSymmetricAgentLinearCast<hkpCapsuleTriangleAgent>::staticGetPenetrations;
    f.m_getClosestPointFunc = hkpSymmetricAgentLinearCast<hkpCapsuleTriangleAgent>::staticGetClosestPoints;
    f.m_linearCastFunc = hkpSymmetricAgentLinearCast<hkpCapsuleTriangleAgent>::staticLinearCast;
    f.m_isFlipped = true;
    f.m_isPredictive = false;
}

void hkpCapsuleTriangleAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    {
        hkpCollisionDispatcher::AgentFuncs f;
        initAgentFuncInverse(f);
        dispatcher->registerCollisionAgent(f, HK_SHAPE_TRIANGLE, HK_SHAPE_CAPSULE);
    }
    {
        hkpCollisionDispatcher::AgentFuncs f;
        initAgentFunc(f);
        dispatcher->registerCollisionAgent(f, HK_SHAPE_CAPSULE, HK_SHAPE_TRIANGLE);
    }
}

void hkpCapsuleTriangleAgent::registerAgent2(hkpCollisionDispatcher * dispatcher)
{
    {
        hkpCollisionDispatcher::AgentFuncs f;
        initAgentFuncInverse(f);
        dispatcher->registerCollisionAgent2(f, HK_SHAPE_TRIANGLE, HK_SHAPE_CAPSULE);
    }
    {
        hkpCollisionDispatcher::AgentFuncs f;
        initAgentFunc(f);
        dispatcher->registerCollisionAgent2(f, HK_SHAPE_CAPSULE, HK_SHAPE_TRIANGLE);
    }
}

hkpCollisionAgent * hkpCapsuleTriangleAgent::createTriangleCapsuleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgentLinearCast<hkpCapsuleTriangleAgent>(bodyA, bodyB, input, mgr);
    return agent;
}

hkpCollisionAgent * hkpCapsuleTriangleAgent::createCapsuleTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    return new hkpCapsuleTriangleAgent(bodyA, bodyB, input, mgr);
}

void hkpCapsuleTriangleAgent::cleanup(hkpConstraintOwner & constraintOwner)
{
    for (int i = 0; i < 3; ++i)
    {
        if (m_contactPointId[i] != 0xffff)
        {
            m_contactMgr->removeContactPoint(m_contactPointId[i], constraintOwner);
        }
    }
    delete this;
}

void hkpCapsuleTriangleAgent::getClosestPointsPublic(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::PointTriangleDistanceCache & cache, int searchManifold, hkContactPoint * points)
{
    getClosestPointsInl(bodyA, bodyB, input, cache, searchManifold, points, HK_NULL);
}

hkpCapsuleTriangleAgent::ClosestPointResult hkpCapsuleTriangleAgent::getClosestPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::PointTriangleDistanceCache & cache, hkContactPoint & cpoint)
{
    return getClosestPointInternal(bodyA, bodyB, input, cache, cpoint);
}

void hkpCapsuleTriangleAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & pointDetails)
{
    HK_MONITOR_TIMER("TtCapsTriangle");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPointInternal(bodyA, bodyB, input, m_triangleCache, point.m_contact) != ST_CP_MISS)
    {
        pointDetails.addCdPoint(point);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpCapsuleTriangleAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtCapsTriangle");
    hkpCollideTriangleUtil::PointTriangleDistanceCache triCache;
    {
        hkpTriangleShape const * shapeB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
        hkpCollideTriangleUtil::setupPointTriangleDistanceCache(shapeB->getVertices(), triCache);
    }
    hkpCdPoint cdPoint(bodyA, bodyB);
    if (getClosestPointInternal(bodyA, bodyB, input, triCache, cdPoint.m_contact) != ST_CP_MISS)
    {
        collector.addCdPoint(cdPoint);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpCapsuleTriangleAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER("TtCapsTriangle");
    hkContactPoint points[3];
    getClosestPointsInl(bodyA, bodyB, input, m_triangleCache, 0, points, HK_NULL);
    float distance0 = points[0].getDistance();
    float distance1 = points[1].getDistance();
    if (distance0 < 0.0f || distance1 < 0.0f)
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpCapsuleTriangleAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER("TtCapsTriangle");
    hkpCollideTriangleUtil::PointTriangleDistanceCache cache;
    {
        hkpTriangleShape const * shapeB = static_cast<hkpTriangleShape const *>(bodyB.getShape());
        hkpCollideTriangleUtil::setupPointTriangleDistanceCache(shapeB->getVertices(), cache);
    }
    hkContactPoint points[3];
    getClosestPointsInl(bodyA, bodyB, input, cache, 0, points, HK_NULL);
    float distance0 = points[0].getDistance();
    float dist1 = points[1].getDistance();
    if (distance0 < 0.0f || dist1 < 0.0f)
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_MONITOR_TIMER("Et");
}

hkpCapsuleTriangleAgent::hkpCapsuleTriangleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
    : hkpIterativeLinearCastAgent(mgr)
{
    m_contactPointId[0] = 0xffff;
    m_contactPointId[1] = 0xffff;
    m_contactPointId[2] = 0xffff;
    hkpTriangleShape const * tri = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkpCollideTriangleUtil::setupPointTriangleDistanceCache(tri->getVertices(), m_triangleCache);
}

void hkpCapsuleTriangleAgent::getClosestPointsInl(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::PointTriangleDistanceCache & cache, int searchManifold, hkContactPoint * points, hkpFeatureOutput * featureOutput)
{
    hkVector4 triangleVerts[3];
    hkpCapsuleShape const * capsule = static_cast<hkpCapsuleShape const *>(bodyA.getShape());
    hkpTriangleShape const * triangleShape = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkVector4 capVerts[2];
    hkVector4Util::transformPoints(bodyA.getTransform(), capsule->getVertices(), 2, capVerts);
    hkVector4Util::transformPoints(bodyB.getTransform(), triangleShape->getVertices(), 3, triangleVerts);
    hkCollideCapsuleUtilCapsVsTri(capVerts, capsule->getRadius(), triangleVerts, triangleShape->getRadius(), cache, input.getTolerance(), searchManifold, points, featureOutput);
}

hkpCapsuleTriangleAgent::ClosestPointResult hkpCapsuleTriangleAgent::getClosestPointInternal(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCollideTriangleUtil::PointTriangleDistanceCache & cache, hkContactPoint & cpoint)
{
    hkpCapsuleShape const * cap = static_cast<hkpCapsuleShape const *>(bodyA.getShape());
    hkpTriangleShape const * tri = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkContactPoint points[3];
    hkpFeatureOutput featureOutput[3];
    getClosestPointsInl(bodyA, bodyB, input, cache, 0, points, featureOutput);
    float dist0 = points[0].getDistance();
    float dist1 = points[1].getDistance();
    int closest = -1;
    if (dist0 < dist1)
    {
        if (dist0 < input.getTolerance())
        {
            closest = 0;
        }
    }
    else if (dist1 < input.getTolerance())
    {
        closest = 1;
    }
    if (closest != -1)
    {
        unsigned char numFeatures = featureOutput[closest].numFeatures;
        if (input.m_weldClosestPoints.val() == true && numFeatures > 0)
        {
            hkpConvexShape::WeldResult weldResult;
            hkVector4 normal;
            reinterpret_cast<__vector4 &>(normal) = reinterpret_cast<__vector4 const &>(points[closest].getSeparatingNormal());
            weldResult = tri->weldContactPoint(
                featureOutput[closest].featureIds,
                numFeatures,
                points[closest].getPosition(),
                &bodyB.getTransform(),
                cap,
                &bodyA.getTransform(),
                normal);
            if (weldResult == hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT)
            {
                return ST_CP_MISS;
            }
            else if (weldResult == hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED)
            {
                points[closest].setNormal(normal);
            }
        }
        cpoint = points[closest];
        return ST_CP_HIT;
    }
    return ST_CP_MISS;
}

void hkpCapsuleTriangleAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 235
    HK_ASSERT2(0x4d200eea, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    HK_MONITOR_TIMER("TtCapsuleTri");
    hkpCapsuleShape const * cap = static_cast<hkpCapsuleShape const *>(bodyA.getShape());
    hkpTriangleShape const * tri = static_cast<hkpTriangleShape const *>(bodyB.getShape());
    hkContactPoint points[3];
    hkpFeatureOutput featureOutput[3];
    getClosestPointsInl(bodyA, bodyB, input, m_triangleCache, 1, points, featureOutput);
    for (int i = 0; i < 3; ++i)
    {
        if (points[i].getDistance() < input.getTolerance())
        {
            unsigned char numFeatures = featureOutput[i].numFeatures;
            if (numFeatures > 0)
            {
                hkpConvexShape::WeldResult weldResult;
                hkVector4 normal;
                reinterpret_cast<__vector4 &>(normal) = reinterpret_cast<__vector4 const &>(points[i].getSeparatingNormal());
                weldResult = tri->weldContactPoint(
                    featureOutput[i].featureIds,
                    numFeatures,
                    points[i].getPosition(),
                    &bodyB.getTransform(),
                    cap,
                    &bodyA.getTransform(),
                    normal);
                if (weldResult == hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT)
                {
                    if (m_contactPointId[i] != 0xffff)
                    {
                        m_contactMgr->removeContactPoint(m_contactPointId[i], *output.m_constraintOwner.val());
                        m_contactPointId[i] = 0xffff;
                    }
                    continue;
                }
                else if (weldResult == hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED)
                {
                    points[i].setNormal(normal);
                }
            }
            if (m_contactPointId[i] == 0xffff)
            {
                m_contactPointId[i] = m_contactMgr->addContactPoint(bodyA, bodyB, input, output, HK_NULL, points[i]);
            }
            if (m_contactPointId[i] != 0xffff)
            {
                hkpProcessCdPoint * point = output.reserveContactPoints(1);
                output.commitContactPoints(1);
                point->m_contact.getPosition() = points[i].getPosition();
                point->m_contact.getSeparatingNormal() = points[i].getSeparatingNormal();
                point->m_contactPointId = m_contactPointId[i];
            }
        }
        else if (m_contactPointId[i] != 0xffff)
        {
            m_contactMgr->removeContactPoint(m_contactPointId[i], *output.m_constraintOwner.val());
            m_contactPointId[i] = 0xffff;
        }
    }
    HK_MONITOR_TIMER("Et");
}

/* ---------- private code */
