/* ---------- headers */

#include "havok\hkpcollide\hkpNullAgent.h"

#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeType.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\Agent\\Util\\Null\\hkpNullAgent.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static hkpNullAgent hkNullAgentInstance;

/* ---------- public code */

hkpNullAgent::hkpNullAgent()
    : hkpCollisionAgent(HK_NULL)
{
}

void hkpNullAgent::staticGetClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const &, hkpCdPointCollector &)
{
    char const * typeA = hkGetShapeTypeName(bodyA.getShape()->getType());
    char const * typeB = hkGetShapeTypeName(bodyB.getShape()->getType());
#line 29
    HK_WARN_ONCE(0x3ad17e8b, "Have you called hkpAgentRegisterUtil::registerAllAgents?\nDo not know how to get closest points between " << typeA << " and " << typeB << " types.");
}

void hkpNullAgent::staticGetPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const &, hkpCdBodyPairCollector &)
{
    char const * typeA = hkGetShapeTypeName(bodyA.getShape()->getType());
    char const * typeB = hkGetShapeTypeName(bodyB.getShape()->getType());
#line 37
    HK_WARN_ONCE(0x3ad17e8c, "Have you called hkpAgentRegisterUtil::registerAllAgents?\nDo not know how to get penetrations for " << typeA << " and " << typeB << " types.");
}

void hkpNullAgent::staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *)
{
    char const * typeA = hkGetShapeTypeName(bodyA.getShape()->getType());
    char const * typeB = hkGetShapeTypeName(bodyB.getShape()->getType());
#line 45
    HK_WARN_ONCE(0x3ad17e8d, "Have you called hkpAgentRegisterUtil::registerAllAgents?\nDo not know how to make linear casting between " << typeA << " and " << typeB << " types.");
}

hkpCollisionAgent * hkpNullAgent::createNullAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const &, hkpContactMgr *)
{
    char const * typeA = hkGetShapeTypeName(bodyA.getShape()->getType());
    char const * typeB = hkGetShapeTypeName(bodyB.getShape()->getType());
#line 54
    HK_WARN_ONCE(0x3ad17e8a, "Have you called hkpAgentRegisterUtil::registerAllAgents?\nDo not know how to dispatch types " << typeA << " vs " << typeB);
    return &hkNullAgentInstance;
}

hkpNullAgent * hkpNullAgent::getNullAgent()
{
    return &hkNullAgentInstance;
}

// The shared fallback reports unsupported pairs at dispatch. It generates
// no contacts or query hits and owns no per-pair state to release.
void hkpNullAgent::getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &)
{
}

void hkpNullAgent::getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &)
{
}

void hkpNullAgent::linearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *)
{
}

void hkpNullAgent::processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &)
{
}

void hkpNullAgent::cleanup(hkpConstraintOwner &)
{
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpNullAgent::`RTTI Complete Object Locator'; // "??_R4hkpNullAgent@@6B@"
// hkpNullAgent::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpNullAgent@@8"
// hkpNullAgent::`RTTI Base Class Array'; // "??_R2hkpNullAgent@@8"
// hkpNullAgent::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpNullAgent@@8"
// class hkpNullAgent::`RTTI Type Descriptor'; // "??_R0?AVhkpNullAgent@@@8"

// public: hkpNullAgent::hkpNullAgent(void);
// public: static void hkpNullAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpNullAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: static void hkpNullAgent::staticLinearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *);
// public: static class hkpCollisionAgent * hkpNullAgent::createNullAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// public: static class hkpNullAgent * hkpNullAgent::getNullAgent(void);
// public: virtual void hkpNullAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: virtual void hkpNullAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: virtual void hkpNullAgent::linearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *);
// public: virtual void hkpNullAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);
// public: virtual void hkpNullAgent::cleanup(class hkpConstraintOwner &);
// merged_83FD98D8;
// public: virtual hkpNullAgent::~hkpNullAgent(void);
// void hkNullAgentInstance::`dynamic atexit destructor'(void);

//public: hkpNullAgent::hkpNullAgent(void)
//{
//    mangled_ppc("??0hkpNullAgent@@QAA@XZ");
//};

//public: static void hkpNullAgent::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?staticGetClosestPoints@hkpNullAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpNullAgent::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?staticGetPenetrations@hkpNullAgent@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: static void hkpNullAgent::staticLinearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *)
//{
//    mangled_ppc("?staticLinearCast@hkpNullAgent@@SAXABVhkpCdBody@@0ABUhkpLinearCastCollisionInput@@AAVhkpCdPointCollector@@PAV4@@Z");
//};

//public: static class hkpCollisionAgent * hkpNullAgent::createNullAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("?createNullAgent@hkpNullAgent@@SAPAVhkpCollisionAgent@@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//public: static class hkpNullAgent * hkpNullAgent::getNullAgent(void)
//{
//    mangled_ppc("?getNullAgent@hkpNullAgent@@SAPAV1@XZ");
//};

//public: virtual void hkpNullAgent::getPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?getPenetrations@hkpNullAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: virtual void hkpNullAgent::getClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?getClosestPoints@hkpNullAgent@@UAAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: virtual void hkpNullAgent::linearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *)
//{
//    mangled_ppc("?linearCast@hkpNullAgent@@UAAXABVhkpCdBody@@0ABUhkpLinearCastCollisionInput@@AAVhkpCdPointCollector@@PAV4@@Z");
//};

//public: virtual void hkpNullAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollision@hkpNullAgent@@UAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: virtual void hkpNullAgent::cleanup(class hkpConstraintOwner &)
//{
//    mangled_ppc("?cleanup@hkpNullAgent@@UAAXAAVhkpConstraintOwner@@@Z");
//};

//merged_83FD98D8
//{
//    mangled_ppc("merged_83FD98D8");
//};

//public: virtual hkpNullAgent::~hkpNullAgent(void)
//{
//    mangled_ppc("??1hkpNullAgent@@UAA@XZ");
//};

//void hkNullAgentInstance::`dynamic atexit destructor'(void)
//{
//    mangled_ppc("??__FhkNullAgentInstance@@YAXXZ");
//};

