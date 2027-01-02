/* ---------- headers */
#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\Gjk\\hkpGskBaseAgent.cpp"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpinternal/hkpConvexPenetrationUtil.h"
#include "havok/hkpinternal/hkpGsk.h"
#include "havok/hkpcollide/hkpGskBaseAgent.h"
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\Gjk\\hkpGskBaseAgent.cpp"
/* ---------- constants */

/* ---------- public code */

void hkpGskBaseAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & result)
{
    HK_ASSERT2(0xf0040345, 0, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
}

hkpGskBaseAgent::hkpGskBaseAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpContactMgr * mgr)
    : hkpIterativeLinearCastAgent(mgr)
{
    hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(bodyA.getShape());
    hkpConvexShape const * shapeB = static_cast<hkpConvexShape const *>(bodyB.getShape());
    {
        hkTransform aTb;
        aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
        if (shapeB->getType() == HK_SHAPE_TRIANGLE)
        {
            m_cache.initTriangle(shapeA, static_cast<hkpTriangleShape const *>(shapeB), aTb);
        }
        else
        {
            m_cache.init(shapeA, shapeB, aTb);
        }
    }
    m_separatingNormal.setZero4();
    m_separatingNormal(3) = -1.0f;
    m_timeOfSeparatingNormal = -1.0f;
    float pA = bodyA.getRootCollidable()->m_allowedPenetrationDepth;
    {
        float pB = bodyB.getRootCollidable()->m_allowedPenetrationDepth;
        m_allowedPenetration = hkMath::min2(pA, pB);
    }
}

void hkpGskBaseAgent::invalidateTim(hkpCollisionInput const & input)
{
    m_separatingNormal.setZero4();
    m_timeOfSeparatingNormal = -1.0f;
}

void hkpGskBaseAgent::cleanup(hkpConstraintOwner & constraintOwner)
{
    delete this;
}

void hkpGskBaseAgent::warpTime(float oldTime, float newTime, hkpCollisionInput const & input)
{
    if (m_timeOfSeparatingNormal == oldTime)
    {
        m_timeOfSeparatingNormal = newTime;
    }
    else
    {
        m_timeOfSeparatingNormal = -1.0f;
        m_separatingNormal.setZero4();
    }
}

void hkpGskBaseAgent::calcSeparatingNormal(hkpCdBody const & bodyA, hkpCdBody const & bodyB, float earlyOutTolerance, hkpGsk & gsk, hkVector4 & separatingNormalOut)
{
    hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(bodyA.getShape());
    hkpConvexShape const * shapeB = static_cast<hkpConvexShape const *>(bodyB.getShape());
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkVector4 normal;
    gsk.getClosestFeature(shapeA, shapeB, aTb, normal);
    separatingNormalOut._setRotatedDir(bodyA.getTransform().getRotation(), normal);
    separatingNormalOut(3) = normal(3) - shapeA->getRadius() - shapeB->getRadius();
}

void hkpGskBaseAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtGsk");
    hkpExtendedGskOut output;
    hkTransform aTb;
    hkpGskCache cache;
    {
        hkpConvexShape const * csA = static_cast<hkpConvexShape const *>(bodyA.getShape());
        hkpConvexShape const * csB = static_cast<hkpConvexShape const *>(bodyB.getShape());
        aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
        if (csB->getType() == HK_SHAPE_TRIANGLE)
        {
            cache.initTriangle(csA, static_cast<hkpTriangleShape const *>(csB), aTb);
        }
        else
        {
            cache.init(csA, csB, aTb);
        }
    }
    if (staticGetClosestPoint(bodyA, bodyB, aTb, input, cache, output))
    {
        hkpCdPoint point(bodyA, bodyB);
        point.m_contact.getPosition()._setTransformedPos(bodyB.getTransform(), output.m_pointBinB);
        point.m_contact.setSeparatingNormal(output.m_normalInWorld, output.m_distance);
        collector.addCdPoint(point);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpGskBaseAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER_LIST("LtGsk", "Sttim");
    HK_MONITOR_TIMER("StSepNormal");
    {
        hkpGskStatus status;
        {
            hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(bodyA.getShape());
            hkpConvexShape const * shapeB = static_cast<hkpConvexShape const *>(bodyB.getShape());
            hkTransform aTb;
            aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
            hkVector4 normal;
            hkpGsk gsk;
            gsk.m_flags = 1;
            gsk.init(shapeA, shapeB, m_cache);
            status = gsk.getClosestFeature(shapeA, shapeB, aTb, normal);
            gsk.checkForChangesAndUpdateCache(m_cache);
            if (status == HK_GSK_OK)
            {
                float dist = normal(3) - shapeA->getRadius() - shapeB->getRadius();
                m_separatingNormal._setRotatedDir(bodyA.getTransform().getRotation(), normal);
                m_separatingNormal(3) = dist;
                if (dist < 0.0f)
                {
                    collector.addCdBodyPair(bodyA, bodyB);
                }
            }
            else
            {
                m_separatingNormal.setZero4();
                collector.addCdBodyPair(bodyA, bodyB);
            }
        }
    }
    HK_MONITOR_TIMER("lt");
}

void hkpGskBaseAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER("TtGsk");
    hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(bodyA.getShape());
    hkpConvexShape const * convexB = static_cast<hkpConvexShape const *>(bodyB.getShape());
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkpGskCache cache;
    if (convexB->getType() == HK_SHAPE_TRIANGLE)
    {
        cache.initTriangle(shapeA, static_cast<hkpTriangleShape const *>(convexB), aTb);
    }
    else
    {
        cache.init(shapeA, convexB, aTb);
    }
    hkpGsk gsk;
    gsk.m_flags = 1;
    gsk.init(shapeA, convexB, cache);
    hkVector4 separatingNormal;
    hkpGskStatus res = gsk.getClosestFeature(shapeA, convexB, aTb, separatingNormal);
    HK_MONITOR_TIMER("Et");
    if (res == HK_GSK_OK)
    {
        float dist = separatingNormal(3) - shapeA->getRadius() - convexB->getRadius();
        if (dist < 0.0f)
        {
            collector.addCdBodyPair(bodyA, bodyB);
        }
    }
    else
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
}

hkBool hkpGskBaseAgent::getClosestPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpExtendedGskOut & output)
{
    return _getClosestPoint(bodyA, bodyB, input, output);
}

void hkpGskBaseAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtGsk");
    hkpGsk::GetClosesetPointInput gskInput;
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    gskInput.m_shapeA = static_cast<hkpConvexShape const *>(bodyA.getShape());
    gskInput.m_shapeB = static_cast<hkpConvexShape const *>(bodyB.getShape());
    gskInput.m_aTb = &aTb;
    gskInput.m_transformA = &bodyA.getTransform();
    gskInput.m_tolerance = input.getTolerance();
    hkVector4 separatingNormal;
    hkVector4 closestPoint;
    if (hkpGsk::getClosestPoint(gskInput, m_cache, separatingNormal, closestPoint) == HK_SUCCESS)
    {
        hkpCdPoint point(bodyA, bodyB);
        point.m_contact.getPosition() = closestPoint;
        point.m_contact.setSeparatingNormal(separatingNormal);
        collector.addCdPoint(point);
    }
    HK_MONITOR_TIMER("Et");
}

hkBool hkpGskBaseAgent::staticGetClosestPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkTransform const & aTb, hkpCollisionInput const & input, hkpGskCache & cache, hkpExtendedGskOut & output)
{
    hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(bodyA.getShape());
    hkpConvexShape const * shapeB = static_cast<hkpConvexShape const *>(bodyB.getShape());
    hkpGsk gsk;
    gsk.init(shapeA, shapeB, cache);
    hkpGskStatus status;
    {
        hkVector4 feature;
        status = gsk.getClosestFeature(shapeA, shapeB, aTb, feature);
        if (status == HK_GSK_OK)
    {
        gsk.convertFeatureToClosestDistance(feature, output);
        output.m_normalInWorld.setRotatedDir(bodyA.getTransform().getRotation(), output.m_normal);
        float dist = output.m_distance - shapeA->getRadius() - shapeB->getRadius();
        output.m_distance = dist;
        if (output.m_distance < input.getTolerance())
        {
            output.m_pointA.addMul4(-shapeA->getRadius(), output.m_normal);
            hkVector4 pointB;
            pointB.setAddMul4(output.m_pointA, output.m_normal, -dist);
            output.m_pointBinB._setTransformedInversePos(aTb, pointB);
            if (shapeB->getType() == HK_SHAPE_TRIANGLE && input.m_weldClosestPoints.val())
            {
                gsk.checkForChangesAndUpdateCache(cache);
                hkVector4 newNormal;
                reinterpret_cast<__vector4 &>(newNormal) = reinterpret_cast<__vector4 const &>(output.m_normalInWorld);
                hkpConvexShape::WeldResult weldResult = shapeB->weldContactPoint(
                    cache.m_vertices + cache.m_dimA,
                    reinterpret_cast<unsigned char &>(cache.m_dimB),
                    output.m_pointBinB, &bodyB.getTransform(),
                    shapeA, &bodyA.getTransform(), newNormal);
                if (weldResult == hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT)
                {
                    return false;
                }
                else if (weldResult == hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED)
                {
                    output.m_normalInWorld = newNormal;
                }
            }
            return true;
        }
        }
    }
    return false;
}

hkBool hkpGskBaseAgent::_getClosestPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpExtendedGskOut & output)
{
    hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(bodyA.getShape());
    hkpConvexShape const * shapeB = static_cast<hkpConvexShape const *>(bodyB.getShape());
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkpGsk gsk;
    gsk.init(shapeA, shapeB, m_cache);
    {
        hkVector4 feature;
        gsk.getClosestFeature(shapeA, shapeB, aTb, feature);
        gsk.checkForChangesAndUpdateCache(m_cache);
        gsk.convertFeatureToClosestDistance(feature, output);
    }
    output.m_normalInWorld._setRotatedDir(bodyA.getTransform().getRotation(), output.m_normal);
    float dist = output.m_distance - shapeA->getRadius() - shapeB->getRadius();
    output.m_distance = dist;
    if (output.m_distance < input.getTolerance())
    {
        output.m_pointA.subMul4(shapeA->getRadius(), output.m_normal);
        hkVector4 pointB;
        pointB.setAddMul4(output.m_pointA, output.m_normal, -dist);
        output.m_pointBinB._setTransformedInversePos(aTb, pointB);
        return true;
    }
    return false;
}
