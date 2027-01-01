/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkError.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpBoxShapeClass.h"
#include "havok/hkpcollide/hkpBoxBoxCollisionDetection.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpGskfAgent.h"

#include "havok\hkpcollide\hkpBoxBoxAgent.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\BoxBox\\hkpBoxBoxAgent.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkBool hkpBoxBoxAgent::m_attemptToFindAllEdges = false;

void hkpBoxBoxAgent::initAgentFunc(hkpCollisionDispatcher::AgentFuncs & funcs)
{
    funcs.m_createFunc = createBoxBoxAgent;
    funcs.m_getPenetrationsFunc = staticGetPenetrations;
    funcs.m_getClosestPointFunc = staticGetClosestPoints;
    funcs.m_linearCastFunc = staticLinearCast;
    funcs.m_isFlipped = false;
    funcs.m_isPredictive = false;
}

void hkpBoxBoxAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::AgentFuncs funcs;
    initAgentFunc(funcs);
    dispatcher->registerCollisionAgent(funcs, HK_SHAPE_BOX, HK_SHAPE_BOX);
}

hkpCollisionAgent * hkpBoxBoxAgent::createBoxBoxAgent(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpBoxShape const * aShape = static_cast<hkpBoxShape const *>(a.getShape());
    hkpBoxShape const * bBox = static_cast<hkpBoxShape const *>(b.getShape());
    hkVector4 const & extentA = aShape->getHalfExtents();
    hkVector4 const & halfB = bBox->getHalfExtents();
    if (input.m_tolerance >= extentA(3) * 1.999f || input.m_tolerance >= halfB(3) * 1.999f)
    {
        return hkpGskfAgent::createGskfAgent(a, b, input, mgr);
    }
    else
    {
        hkpBoxBoxAgent * agent = new hkpBoxBoxAgent(mgr);
        return agent;
    }
}

void hkpBoxBoxAgent::cleanup(hkpConstraintOwner & owner)
{
    for (int i = 0; i < m_manifold.getNumPoints(); ++i)
    {
        m_contactMgr->removeContactPoint(m_manifold[i].m_contactPointId, owner);
    }
    delete this;
}

