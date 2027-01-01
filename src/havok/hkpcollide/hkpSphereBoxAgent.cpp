#define HK_LIBRARY_BUILD
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpSphereBoxAgent.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpBoxShapeClass.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCastInline.h"

#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\SphereBox\\hkpSphereBoxAgent.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpSphereBoxAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpSphereBoxAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createBoxSphereAgent;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = false;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_BOX, HK_SHAPE_SPHERE);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createSphereBoxAgent;
        funcs.m_getPenetrationsFunc = hkpSphereBoxAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpSphereBoxAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpSphereBoxAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = false;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_SPHERE, HK_SHAPE_BOX);
    }
}

hkpSphereBoxAgent::hkpSphereBoxAgent(hkpContactMgr * manager)
    : hkpIterativeLinearCastAgent(manager), m_contactPointId(0xffff)
{
}

hkpCollisionAgent * hkpSphereBoxAgent::createBoxSphereAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * manager)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgentLinearCast<hkpSphereBoxAgent>(manager);
    return agent;
}

hkpCollisionAgent * hkpSphereBoxAgent::createSphereBoxAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * manager)
{
    return new hkpSphereBoxAgent(manager);
}

void hkpSphereBoxAgent::cleanup(hkpConstraintOwner & owner)
{
    if (m_contactPointId != 0xffff)
        m_contactMgr->removeContactPoint(m_contactPointId, owner);
    delete this;
}

void hkpSphereBoxAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    staticGetPenetrations(bodyA, bodyB, input, collector);
}

void hkpSphereBoxAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const &, hkpCdBodyPairCollector & collector)
{
    hkpSphereShape const * shapeA;
    hkpBoxShape const * box;
    hkVector4 const * spherePos;
    hkVector4 localPos, closest, pointB, ab;
    float distanceSquared;
    {
        HK_MONITOR_TIMER("TtSphereBox");
        shapeA = static_cast<hkpSphereShape const *>(bodyA.getShape());
        box = static_cast<hkpBoxShape const *>(bodyB.getShape());
        spherePos = &bodyA.getTransform().getTranslation();
        localPos.setTransformedInversePos(bodyB.getTransform(), *spherePos);
        closest.setAbs4(localPos);
        closest.setMin4(closest, box->getHalfExtents());
        hkVector4Util::mulSigns4(closest, localPos);
        pointB._setTransformedPos(bodyB.getTransform(), closest);
        ab.setSub4(pointB, *spherePos);
        distanceSquared = ab.dot3(ab);
        float sumRadii = shapeA->getRadius() + box->getRadius();
        if (distanceSquared < sumRadii * sumRadii)
            collector.addCdBodyPair(bodyA, bodyB);
        HK_MONITOR_TIMER("Et");
    }
}

hkBool hkpSphereBoxAgent::getClosestPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkContactPoint & point)
{
    hkVector4 absB;
    {
        hkpSphereShape const * sphereA;
        hkVector4 const * posA;
        {
            hkVector4 spherePos;
            {
                posA = &bodyA.getTransform().getTranslation();
                spherePos.setTransformedInversePos(bodyB.getTransform(), *posA);
                hkpBoxShape const * boxB = static_cast<hkpBoxShape const *>(bodyB.getShape());
                sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
                absB.setAbs4(spherePos);
                hkVector4 localPos;
                localPos.setMin4(absB, boxB->getHalfExtents());
                hkVector4 delta;
                delta.setSub4(localPos, absB);

                float distance;
                if (delta.compareLessThanZero4().anyIsSet(hkVector4Comparison::MASK_XYZ))
                {
                    distance = delta.normalizeWithLength3();
                    distance -= sphereA->getRadius() + boxB->getRadius();
                    if (distance > input.getTolerance())
                        return false;
                    hkVector4Util::mulSigns4(delta, spherePos);
                    delta.setNeg4(delta);
                    point.getSeparatingNormal()._setRotatedDir(bodyB.getTransform().getRotation(), delta);
                }
                else
                {
                    int face;
                    {
                        float xDist = absB(0) - boxB->getHalfExtents()(0);
                        float yDist = absB(1) - boxB->getHalfExtents()(1);
                        float zDist = absB(2) - boxB->getHalfExtents()(2);
                        if (xDist > yDist)
                        {
                            if (xDist > zDist)
                            {
                                face = 0;
                                point.setNormal(bodyB.getTransform().getColumn(0));
                                distance = xDist;
                            }
                            else
                            {
                                face = 2;
                                point.setNormal(bodyB.getTransform().getColumn(2));
                                distance = zDist;
                            }
                        }
                        else if (yDist > zDist)
                        {
                            face = 1;
                            point.setNormal(bodyB.getTransform().getColumn(1));
                            distance = yDist;
                        }
                        else
                        {
                            face = 2;
                            point.setNormal(bodyB.getTransform().getColumn(2));
                            distance = zDist;
                        }
                        if (spherePos(face) < 0.0f)
                            point.getSeparatingNormal().setNeg4(point.getSeparatingNormal());
                        distance = distance - boxB->getRadius() - sphereA->getRadius();
                    }
                }
                point.getPosition().setAddMul4(*posA, point.getNormal(), -distance - sphereA->getRadius());
                point.setDistance(distance);
                point.getPosition()(3) = 1.0f;
                return true;
            }
        }
    }
}

void hkpSphereBoxAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereBox");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPoint(bodyA, bodyB, input, point.m_contact))
        collector.addCdPoint(point);
    HK_MONITOR_TIMER("Et");
}

void hkpSphereBoxAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereBox");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPoint(bodyA, bodyB, input, point.m_contact))
        collector.addCdPoint(point);
    HK_MONITOR_TIMER("Et");
}

void hkpSphereBoxAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 160
    HK_ASSERT2(0x4944b7cf, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    HK_MONITOR_TIMER("TtSphereBox");
    hkpProcessCdPoint * point = output.reserveContactPoints(1);
    if (getClosestPoint(bodyA, bodyB, input, point->m_contact))
    {
        if (m_contactPointId == 0xffff)
            m_contactPointId = m_contactMgr->addContactPoint(bodyA, bodyB, input, output, HK_NULL, point->m_contact);
        if (m_contactPointId != 0xffff)
        {
            point->m_contactPointId = m_contactPointId;
            output.commitContactPoints(1);
        }
        else
            output.abortContactPoints(1);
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

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSphereBoxAgent::`RTTI Complete Object Locator'; // "??_R4hkpSphereBoxAgent@@6B@"
// hkpSphereBoxAgent::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSphereBoxAgent@@8"
// hkpSphereBoxAgent::`RTTI Base Class Array'; // "??_R2hkpSphereBoxAgent@@8"
// hkpSphereBoxAgent::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSphereBoxAgent@@8"
// const hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::`RTTI Complete Object Locator'; // "??_R4?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@6B@"
// hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@8"
// hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::`RTTI Base Class Array'; // "??_R2?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@8"
// hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@8"
// class hkpSphereBoxAgent::`RTTI Type Descriptor'; // "??_R0?AVhkpSphereBoxAgent@@@8"
// class hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::`RTTI Type Descriptor'; // "??_R0?AV?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@@8"

// public: static void hkpSphereBoxAgent::registerAgent(class hkpCollisionDispatcher *);
// protected: static class hkpCollisionAgent * hkpSphereBoxAgent::createBoxSphereAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// protected: static class hkpCollisionAgent * hkpSphereBoxAgent::createSphereBoxAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// public: virtual void hkpSphereBoxAgent::cleanup(class hkpConstraintOwner &);
// public: virtual void hkpSphereBoxAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);
// public: virtual void hkpSphereBoxAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSphereBoxAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSphereBoxAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: virtual void hkpSphereBoxAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// protected: hkpSphereBoxAgent::hkpSphereBoxAgent(class hkpContactMgr *);
// merged_83FE8DA0;
// public: virtual hkpSphereBoxAgent::~hkpSphereBoxAgent(void);
// private: static class hkBool hkpSphereBoxAgent::getClosestPoint(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &);
// public: hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>(class hkpContactMgr *);
// merged_83FE9220;
// public: virtual hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::~hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>(void);
// public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: static void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::staticLinearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *);
// public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);
// public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::updateShapeCollectionFilter(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpConstraintOwner &);

//public: static void hkpSphereBoxAgent::registerAgent(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent@hkpSphereBoxAgent@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//protected: static class hkpCollisionAgent * hkpSphereBoxAgent::createBoxSphereAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("?createBoxSphereAgent@hkpSphereBoxAgent@@KAPAVhkpCollisionAgent@@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//protected: static class hkpCollisionAgent * hkpSphereBoxAgent::createSphereBoxAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("?createSphereBoxAgent@hkpSphereBoxAgent@@KAPAVhkpCollisionAgent@@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//public: virtual void hkpSphereBoxAgent::cleanup(class hkpConstraintOwner &)
//{
//    mangled_ppc("?cleanup@hkpSphereBoxAgent@@UAAXAAVhkpConstraintOwner@@@Z");
//};

//public: virtual void hkpSphereBoxAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollision@hkpSphereBoxAgent@@UAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: virtual void hkpSphereBoxAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?getClosestPoints@hkpSphereBoxAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSphereBoxAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?staticGetClosestPoints@hkpSphereBoxAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSphereBoxAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?staticGetPenetrations@hkpSphereBoxAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: virtual void hkpSphereBoxAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?getPenetrations@hkpSphereBoxAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//protected: hkpSphereBoxAgent::hkpSphereBoxAgent(class hkpContactMgr *)
//{
//    mangled_ppc("??0hkpSphereBoxAgent@@IAA@PAVhkpContactMgr@@@Z");
//};

//merged_83FE8DA0
//{
//    mangled_ppc("merged_83FE8DA0");
//};

//public: virtual hkpSphereBoxAgent::~hkpSphereBoxAgent(void)
//{
//    mangled_ppc("??1hkpSphereBoxAgent@@UAA@XZ");
//};

//private: static class hkBool hkpSphereBoxAgent::getClosestPoint(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &)
//{
//    mangled_ppc("?getClosestPoint@hkpSphereBoxAgent@@CA?AVhkBool@@ABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkContactPoint@@@Z");
//};

//public: hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>(class hkpContactMgr *)
//{
//    mangled_ppc("??0?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@QAA@PAVhkpContactMgr@@@Z");
//};

//merged_83FE9220
//{
//    mangled_ppc("merged_83FE9220");
//};

//public: virtual hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::~hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>(void)
//{
//    mangled_ppc("??1?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@UAA@XZ");
//};

//public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?getPenetrations@?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: static void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?staticGetPenetrations@?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?getClosestPoints@?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?staticGetClosestPoints@?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::staticLinearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *)
//{
//    mangled_ppc("?staticLinearCast@?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@SAXABVhkpCdBody@@0ABUhkpLinearCastCollisionInput@@AAVhkpCdPointCollector@@PAV4@@Z");
//};

//public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollision@?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@UAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereBoxAgent>::updateShapeCollectionFilter(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpConstraintOwner &)
//{
//    mangled_ppc("?updateShapeCollectionFilter@?$hkpSymmetricAgentLinearCast@VhkpSphereBoxAgent@@@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpConstraintOwner@@@Z");
//};

