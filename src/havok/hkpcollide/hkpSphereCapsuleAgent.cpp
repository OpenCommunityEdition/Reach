#define HK_LIBRARY_BUILD
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpSphereCapsuleAgent.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkLineSegmentUtil.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCapsuleShapeClass.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCastInline.h"

#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\SphereCapsule\\hkpSphereCapsuleAgent.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpSphereCapsuleAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpSphereCapsuleAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createCapsuleSphereAgent;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = false;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_CAPSULE, HK_SHAPE_SPHERE);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createSphereCapsuleAgent;
        funcs.m_getPenetrationsFunc = hkpSphereCapsuleAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpSphereCapsuleAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpSphereCapsuleAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = false;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_SPHERE, HK_SHAPE_CAPSULE);
    }
}

hkpSphereCapsuleAgent::hkpSphereCapsuleAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr * manager)
    : hkpIterativeLinearCastAgent(manager), m_contactPointId(0xffff)
{
}

hkpCollisionAgent * hkpSphereCapsuleAgent::createCapsuleSphereAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * manager)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgentLinearCast<hkpSphereCapsuleAgent>(bodyA, bodyB, input, manager);
    return agent;
}

hkpCollisionAgent * hkpSphereCapsuleAgent::createSphereCapsuleAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * manager)
{
    return new hkpSphereCapsuleAgent(bodyA, bodyB, input, manager);
}

void hkpSphereCapsuleAgent::cleanup(hkpConstraintOwner & owner)
{
    if (m_contactPointId != 0xffff)
        m_contactMgr->removeContactPoint(m_contactPointId, owner);
    delete this;
}

void hkpSphereCapsuleAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    staticGetPenetrations(bodyA, bodyB, input, collector);
}

hkpSphereCapsuleAgent::ClosestPointResult hkpSphereCapsuleAgent::getClosestPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkContactPoint & point)
{
    return getClosestPointInl(bodyA, bodyB, input, point);
}

hkpSphereCapsuleAgent::ClosestPointResult hkpSphereCapsuleAgent::getClosestPointInl(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkContactPoint & point)
{
    hkpSphereShape const * sphereA;
    float maxDist;
    hkVector4 const * position;
    float distSquared;
    hkVector4 vertices[2];
    {
        float actualDistance;
        {
            sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
            hkpCapsuleShape const * shapeCapsule = static_cast<hkpCapsuleShape const *>(bodyB.getShape());
            position = &bodyA.getTransform().getTranslation();
            hkVector4Util::transformPoints(bodyB.getTransform(), shapeCapsule->getVertices(), 2, vertices);
            hkLineSegmentUtil::ClosestPointLineSegResult result;
            hkLineSegmentUtil::closestPointLineSeg(*position, vertices[0], vertices[1], result);
            hkVector4 diff;
            diff.setSub4(*position, result.m_point);
            float sumRadii = sphereA->getRadius() + shapeCapsule->getRadius();
            maxDist = sumRadii + input.getTolerance();
            distSquared = diff.lengthSquared3();
            if (distSquared >= maxDist * maxDist)
                return POINT_MISS;

            if (distSquared > 0.0f)
            {
                actualDistance = hkMath::sqrt(distSquared);
                point.getSeparatingNormal() = diff;
            }
            else
            {
                actualDistance = 0.0f;
                hkVector4 axis;
                axis.setSub4(vertices[1], vertices[0]);
                hkVector4Util::calculatePerpendicularVector(axis, point.getSeparatingNormal());
            }
            point.getSeparatingNormal().normalize3();
            point.getPosition().setAddMul4(*position, point.getNormal(), shapeCapsule->getRadius() - actualDistance);
            point.setDistance(actualDistance - sumRadii);
            return POINT_HIT;
        }
    }
}

void hkpSphereCapsuleAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereCapsule");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPointInl(bodyA, bodyB, input, point.m_contact))
        collector.addCdPoint(point);
    HK_MONITOR_TIMER("Et");
}

void hkpSphereCapsuleAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereCapsule");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPointInl(bodyA, bodyB, input, point.m_contact))
        collector.addCdPoint(point);
    HK_MONITOR_TIMER("Et");
}

void hkpSphereCapsuleAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const &, hkpCdBodyPairCollector & collector)
{
    hkpSphereShape const * sphereA;
    float maxDist;
    hkVector4 const * position;
    float distSquared;
    hkVector4 vertices[2];
    {
        HK_MONITOR_TIMER("TtSphereCapsule");
        sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
        hkpCapsuleShape const * shapeCapsule = static_cast<hkpCapsuleShape const *>(bodyB.getShape());
        position = &bodyA.getTransform().getTranslation();
        hkVector4Util::transformPoints(bodyB.getTransform(), shapeCapsule->getVertices(), 2, vertices);
        hkLineSegmentUtil::ClosestPointLineSegResult result;
        hkLineSegmentUtil::closestPointLineSeg(*position, vertices[0], vertices[1], result);
        hkVector4 diff;
        diff.setSub4(result.m_point, *position);
        float sumRadii = sphereA->getRadius() + shapeCapsule->getRadius();
        maxDist = sumRadii;
        distSquared = diff.lengthSquared3();
        if (distSquared < maxDist * maxDist)
            collector.addCdBodyPair(bodyA, bodyB);
        HK_MONITOR_TIMER("Et");
    }
}

void hkpSphereCapsuleAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 125
    HK_ASSERT2(0x1beb1a11, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    HK_MONITOR_TIMER("TtSphereCapsule");
    hkpProcessCdPoint * point = output.reserveContactPoints(1);
    if (getClosestPointInl(bodyA, bodyB, input, point->m_contact))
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

// const hkpSphereCapsuleAgent::`RTTI Complete Object Locator'; // "??_R4hkpSphereCapsuleAgent@@6B@"
// hkpSphereCapsuleAgent::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSphereCapsuleAgent@@8"
// hkpSphereCapsuleAgent::`RTTI Base Class Array'; // "??_R2hkpSphereCapsuleAgent@@8"
// hkpSphereCapsuleAgent::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSphereCapsuleAgent@@8"
// const hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::`RTTI Complete Object Locator'; // "??_R4?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@6B@"
// hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@8"
// hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::`RTTI Base Class Array'; // "??_R2?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@8"
// hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@8"
// class hkpSphereCapsuleAgent::`RTTI Type Descriptor'; // "??_R0?AVhkpSphereCapsuleAgent@@@8"
// class hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::`RTTI Type Descriptor'; // "??_R0?AV?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@@8"

// public: static void hkpSphereCapsuleAgent::registerAgent(class hkpCollisionDispatcher *);
// protected: static class hkpCollisionAgent * hkpSphereCapsuleAgent::createCapsuleSphereAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// protected: static class hkpCollisionAgent * hkpSphereCapsuleAgent::createSphereCapsuleAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// public: virtual void hkpSphereCapsuleAgent::cleanup(class hkpConstraintOwner &);
// protected: static enum hkpSphereCapsuleAgent::ClosestPointResult hkpSphereCapsuleAgent::getClosestPoint(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &);
// public: virtual void hkpSphereCapsuleAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSphereCapsuleAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSphereCapsuleAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: virtual void hkpSphereCapsuleAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// protected: hkpSphereCapsuleAgent::hkpSphereCapsuleAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// merged_83FEB240;
// public: virtual hkpSphereCapsuleAgent::~hkpSphereCapsuleAgent(void);
// private: static enum hkpSphereCapsuleAgent::ClosestPointResult hkpSphereCapsuleAgent::getClosestPointInl(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &);
// public: virtual void hkpSphereCapsuleAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);
// public: hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: static void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::staticLinearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *);
// public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);
// public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::updateShapeCollectionFilter(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpConstraintOwner &);
// merged_83FEBB00;
// public: virtual hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::~hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>(void);

//public: static void hkpSphereCapsuleAgent::registerAgent(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent@hkpSphereCapsuleAgent@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//protected: static class hkpCollisionAgent * hkpSphereCapsuleAgent::createCapsuleSphereAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("?createCapsuleSphereAgent@hkpSphereCapsuleAgent@@KAPAVhkpCollisionAgent@@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//protected: static class hkpCollisionAgent * hkpSphereCapsuleAgent::createSphereCapsuleAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("?createSphereCapsuleAgent@hkpSphereCapsuleAgent@@KAPAVhkpCollisionAgent@@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//public: virtual void hkpSphereCapsuleAgent::cleanup(class hkpConstraintOwner &)
//{
//    mangled_ppc("?cleanup@hkpSphereCapsuleAgent@@UAAXAAVhkpConstraintOwner@@@Z");
//};

//protected: static enum hkpSphereCapsuleAgent::ClosestPointResult hkpSphereCapsuleAgent::getClosestPoint(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &)
//{
//    mangled_ppc("?getClosestPoint@hkpSphereCapsuleAgent@@KA?AW4ClosestPointResult@1@ABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkContactPoint@@@Z");
//};

//public: virtual void hkpSphereCapsuleAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?getClosestPoints@hkpSphereCapsuleAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSphereCapsuleAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?staticGetClosestPoints@hkpSphereCapsuleAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSphereCapsuleAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?staticGetPenetrations@hkpSphereCapsuleAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: virtual void hkpSphereCapsuleAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?getPenetrations@hkpSphereCapsuleAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//protected: hkpSphereCapsuleAgent::hkpSphereCapsuleAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("??0hkpSphereCapsuleAgent@@IAA@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//merged_83FEB240
//{
//    mangled_ppc("merged_83FEB240");
//};

//public: virtual hkpSphereCapsuleAgent::~hkpSphereCapsuleAgent(void)
//{
//    mangled_ppc("??1hkpSphereCapsuleAgent@@UAA@XZ");
//};

//private: static enum hkpSphereCapsuleAgent::ClosestPointResult hkpSphereCapsuleAgent::getClosestPointInl(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &)
//{
//    mangled_ppc("?getClosestPointInl@hkpSphereCapsuleAgent@@CA?AW4ClosestPointResult@1@ABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkContactPoint@@@Z");
//};

//public: virtual void hkpSphereCapsuleAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollision@hkpSphereCapsuleAgent@@UAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("??0?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@QAA@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?getPenetrations@?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: static void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?staticGetPenetrations@?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?getClosestPoints@?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?staticGetClosestPoints@?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::staticLinearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *)
//{
//    mangled_ppc("?staticLinearCast@?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@SAXABVhkpCdBody@@0ABUhkpLinearCastCollisionInput@@AAVhkpCdPointCollector@@PAV4@@Z");
//};

//public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollision@?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@UAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: virtual void hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::updateShapeCollectionFilter(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpConstraintOwner &)
//{
//    mangled_ppc("?updateShapeCollectionFilter@?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpConstraintOwner@@@Z");
//};

//merged_83FEBB00
//{
//    mangled_ppc("merged_83FEBB00");
//};

//public: virtual hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>::~hkpSymmetricAgentLinearCast<class hkpSphereCapsuleAgent>(void)
//{
//    mangled_ppc("??1?$hkpSymmetricAgentLinearCast@VhkpSphereCapsuleAgent@@@@UAA@XZ");
//};

