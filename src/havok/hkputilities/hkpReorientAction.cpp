/* ---------- headers */

#include "havok\hkputilities\hkpReorientAction.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpdynamics/hkpRigidBody.h"

hkpReorientAction::hkpReorientAction()
    : hkpUnaryAction(0, 0), m_strength(0.0f), m_damping(0.0f)
{
    m_rotationAxis.setZero4();
    m_upAxis.setZero4();
}

hkpReorientAction::hkpReorientAction(hkpRigidBody * body, hkVector4 const & rotationAxis,
    hkVector4 const & upAxis, float strength, float damping)
    : hkpUnaryAction(body, 0)
{
    m_rotationAxis = rotationAxis;
    m_upAxis = upAxis;
    m_strength = strength;
    m_damping = damping;
}

void hkpReorientAction::applyAction(hkStepInfo const & step)
{
    hkpRigidBody * rb = getRigidBody();
    hkVector4 rotatedUp;
    rotatedUp.setRotatedDir(rb->getRotation(), m_upAxis);
    hkVector4 axis;
    axis.setRotatedDir(rb->getRotation(), m_rotationAxis);
    hkVector4 upWS(m_upAxis);
    float projection = upWS.dot3(axis);
    upWS.addMul4(-projection, axis);
    upWS.normalize3();
    float angle = hkMath::acos(rotatedUp.dot3(upWS));
    hkVector4 crossAB;
    crossAB.setCross(rotatedUp, upWS);
    float crossValue = crossAB(crossAB.getMajorAxis());
    float rotationSign = axis(axis.getMajorAxis());
    if (hkMath::isNegative(crossValue) != hkMath::isNegative(rotationSign))
    {
        angle = -angle;
    }

    hkVector4 damping;
    damping.setMul4(m_damping * step.m_invDeltaTime, rb->getAngularVelocity());
    hkVector4 impulse;
    impulse.setMul4(m_strength * angle * step.m_invDeltaTime, axis);
    impulse.sub4(damping);
    rb->applyAngularImpulse(impulse);
}

#define __FILE_HAVOK__ ".\\Actions\\Reorient\\hkpReorientAction.cpp"

hkpAction * hkpReorientAction::clone(hkArray<hkpEntity *> const & newEntities,
    hkArray<hkpPhantom *> const & newPhantoms) const
{
#line 82
    HK_ASSERT2(0xf578efca, newEntities.getSize() == 1, "Wrong clone parameters given to a reorient action (needs 1 body).");
    if (newEntities.getSize() != 1)
        return 0;

#line 86
    HK_ASSERT2(0x2d353b28, newPhantoms.getSize() == 0, "Wrong clone parameters given to a reorient action (needs 0 phantoms).");
    if (newPhantoms.getSize() != 0)
        return 0;

    hkpReorientAction * action = new hkpReorientAction(static_cast<hkpRigidBody *>(newEntities[0]),
        m_rotationAxis, m_upAxis, m_strength, m_damping);
    action->m_userData = m_userData;
    return action;
}

#undef __FILE_HAVOK__

int hkMath::isNegative(float value)
{
    return value < 0.0f ? 8 : 0;
}

#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Entity/hkpRigidBody.inl"
void hkpRigidBody::applyAngularImpulse(hkVector4 const & imp)
{
#line 176
    HK_ASSERT2(0x7659db28, imp.isOk3(), "Impulse passed to hkpRigidBody::applyAngularImpulse is invalid.");
    activate();
    getRigidMotion()->applyAngularImpulse(imp);
}
#undef __FILE_HAVOK__

hkpRigidBody * hkpUnaryAction::getRigidBody()
{
    return static_cast<hkpRigidBody *>(m_entity);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpReorientAction::hkpReorientAction(void);
// public: hkpReorientAction::hkpReorientAction(class hkpRigidBody *, class hkVector4const &, class hkVector4const &, float, float);
// public: virtual void hkpReorientAction::applyAction(class hkStepInfo const &);
// public: virtual class hkpAction * hkpReorientAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const;
// int hkMath::isNegative(float);
// public: void hkpRigidBody::applyAngularImpulse(class hkVector4const &);
// public: class hkpRigidBody * hkpUnaryAction::getRigidBody(void);

//public: hkpReorientAction::hkpReorientAction(void)
//{
//    mangled_ppc("??0hkpReorientAction@@QAA@XZ");
//};

//public: hkpReorientAction::hkpReorientAction(class hkpRigidBody *, class hkVector4const &, class hkVector4const &, float, float)
//{
//    mangled_ppc("??0hkpReorientAction@@QAA@PAVhkpRigidBody@@ABVhkVector4@@1MM@Z");
//};

//public: virtual void hkpReorientAction::applyAction(class hkStepInfo const &)
//{
//    mangled_ppc("?applyAction@hkpReorientAction@@UAAXABVhkStepInfo@@@Z");
//};

//public: virtual class hkpAction * hkpReorientAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const
//{
//    mangled_ppc("?clone@hkpReorientAction@@UBAPAVhkpAction@@ABV?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@ABV?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@@Z");
//};

//int hkMath::isNegative(float)
//{
//    mangled_ppc("?isNegative@hkMath@@YAHM@Z");
//};

//public: void hkpRigidBody::applyAngularImpulse(class hkVector4const &)
//{
//    mangled_ppc("?applyAngularImpulse@hkpRigidBody@@QAAXABVhkVector4@@@Z");
//};

//public: class hkpRigidBody * hkpUnaryAction::getRigidBody(void)
//{
//    mangled_ppc("?getRigidBody@hkpUnaryAction@@QAAPAVhkpRigidBody@@XZ");
//};

