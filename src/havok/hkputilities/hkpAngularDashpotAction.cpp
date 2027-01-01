/* ---------- headers */

#include "havok\hkputilities\hkpAngularDashpotAction.h"

#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkMathTypes.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkpdynamics/hkpRigidBody.h"

#define __FILE_HAVOK__ ".\\Actions\\AngularDashpot\\hkpAngularDashpotAction.cpp"

hkpAngularDashpotAction::hkpAngularDashpotAction(hkpRigidBody * bodyA, hkpRigidBody * bodyB, unsigned long userData)
    : hkpBinaryAction(bodyA, bodyB, userData), m_strength(0.1f), m_damping(0.01f)
{
    m_rotation.setIdentity();
}

void hkpAngularDashpotAction::applyAction(hkStepInfo const & step)
{
    float scale = 200.0f;
    float dTime = scale * step.m_deltaTime;
    hkpRigidBody * rbA = static_cast<hkpRigidBody *>(m_entityA);
    hkpRigidBody * rbB = static_cast<hkpRigidBody *>(m_entityB);
#line 27
    HK_ASSERT2(0xf668efca, rbA && rbB, "Bodies not set in angular dashpot.");

    hkQuaternion rotation;
    rotation.setMul(rbB->getRotation(), m_rotation);
    hkQuaternion inverseRotation;
    inverseRotation.setInverse(rotation);
    hkQuaternion delta;
    delta.setMul(rbA->getRotation(), inverseRotation);
    hkVector4 relativeVelocity;
    relativeVelocity.setSub4(rbA->getAngularVelocity(), rbB->getAngularVelocity());

    float angle = delta.getAngle();
    hkVector4 spring;
    spring.setZero4();
    if (angle > 0.001f)
    {
        spring.setMul4(angle, delta.getImag());
    }
    spring.mul4(dTime * m_strength);
    relativeVelocity.mul4(dTime * m_damping);

    hkVector4 angularImpulse;
    angularImpulse.setAdd4(spring, relativeVelocity);
    rbB->applyAngularImpulse(angularImpulse);
    angularImpulse.setNeg4(angularImpulse);
    rbA->applyAngularImpulse(angularImpulse);
}

hkpAction * hkpAngularDashpotAction::clone(hkArray<hkpEntity *> const & newEntities, hkArray<hkpPhantom *> const & newPhantoms) const
{
#line 65
    HK_ASSERT2(0xf568efca, newEntities.getSize() == 2, "Wrong clone parameters given to a spring action (needs 2 bodies).");
    if (newEntities.getSize() != 2)
    {
        return HK_NULL;
    }
#line 69
    HK_ASSERT2(0x392f03ac, newPhantoms.getSize() == 0, "Wrong clone parameters given to a spring action (needs 0 phantoms).");
    if (newPhantoms.getSize() != 0)
    {
        return HK_NULL;
    }

    hkpAngularDashpotAction * result = new hkpAngularDashpotAction(
        static_cast<hkpRigidBody *>(newEntities[0]), static_cast<hkpRigidBody *>(newEntities[1]), m_userData);
    result->m_rotation = m_rotation;
    result->m_strength = m_strength;
    result->m_damping = m_damping;
    return result;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpAngularDashpotAction::hkpAngularDashpotAction(class hkpRigidBody *, class hkpRigidBody *, unsigned long);
// public: virtual void hkpAngularDashpotAction::applyAction(class hkStepInfo const &);
// public: virtual class hkpAction * hkpAngularDashpotAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const;

//public: hkpAngularDashpotAction::hkpAngularDashpotAction(class hkpRigidBody *, class hkpRigidBody *, unsigned long)
//{
//    mangled_ppc("??0hkpAngularDashpotAction@@QAA@PAVhkpRigidBody@@0K@Z");
//};

//public: virtual void hkpAngularDashpotAction::applyAction(class hkStepInfo const &)
//{
//    mangled_ppc("?applyAction@hkpAngularDashpotAction@@UAAXABVhkStepInfo@@@Z");
//};

//public: virtual class hkpAction * hkpAngularDashpotAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const
//{
//    mangled_ppc("?clone@hkpAngularDashpotAction@@UBAPAVhkpAction@@ABV?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@ABV?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@@Z");
//};

