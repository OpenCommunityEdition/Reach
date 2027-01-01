/* ---------- headers */

#include "havok\hkputilities\hkpMotorAction.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpdynamics/hkpRigidBody.h"

hkpMotorAction::hkpMotorAction(hkpRigidBody * body, hkVector4 const & axis, float spinRate, float gain)
    : hkpUnaryAction(body, 0), m_axis(axis), m_spinRate(spinRate), m_gain(gain), m_active(true)
{
    m_axis.normalize4();
}

void hkpMotorAction::applyAction(hkStepInfo const & step)
{
    if (!m_active)
        return;

    hkpRigidBody * rb = getRigidBody();
    hkTransform const & worldFromBody = rb->getTransform();
    hkVector4 omega;
    omega.setRotatedInverseDir(worldFromBody.getRotation(), rb->getAngularVelocity());
    float currentSpin = m_axis.dot3(omega);
    float diff = m_spinRate - currentSpin;
    hkVector4 torque;
    torque.setMul4(diff * m_gain, m_axis);
    hkMatrix3 inertiaLocal;
    rb->getInertiaLocal(inertiaLocal);
    torque.setMul3(inertiaLocal, torque);
    torque.setRotatedDir(worldFromBody.getRotation(), torque);
    rb->applyTorque(step.m_deltaTime, torque);
}

#define __FILE_HAVOK__ ".\\Actions\\Motor\\hkpMotorAction.cpp"

hkpAction * hkpMotorAction::clone(hkArray<hkpEntity *> const & newEntities,
    hkArray<hkpPhantom *> const & newPhantoms) const
{
#line 56
    HK_ASSERT2(0xf5a8efca, newEntities.getSize() == 1, "Wrong clone parameters given to a motor action (needs 1 body).");
    if (newEntities.getSize() != 1)
        return 0;
#line 59
    HK_ASSERT2(0x277857f0, newPhantoms.getSize() == 0, "Wrong clone parameters given to a motor action (needs 0 phantoms).");
    if (newPhantoms.getSize() != 0)
        return 0;

    hkpMotorAction * action = new hkpMotorAction(static_cast<hkpRigidBody *>(newEntities[0]), m_axis, m_spinRate, m_gain);
    action->m_active = m_active;
    action->m_userData = m_userData;
    return action;
}

#undef __FILE_HAVOK__

void hkVector4::setRotatedInverseDir(hkRotation const & rotation, hkVector4 const & direction)
{
    _setRotatedInverseDir(rotation, direction);
}

#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Entity/hkpRigidBody.inl"
void hkpRigidBody::applyTorque(float deltaTime, hkVector4 const & torque)
{
#line 207
    HK_ASSERT2(0x32bce075, torque.isOk3(), "Torque passed to hkpRigidBody::applyTorque is invalid.");
    activate();
    getRigidMotion()->applyTorque(deltaTime, torque);
}
#undef __FILE_HAVOK__

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpMotorAction::hkpMotorAction(class hkpRigidBody *, class hkVector4const &, float, float);
// public: virtual void hkpMotorAction::applyAction(class hkStepInfo const &);
// public: virtual class hkpAction * hkpMotorAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const;
// public: void hkVector4::setRotatedInverseDir(class hkRotation const &, class hkVector4const &);
// public: void hkpRigidBody::applyTorque(float, class hkVector4const &);

//public: hkpMotorAction::hkpMotorAction(class hkpRigidBody *, class hkVector4const &, float, float)
//{
//    mangled_ppc("??0hkpMotorAction@@QAA@PAVhkpRigidBody@@ABVhkVector4@@MM@Z");
//};

//public: virtual void hkpMotorAction::applyAction(class hkStepInfo const &)
//{
//    mangled_ppc("?applyAction@hkpMotorAction@@UAAXABVhkStepInfo@@@Z");
//};

//public: virtual class hkpAction * hkpMotorAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const
//{
//    mangled_ppc("?clone@hkpMotorAction@@UBAPAVhkpAction@@ABV?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@ABV?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkVector4::setRotatedInverseDir(class hkRotation const &, class hkVector4const &)
//{
//    mangled_ppc("?setRotatedInverseDir@hkVector4@@QAAXABVhkRotation@@ABV1@@Z");
//};

//public: void hkpRigidBody::applyTorque(float, class hkVector4const &)
//{
//    mangled_ppc("?applyTorque@hkpRigidBody@@QAAXMABVhkVector4@@@Z");
//};