void hkpBoxBoxAgent::processCollision(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
    hkVector4 const * halfB;
    {
#line 98
        HK_ASSERT2(0x3b792884, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
        HK_MONITOR_TIMER("TtBoxBox");
        hkpBoxShape const * aShape = static_cast<hkpBoxShape const *>(a.getShape());
        hkpBoxShape const * shapeBPtr = static_cast<hkpBoxShape const *>(b.getShape());
        hkVector4 const & boxExtentsA = aShape->getHalfExtents();
        halfB = &shapeBPtr->getHalfExtents();

        hkVector4 radiusAVec, radiusB4, extentsWithRadiusA, halfExtentsBRadius;
        radiusAVec.setAll3(aShape->getRadius());
        extentsWithRadiusA.setAdd4(boxExtentsA, radiusAVec);
        radiusB4.setAll3(shapeBPtr->getRadius());
        halfExtentsBRadius.setAdd4(*halfB, radiusB4);
        hkTransform transformBtoA;
        transformBtoA.setMulInverseMul(a.getTransform(), b.getTransform());
        hkpBoxBoxCollisionDetection boxDetector(a, b, &input, m_contactMgr, &output, transformBtoA, a.getTransform(), extentsWithRadiusA, b.getTransform(), halfExtentsBRadius, input.getTolerance());
        boxDetector.calcManifold(m_manifold);
        HK_MONITOR_TIMER("Et");
    }
}

void hkpBoxBoxAgent::staticGetClosestPoints(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER("TtBoxBox");
    hkpBoxShape const * shapeAPtr = static_cast<hkpBoxShape const *>(a.getShape());
    hkpBoxShape const * shapeBPtr = static_cast<hkpBoxShape const *>(b.getShape());
    hkVector4 radiusAVec, radiusB4, expandedHalfExtentsA, halfExtentsBExpanded;
    radiusAVec.setAll3(shapeAPtr->getRadius());
    expandedHalfExtentsA.setAdd4(shapeAPtr->getHalfExtents(), radiusAVec);
    radiusB4.setAll3(shapeBPtr->getRadius());
    halfExtentsBExpanded.setAdd4(shapeBPtr->getHalfExtents(), radiusB4);
    hkTransform transformBtoA;
    transformBtoA.setMulInverseMul(a.getTransform(), b.getTransform());
    hkpBoxBoxCollisionDetection boxDetector(a, b, HK_NULL, HK_NULL, HK_NULL, transformBtoA, a.getTransform(), expandedHalfExtentsA, b.getTransform(), halfExtentsBExpanded, input.getTolerance());
    hkpCdPoint pointA(a, b);
    hkBool contactFound = boxDetector.calculateClosestPoint(pointA.m_contact);
    if (contactFound)
    {
        collector.addCdPoint(pointA);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpBoxBoxAgent::getClosestPoints(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    staticGetClosestPoints(a, b, input, collector);
}

void hkpBoxBoxAgent::staticGetPenetrations(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER("TtBoxBox");
    hkpBoxShape const * aShape = static_cast<hkpBoxShape const *>(a.getShape());
    hkpBoxShape const * shapeBPtr = static_cast<hkpBoxShape const *>(b.getShape());
    hkVector4 radiusAVec, radiusB4, extentsWithRadiusA, halfExtentsBRadius;
    radiusAVec.setAll3(aShape->getRadius());
    extentsWithRadiusA.setAdd4(aShape->getHalfExtents(), radiusAVec);
    radiusB4.setAll3(shapeBPtr->getRadius());
    halfExtentsBRadius.setAdd4(shapeBPtr->getHalfExtents(), radiusB4);
    hkTransform transformBtoA;
    transformBtoA.setMulInverseMul(a.getTransform(), b.getTransform());
    hkpBoxBoxCollisionDetection boxDetector(a, b, HK_NULL, HK_NULL, HK_NULL, transformBtoA, a.getTransform(), extentsWithRadiusA, b.getTransform(), halfExtentsBRadius, input.getTolerance());
    if (boxDetector.getPenetrations())
    {
        collector.addCdBodyPair(a, b);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpBoxBoxAgent::getPenetrations(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    staticGetPenetrations(a, b, input, collector);
}

hkpBoxBoxAgent::hkpBoxBoxAgent(hkpContactMgr * mgr)
    : hkpIterativeLinearCastAgent(mgr)
{
}

hkpFeatureContactPoint & hkpBoxBoxManifold::operator[](int index)
{
    return m_contactPoints[index];
}

hkBool hkpBoxBoxCollisionDetection::getPenetrations()
{
    initWorkVariables();
    return HK_SUCCESS == checkIntersection(m_tolerance);
}

void hkpBoxBoxCollisionDetection::initWorkVariables() const
{
    m_translationA = m_aTb.getTranslation();
    m_translationB._setRotatedInverseDir(m_aTb.getRotation(), m_translationA);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpBoxBoxAgent::`RTTI Complete Object Locator'; // "??_R4hkpBoxBoxAgent@@6B@"
// hkpBoxBoxAgent::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpBoxBoxAgent@@8"
// hkpBoxBoxAgent::`RTTI Base Class Array'; // "??_R2hkpBoxBoxAgent@@8"
// hkpBoxBoxAgent::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpBoxBoxAgent@@8"
// class hkpBoxBoxAgent::`RTTI Type Descriptor'; // "??_R0?AVhkpBoxBoxAgent@@@8"
// protected: static class hkBool hkpBoxBoxAgent::m_attemptToFindAllEdges; // "?m_attemptToFindAllEdges@hkpBoxBoxAgent@@1VhkBool@@A"

// public: static void hkpBoxBoxAgent::initAgentFunc(struct hkpCollisionDispatcher::AgentFuncs &);
// public: static void hkpBoxBoxAgent::registerAgent(class hkpCollisionDispatcher *);
// protected: static class hkpCollisionAgent * hkpBoxBoxAgent::createBoxBoxAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// public: virtual void hkpBoxBoxAgent::cleanup(class hkpConstraintOwner &);
// public: virtual void hkpBoxBoxAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);
// public: static void hkpBoxBoxAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: virtual void hkpBoxBoxAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpBoxBoxAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: virtual void hkpBoxBoxAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// protected: hkpBoxBoxAgent::hkpBoxBoxAgent(class hkpContactMgr *);
// merged_83FED2A8;
// public: virtual hkpBoxBoxAgent::~hkpBoxBoxAgent(void);
// public: class hkpFeatureContactPoint & hkpBoxBoxManifold::operator[](int);
// public: class hkBool hkpBoxBoxCollisionDetection::getPenetrations(void);
// protected: void hkpBoxBoxCollisionDetection::initWorkVariables(void) const;

//public: static void hkpBoxBoxAgent::initAgentFunc(struct hkpCollisionDispatcher::AgentFuncs &)
//{
//    mangled_ppc("?initAgentFunc@hkpBoxBoxAgent@@SAXAAUAgentFuncs@hkpCollisionDispatcher@@@Z");
//};

//public: static void hkpBoxBoxAgent::registerAgent(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent@hkpBoxBoxAgent@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//protected: static class hkpCollisionAgent * hkpBoxBoxAgent::createBoxBoxAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("?createBoxBoxAgent@hkpBoxBoxAgent@@KAPAVhkpCollisionAgent@@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//public: virtual void hkpBoxBoxAgent::cleanup(class hkpConstraintOwner &)
//{
//    mangled_ppc("?cleanup@hkpBoxBoxAgent@@UAAXAAVhkpConstraintOwner@@@Z");
//};

//public: virtual void hkpBoxBoxAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollision@hkpBoxBoxAgent@@UAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: static void hkpBoxBoxAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?staticGetClosestPoints@hkpBoxBoxAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: virtual void hkpBoxBoxAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?getClosestPoints@hkpBoxBoxAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpBoxBoxAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?staticGetPenetrations@hkpBoxBoxAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: virtual void hkpBoxBoxAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?getPenetrations@hkpBoxBoxAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//protected: hkpBoxBoxAgent::hkpBoxBoxAgent(class hkpContactMgr *)
//{
//    mangled_ppc("??0hkpBoxBoxAgent@@IAA@PAVhkpContactMgr@@@Z");
//};

//merged_83FED2A8
//{
//    mangled_ppc("merged_83FED2A8");
//};

//public: virtual hkpBoxBoxAgent::~hkpBoxBoxAgent(void)
//{
//    mangled_ppc("??1hkpBoxBoxAgent@@UAA@XZ");
//};

//public: class hkpFeatureContactPoint & hkpBoxBoxManifold::operator[](int)
//{
//    mangled_ppc("??AhkpBoxBoxManifold@@QAAAAVhkpFeatureContactPoint@@H@Z");
//};

//public: class hkBool hkpBoxBoxCollisionDetection::getPenetrations(void)
//{
//    mangled_ppc("?getPenetrations@hkpBoxBoxCollisionDetection@@QAA?AVhkBool@@XZ");
//};

//protected: void hkpBoxBoxCollisionDetection::initWorkVariables(void) const
//{
//    mangled_ppc("?initWorkVariables@hkpBoxBoxCollisionDetection@@IBAXXZ");
//};

