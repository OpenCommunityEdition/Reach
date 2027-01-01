#define HK_LIBRARY_BUILD
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpCapsuleCapsuleAgent.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkbase/hkLineSegmentUtil.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCapsuleShapeClass.h"
#include "havok/hkpcollide/hkpCollideCapsuleUtil.h"

#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\CapsuleCapsule\\hkpCapsuleCapsuleAgent.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpCapsuleCapsuleAgent::hkpCapsuleCapsuleAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr * manager)
    : hkpIterativeLinearCastAgent(manager)
{
    m_contactPointId[0] = 0xffff;
    m_contactPointId[1] = 0xffff;
    m_contactPointId[2] = 0xffff;
}

hkpCollisionAgent * hkpCapsuleCapsuleAgent::createCapsuleCapsuleAgent(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpContactMgr * manager)
{
    return new hkpCapsuleCapsuleAgent(a, b, input, manager);
}

void hkpCapsuleCapsuleAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::AgentFuncs funcs;
    funcs.m_createFunc = createCapsuleCapsuleAgent;
    funcs.m_getPenetrationsFunc = staticGetPenetrations;
    funcs.m_getClosestPointFunc = staticGetClosestPoints;
    funcs.m_linearCastFunc = staticLinearCast;
    funcs.m_isFlipped = false;
    funcs.m_isPredictive = false;
    dispatcher->registerCollisionAgent(funcs, HK_SHAPE_CAPSULE, HK_SHAPE_CAPSULE);
}

void hkpCapsuleCapsuleAgent::cleanup(hkpConstraintOwner & owner)
{
    for (int i = 0; i < 3; ++i)
    {
        if (m_contactPointId[i] != 0xffff)
            m_contactMgr->removeContactPoint(m_contactPointId[i], owner);
    }
    delete this;
}

void getThreeClosestPointsInl(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkContactPoint * points)
{
    hkVector4 verticesA[2], verticesB[2];
    {
        float tolerance = input.getTolerance();
        points[0].setDistance(tolerance);
        points[1].setDistance(tolerance);
        points[2].setDistance(tolerance);
        hkpCapsuleShape const * capA = static_cast<hkpCapsuleShape const *>(bodyA.getShape());
        hkpCapsuleShape const * capB = static_cast<hkpCapsuleShape const *>(bodyB.getShape());
        hkVector4Util::transformPoints(bodyA.getTransform(), capA->getVertices(), 2, verticesA);
        hkVector4Util::transformPoints(bodyB.getTransform(), capB->getVertices(), 2, verticesB);
        hkCollideCapsuleUtilManifoldCapsVsCaps(verticesA, capA->getRadius(), verticesB, capB->getRadius(), points);
    }
}

hkResult getClosestPointInternal(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkContactPoint & point)
{
    hkVector4 verticesA[2], verticesB[2];
    {
        hkpCapsuleShape const * capA = static_cast<hkpCapsuleShape const *>(bodyA.getShape());
        hkpCapsuleShape const * capB = static_cast<hkpCapsuleShape const *>(bodyB.getShape());
        hkVector4Util::transformPoints(bodyA.getTransform(), capA->getVertices(), 2, verticesA);
        hkVector4Util::transformPoints(bodyB.getTransform(), capB->getVertices(), 2, verticesB);
        return hkCollideCapsuleUtilClostestPointCapsVsCaps(verticesA, capA->getRadius(), verticesB, capB->getRadius(), input.getTolerance(), point);
    }
}

void hkpCapsuleCapsuleAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtCapsCaps");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPointInternal(bodyA, bodyB, input, point.m_contact) == HK_SUCCESS)
        collector.addCdPoint(point);
    HK_MONITOR_TIMER("Et");
}

void hkpCapsuleCapsuleAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtCapsCaps");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPointInternal(bodyA, bodyB, input, point.m_contact) == HK_SUCCESS)
        collector.addCdPoint(point);
    HK_MONITOR_TIMER("Et");
}

void hkpCapsuleCapsuleAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    staticGetPenetrations(bodyA, bodyB, input, collector);
}

void hkpCapsuleCapsuleAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const &, hkpCdBodyPairCollector & collector)
{
    hkVector4 edgeB;
    {
        hkVector4 verticesA[2], edgeA, verticesB[2];
        {
            HK_MONITOR_TIMER("TtCapsCaps");
            hkpCapsuleShape const * capA = static_cast<hkpCapsuleShape const *>(bodyA.getShape());
            hkpCapsuleShape const * shapeCapsule = static_cast<hkpCapsuleShape const *>(bodyB.getShape());
            hkVector4Util::transformPoints(bodyA.getTransform(), capA->getVertices(), 2, verticesA);
            hkVector4Util::transformPoints(bodyB.getTransform(), shapeCapsule->getVertices(), 2, verticesB);
            edgeA.setSub4(verticesA[1], verticesA[0]);
            edgeB.setSub4(verticesB[1], verticesB[0]);
            hkLineSegmentUtil::ClosestLineSegLineSegResult result;
            hkLineSegmentUtil::closestLineSegLineSeg(verticesA[0], edgeA, verticesB[0], edgeB, result);
            float sumRadii = capA->getRadius() + shapeCapsule->getRadius();
            if (result.m_distanceSquared < sumRadii * sumRadii)
                collector.addCdBodyPair(bodyA, bodyB);
            HK_MONITOR_TIMER("Et");
        }
    }
}

void hkpCapsuleCapsuleAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 99
    HK_ASSERT2(0x16962f6f, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    HK_MONITOR_TIMER("TtCapsCaps");
    hkContactPoint points[3];
    getThreeClosestPointsInl(bodyA, bodyB, input, points);
    for (int i = 0; i < 3; ++i)
    {
        if (points[i].getDistance() < input.getTolerance())
        {
            if (m_contactPointId[i] == 0xffff)
                m_contactPointId[i] = m_contactMgr->addContactPoint(bodyA, bodyB, input, output, HK_NULL, points[i]);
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

/* ---------- reverse engineering */

// const hkpCapsuleCapsuleAgent::`RTTI Complete Object Locator'; // "??_R4hkpCapsuleCapsuleAgent@@6B@"
// hkpCapsuleCapsuleAgent::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpCapsuleCapsuleAgent@@8"
// hkpCapsuleCapsuleAgent::`RTTI Base Class Array'; // "??_R2hkpCapsuleCapsuleAgent@@8"
// hkpCapsuleCapsuleAgent::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpCapsuleCapsuleAgent@@8"
// class hkpCapsuleCapsuleAgent::`RTTI Type Descriptor'; // "??_R0?AVhkpCapsuleCapsuleAgent@@@8"

// protected: static class hkpCollisionAgent * hkpCapsuleCapsuleAgent::createCapsuleCapsuleAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// public: static void hkpCapsuleCapsuleAgent::registerAgent(class hkpCollisionDispatcher *);
// public: virtual void hkpCapsuleCapsuleAgent::cleanup(class hkpConstraintOwner &);
// void getThreeClosestPointsInl(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint *);
// public: virtual void hkpCapsuleCapsuleAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// enum hkResult getClosestPointInternal(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &);
// public: static void hkpCapsuleCapsuleAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpCapsuleCapsuleAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: virtual void hkpCapsuleCapsuleAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// protected: hkpCapsuleCapsuleAgent::hkpCapsuleCapsuleAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// merged_83FE7FE8;
// public: virtual hkpCapsuleCapsuleAgent::~hkpCapsuleCapsuleAgent(void);
// public: virtual void hkpCapsuleCapsuleAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);

//protected: static class hkpCollisionAgent * hkpCapsuleCapsuleAgent::createCapsuleCapsuleAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("?createCapsuleCapsuleAgent@hkpCapsuleCapsuleAgent@@KAPAVhkpCollisionAgent@@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//public: static void hkpCapsuleCapsuleAgent::registerAgent(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent@hkpCapsuleCapsuleAgent@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//public: virtual void hkpCapsuleCapsuleAgent::cleanup(class hkpConstraintOwner &)
//{
//    mangled_ppc("?cleanup@hkpCapsuleCapsuleAgent@@UAAXAAVhkpConstraintOwner@@@Z");
//};

//void getThreeClosestPointsInl(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint *)
//{
//    mangled_ppc("?getThreeClosestPointsInl@@YAXABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkContactPoint@@@Z");
//};

//public: virtual void hkpCapsuleCapsuleAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?getClosestPoints@hkpCapsuleCapsuleAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//enum hkResult getClosestPointInternal(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &)
//{
//    mangled_ppc("?getClosestPointInternal@@YA?AW4hkResult@@ABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkContactPoint@@@Z");
//};

//public: static void hkpCapsuleCapsuleAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?staticGetClosestPoints@hkpCapsuleCapsuleAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpCapsuleCapsuleAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?staticGetPenetrations@hkpCapsuleCapsuleAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: virtual void hkpCapsuleCapsuleAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?getPenetrations@hkpCapsuleCapsuleAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//protected: hkpCapsuleCapsuleAgent::hkpCapsuleCapsuleAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("??0hkpCapsuleCapsuleAgent@@IAA@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//merged_83FE7FE8
//{
//    mangled_ppc("merged_83FE7FE8");
//};

//public: virtual hkpCapsuleCapsuleAgent::~hkpCapsuleCapsuleAgent(void)
//{
//    mangled_ppc("??1hkpCapsuleCapsuleAgent@@UAA@XZ");
//};

//public: virtual void hkpCapsuleCapsuleAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollision@hkpCapsuleCapsuleAgent@@UAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

