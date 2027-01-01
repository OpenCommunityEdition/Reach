#define HK_LIBRARY_BUILD
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpSphereSphereAgent.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"

#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\SphereSphere\\hkpSphereSphereAgent.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpSphereSphereAgent::hkpSphereSphereAgent(hkpContactMgr * manager)
    : hkpIterativeLinearCastAgent(manager), m_contactPointId(0xffff)
{
}

void hkpSphereSphereAgent::initAgentFunc(hkpCollisionDispatcher::AgentFuncs & funcs)
{
    funcs.m_createFunc = createSphereSphereAgent;
    funcs.m_getPenetrationsFunc = staticGetPenetrations;
    funcs.m_getClosestPointFunc = staticGetClosestPoints;
    funcs.m_linearCastFunc = staticLinearCast;
}

void hkpSphereSphereAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::AgentFuncs funcs;
    initAgentFunc(funcs);
    dispatcher->registerCollisionAgent(funcs, HK_SHAPE_SPHERE, HK_SHAPE_SPHERE);
}

void hkpSphereSphereAgent::registerAgent2(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::AgentFuncs funcs;
    initAgentFunc(funcs);
    dispatcher->registerCollisionAgent2(funcs, HK_SHAPE_SPHERE, HK_SHAPE_SPHERE);
}

hkpCollisionAgent * hkpSphereSphereAgent::createSphereSphereAgent(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr * manager)
{
    return new hkpSphereSphereAgent(manager);
}

void hkpSphereSphereAgent::cleanup(hkpConstraintOwner & owner)
{
    if (m_contactPointId != 0xffff)
    {
        m_contactMgr->removeContactPoint(m_contactPointId, owner);
        m_contactPointId = 0xffff;
    }
    delete this;
}

void hkpSphereSphereAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
    hkpSphereShape const * sphereA;
    hkVector4 const * posB;
    hkVector4 ab;
    {
#line 91
        HK_ASSERT2(0x5103c8d8, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
        HK_MONITOR_TIMER("TtSphereSphere");
        sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
        hkpSphereShape const * sphereB = static_cast<hkpSphereShape const *>(bodyB.getShape());
        hkVector4 const & posA = bodyA.getTransform().getTranslation();
        posB = &bodyB.getTransform().getTranslation();
        ab.setSub4(posA, *posB);
        float distSquared = ab.dot3(ab);
        float radius = sphereA->getRadius() + sphereB->getRadius() + input.getTolerance();
        if (distSquared < radius * radius)
        {
            hkpProcessCdPoint * point = output.reserveContactPoints(1);
            float distance;
            if (distSquared > 0.0f)
            {
                float invDist = hkMath::sqrtInverse(distSquared);
                point->m_contact.getSeparatingNormal().setMul4(invDist, ab);
                distance = distSquared * invDist - (sphereA->getRadius() + sphereB->getRadius());
            }
            else
            {
                point->m_contact.getSeparatingNormal() = hkTransform::getIdentity().getColumn(0);
                distance = -(sphereA->getRadius() + sphereB->getRadius());
            }
            point->m_contact.getPosition().setAddMul4(*posB, point->m_contact.getNormal(), sphereB->getRadius());
            point->m_contact.setDistance(distance);

            if (m_contactPointId == 0xffff)
                m_contactPointId = m_contactMgr->addContactPoint(bodyA, bodyB, input, output, HK_NULL, point->m_contact);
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
        else if (m_contactPointId != 0xffff)
        {
            m_contactMgr->removeContactPoint(m_contactPointId, *output.m_constraintOwner.val());
            m_contactPointId = 0xffff;
        }
        HK_MONITOR_TIMER("Et");
    }
}

hkBool hkpSphereSphereAgent::getClosestPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkContactPoint & point)
{
    hkpSphereShape const * sphereA;
    hkVector4 const * posB;
    hkVector4 ab;
    {
        sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
        hkpSphereShape const * sphereB = static_cast<hkpSphereShape const *>(bodyB.getShape());
        hkVector4 const & posA = bodyA.getTransform().getTranslation();
        posB = &bodyB.getTransform().getTranslation();
        ab.setSub4(posA, *posB);
        float distSquared = ab.dot3(ab);
        float radius = sphereA->getRadius() + sphereB->getRadius() + input.getTolerance();
        if (distSquared < radius * radius)
        {
            float distance;
            if (distSquared > 0.0f)
            {
                float invDist = hkMath::sqrtInverse(distSquared);
                point.getSeparatingNormal().setMul4(invDist, ab);
                distance = distSquared * invDist;
            }
            else
            {
                distance = 0.0f;
                point.setNormal(hkTransform::getIdentity().getColumn(0));
            }
            distance -= sphereA->getRadius() + sphereB->getRadius();
            point.getPosition().setAddMul4(*posB, point.getNormal(), sphereB->getRadius());
            point.setDistance(distance);
            return true;
        }
        return false;
    }
}

void hkpSphereSphereAgent::getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereSphere");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPoint(bodyA, bodyB, input, point.m_contact))
        collector.addCdPoint(point);
    HK_MONITOR_TIMER("Et");
}

void hkpSphereSphereAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtSphereSphere");
    hkpCdPoint point(bodyA, bodyB);
    if (getClosestPoint(bodyA, bodyB, input, point.m_contact))
        collector.addCdPoint(point);
    HK_MONITOR_TIMER("Et");
}

void hkpSphereSphereAgent::getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    staticGetPenetrations(bodyA, bodyB, input, collector);
}

void hkpSphereSphereAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const &, hkpCdBodyPairCollector & collector)
{
    hkpSphereShape const * sphereA;
    hkVector4 const * posB;
    hkVector4 ab;
    {
        HK_MONITOR_TIMER("TtSphereSphere");
        sphereA = static_cast<hkpSphereShape const *>(bodyA.getShape());
        hkpSphereShape const * sphereB = static_cast<hkpSphereShape const *>(bodyB.getShape());
        hkVector4 const & posA = bodyA.getTransform().getTranslation();
        posB = &bodyB.getTransform().getTranslation();
        ab.setSub4(*posB, posA);
        float distSquared = ab.dot3(ab);
        float radius = sphereA->getRadius() + sphereB->getRadius();
        if (distSquared < radius * radius)
            collector.addCdBodyPair(bodyA, bodyB);
        HK_MONITOR_TIMER("Et");
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSphereSphereAgent::`RTTI Complete Object Locator'; // "??_R4hkpSphereSphereAgent@@6B@"
// hkpSphereSphereAgent::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSphereSphereAgent@@8"
// hkpSphereSphereAgent::`RTTI Base Class Array'; // "??_R2hkpSphereSphereAgent@@8"
// hkpSphereSphereAgent::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSphereSphereAgent@@8"
// class hkpSphereSphereAgent::`RTTI Type Descriptor'; // "??_R0?AVhkpSphereSphereAgent@@@8"

// public: static void hkpSphereSphereAgent::initAgentFunc(struct hkpCollisionDispatcher::AgentFuncs &);
// public: static void hkpSphereSphereAgent::registerAgent(class hkpCollisionDispatcher *);
// public: static void hkpSphereSphereAgent::registerAgent2(class hkpCollisionDispatcher *);
// protected: static class hkpCollisionAgent * hkpSphereSphereAgent::createSphereSphereAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// public: virtual void hkpSphereSphereAgent::cleanup(class hkpConstraintOwner &);
// public: virtual void hkpSphereSphereAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);
// public: virtual void hkpSphereSphereAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSphereSphereAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: virtual void hkpSphereSphereAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: static void hkpSphereSphereAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// private: hkpSphereSphereAgent::hkpSphereSphereAgent(class hkpContactMgr *);
// merged_83FEC5E8;
// public: virtual hkpSphereSphereAgent::~hkpSphereSphereAgent(void);
// private: static class hkBool hkpSphereSphereAgent::getClosestPoint(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &);

//public: static void hkpSphereSphereAgent::initAgentFunc(struct hkpCollisionDispatcher::AgentFuncs &)
//{
//    mangled_ppc("?initAgentFunc@hkpSphereSphereAgent@@SAXAAUAgentFuncs@hkpCollisionDispatcher@@@Z");
//};

//public: static void hkpSphereSphereAgent::registerAgent(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent@hkpSphereSphereAgent@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//public: static void hkpSphereSphereAgent::registerAgent2(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent2@hkpSphereSphereAgent@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//protected: static class hkpCollisionAgent * hkpSphereSphereAgent::createSphereSphereAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("?createSphereSphereAgent@hkpSphereSphereAgent@@KAPAVhkpCollisionAgent@@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//public: virtual void hkpSphereSphereAgent::cleanup(class hkpConstraintOwner &)
//{
//    mangled_ppc("?cleanup@hkpSphereSphereAgent@@UAAXAAVhkpConstraintOwner@@@Z");
//};

//public: virtual void hkpSphereSphereAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollision@hkpSphereSphereAgent@@UAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: virtual void hkpSphereSphereAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?getClosestPoints@hkpSphereSphereAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSphereSphereAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?staticGetClosestPoints@hkpSphereSphereAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: virtual void hkpSphereSphereAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?getPenetrations@hkpSphereSphereAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: static void hkpSphereSphereAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?staticGetPenetrations@hkpSphereSphereAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//private: hkpSphereSphereAgent::hkpSphereSphereAgent(class hkpContactMgr *)
//{
//    mangled_ppc("??0hkpSphereSphereAgent@@AAA@PAVhkpContactMgr@@@Z");
//};

//merged_83FEC5E8
//{
//    mangled_ppc("merged_83FEC5E8");
//};

//public: virtual hkpSphereSphereAgent::~hkpSphereSphereAgent(void)
//{
//    mangled_ppc("??1hkpSphereSphereAgent@@UAA@XZ");
//};

//private: static class hkBool hkpSphereSphereAgent::getClosestPoint(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkContactPoint &)
//{
//    mangled_ppc("?getClosestPoint@hkpSphereSphereAgent@@CA?AVhkBool@@ABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkContactPoint@@@Z");
//};

