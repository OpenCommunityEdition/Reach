/* ---------- headers */

#include "havok\hkpdynamics\hkpEntityEntityBroadPhaseListener.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorldAgentUtil.h"

hkpEntityEntityBroadPhaseListener::hkpEntityEntityBroadPhaseListener(hkpWorld * world)
    : m_world(world)
{
}

void hkpEntityEntityBroadPhaseListener::addCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    hkpLinkedCollidable * a = static_cast<hkpLinkedCollidable *>(pair.m_a->getOwner());
    hkpLinkedCollidable * b = static_cast<hkpLinkedCollidable *>(pair.m_b->getOwner());
    hkpProcessCollisionInput * input = const_cast<hkpProcessCollisionInput *>(m_world->getCollisionInput());
    hkpCollidableQualityType const qualityA = a->getQualityType();
    hkpCollidableQualityType const qualityOfB = b->getQualityType();
    unsigned char qualityIndex = input->m_dispatcher->getCollisionQualityIndex(qualityA, qualityOfB);
    if (qualityIndex == 0u)
    {
        return;
    }
    hkpCollisionQualityInfo const * collisionQualityInfo = input->m_dispatcher->getCollisionQualityInfo(qualityIndex);
    input->m_createPredictiveAgents = collisionQualityInfo->m_useContinuousPhysics;
    hkpRigidBody const * rbA = hkGetRigidBody(a);
    hkpRigidBody const * bodyB = hkGetRigidBody(b);
    if (rbA && bodyB && rbA->isFixedOrKeyframed() && bodyB->isFixedOrKeyframed())
    {
        char buffer[512];
        hkErrStream stream(buffer, sizeof(buffer));
        stream << "Creating an agent between two fixed or keyframed objects. Check the quality types.";
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xad16c0e6, buffer,
            ".\\World\\Util\\BroadPhase\\hkpEntityEntityBroadPhaseListener.cpp", 53);
    }
    hkpWorldAgentUtil::addAgent(a, b, *input);
}

void hkpEntityEntityBroadPhaseListener::removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    hkpLinkedCollidable * collA = static_cast<hkpLinkedCollidable *>(pair.m_a->getOwner());
    hkpLinkedCollidable * collB = static_cast<hkpLinkedCollidable *>(pair.m_b->getOwner());
    hkpAgentNnEntry * entry = hkAgentNnMachine_FindAgent(collA, collB);
    if (entry)
    {
        hkpWorldAgentUtil::removeAgent(entry);
    }
}

/* ---------- reverse engineering */

// const hkpEntityEntityBroadPhaseListener::`vftable'{for `hkpBroadPhaseListener'}; // "??_7hkpEntityEntityBroadPhaseListener@@6BhkpBroadPhaseListener@@@"
// const hkpEntityEntityBroadPhaseListener::`vftable'{for `hkReferencedObject'}; // "??_7hkpEntityEntityBroadPhaseListener@@6BhkReferencedObject@@@"
// const hkpEntityEntityBroadPhaseListener::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpEntityEntityBroadPhaseListener@@6BhkReferencedObject@@@"
// hkpEntityEntityBroadPhaseListener::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpEntityEntityBroadPhaseListener@@8"
// hkpEntityEntityBroadPhaseListener::`RTTI Base Class Array'; // "??_R2hkpEntityEntityBroadPhaseListener@@8"
// hkpEntityEntityBroadPhaseListener::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpEntityEntityBroadPhaseListener@@8"
// const hkpEntityEntityBroadPhaseListener::`RTTI Complete Object Locator'{for `hkpBroadPhaseListener'}; // "??_R4hkpEntityEntityBroadPhaseListener@@6BhkpBroadPhaseListener@@@"
// class hkpEntityEntityBroadPhaseListener::`RTTI Type Descriptor'; // "??_R0?AVhkpEntityEntityBroadPhaseListener@@@8"

// public: hkpEntityEntityBroadPhaseListener::hkpEntityEntityBroadPhaseListener(class hkpWorld *);
// public: virtual void hkpEntityEntityBroadPhaseListener::addCollisionPair(class hkpTypedBroadPhaseHandlePair &);
// public: virtual void hkpEntityEntityBroadPhaseListener::removeCollisionPair(class hkpTypedBroadPhaseHandlePair &);
// merged_846A8B30;
// public: static void hkpEntityEntityBroadPhaseListener::operator delete(void *);
// public: virtual hkpEntityEntityBroadPhaseListener::~hkpEntityEntityBroadPhaseListener(void);
// [thunk]: public: virtual void * hkpEntityEntityBroadPhaseListener::`vector deleting destructor'(unsigned int);

//public: hkpEntityEntityBroadPhaseListener::hkpEntityEntityBroadPhaseListener(class hkpWorld *)
//{
//    mangled_ppc("??0hkpEntityEntityBroadPhaseListener@@QAA@PAVhkpWorld@@@Z");
//};

//public: virtual void hkpEntityEntityBroadPhaseListener::addCollisionPair(class hkpTypedBroadPhaseHandlePair &)
//{
//    mangled_ppc("?addCollisionPair@hkpEntityEntityBroadPhaseListener@@UAAXAAVhkpTypedBroadPhaseHandlePair@@@Z");
//};

//public: virtual void hkpEntityEntityBroadPhaseListener::removeCollisionPair(class hkpTypedBroadPhaseHandlePair &)
//{
//    mangled_ppc("?removeCollisionPair@hkpEntityEntityBroadPhaseListener@@UAAXAAVhkpTypedBroadPhaseHandlePair@@@Z");
//};

//merged_846A8B30
//{
//    mangled_ppc("merged_846A8B30");
//};

//public: static void hkpEntityEntityBroadPhaseListener::operator delete(void *)
//{
//    mangled_ppc("??3hkpEntityEntityBroadPhaseListener@@SAXPAX@Z");
//};

//public: virtual hkpEntityEntityBroadPhaseListener::~hkpEntityEntityBroadPhaseListener(void)
//{
//    mangled_ppc("??1hkpEntityEntityBroadPhaseListener@@UAA@XZ");
//};

//[thunk]: public: virtual void * hkpEntityEntityBroadPhaseListener::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpEntityEntityBroadPhaseListener@@W7AAPAXI@Z");
//};

