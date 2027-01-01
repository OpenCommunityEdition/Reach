/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpdynamics\hkpMotion.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkpconstraintsolver/hkpSolverInfo.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkSweptTransformUtil.h"

#define __FILE_HAVOK__ ".\\Motion\\hkpMotion.cpp"

hkpMotion::hkpMotion(hkVector4 const & position, hkQuaternion const & rotation, bool wantDeactivation)
{
    m_linearVelocity.setZero4();
    m_angularVelocity.setZero4();
    hkCheckDeterminismUtil::checkMt(0xf0000050, position);
    hkCheckDeterminismUtil::checkMt(0xf0000051, rotation);
    m_motionState.initMotionState(position, rotation);
    m_motionState.m_linearDamping = 0.0f;
    m_motionState.m_angularDamping = 0.0f;
    m_type = MOTION_INVALID;
    if (wantDeactivation)
    {
        m_deactivationIntegrateCounter = static_cast<hkUint8>(static_cast<int>(position(0)) & 15);
    }
    else
    {
        m_deactivationIntegrateCounter = 0xff;
    }
    m_deactivationNumInactiveFrames[0] = 0;
    m_deactivationNumInactiveFrames[1] = 0;
    m_deactivationRefPosition[0].setZero4();
    m_deactivationRefPosition[1].setZero4();
    m_deactivationRefOrientation[0] = 0;
    m_deactivationRefOrientation[1] = 0;
    m_gravityFactor = 1.0f;
}

void hkpMotion::setMass(float mass)
{
    setMassInv(mass == 0.0f ? 0.0f : 1.0f / mass);
}

float hkpMotion::getMass() const
{
    float massInv = getMassInv();
    if (massInv == 0.0f)
    {
        return 0.0f;
    }
    else
    {
        return 1.0f / massInv;
    }
}

void hkpMotion::setMassInv(float massInv)
{
    m_inertiaAndMassInv(3) = massInv;
}

void hkpMotion::setCenterOfMassInLocal(hkVector4 const & center)
{
    hkSweptTransformUtil::setCentreOfRotationLocal(center, m_motionState);
}

void hkpMotion::setPosition(hkVector4 const & position)
{
    hkSweptTransformUtil::warpToPosition(position, m_motionState);
}

void hkpMotion::setRotation(hkQuaternion const & rotation)
{
    hkSweptTransformUtil::warpToRotation(rotation, m_motionState);
}

void hkpMotion::setPositionAndRotation(hkVector4 const & position, hkQuaternion const & rotation)
{
    hkSweptTransformUtil::warpTo(position, rotation, m_motionState);
}

void hkpMotion::setTransform(hkTransform const & transform)
{
    hkSweptTransformUtil::warpTo(transform, m_motionState);
}

void hkpMotion::approxTransformAt(float time, hkTransform & result)
{
    getMotionState()->getSweptTransform().approxTransformAt(time, result);
}

void hkpMotion::setLinearVelocity(hkVector4 const & newVel)
{
#line 121
    HK_ASSERT2(0xf093fe57, newVel.isOk3(), "Invalid Linear Velocity");
    m_linearVelocity = newVel;
}

void hkpMotion::setAngularVelocity(hkVector4 const & newVel)
{
#line 127
    HK_ASSERT2(0xf093fe56, newVel.isOk3(), "Invalid Angular Velocity");
    m_angularVelocity = newVel;
}

void hkpMotion::applyLinearImpulse(hkVector4 const & impulse)
{
    m_linearVelocity.addMul4(getMassInv(), impulse);
}

void hkpMotion::getMotionStateAndVelocitiesAndDeactivationType(hkpMotion * motion)
{
    motion->m_motionState = m_motionState;
    motion->m_linearVelocity = m_linearVelocity;
    motion->m_angularVelocity = m_angularVelocity;
    motion->m_deactivationIntegrateCounter = m_deactivationIntegrateCounter;
}

void hkpMotion::setDeactivationClass(int deactivationClass)
{
#line 147
    HK_ASSERT2(0xf0230234, deactivationClass > 0 && deactivationClass < hkpSolverInfo::DEACTIVATION_CLASSES_END, "Your deactivation class is out of range");
    m_motionState.m_deactivationClass = static_cast<hkUint8>(deactivationClass);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpMotion::hkpMotion(class hkVector4const &, class hkQuaternion const &, bool);
// public: virtual void hkpMotion::setMass(float);
// public: float hkpMotion::getMass(void) const;
// public: virtual void hkpMotion::setMassInv(float);
// public: virtual void hkpMotion::setCenterOfMassInLocal(class hkVector4const &);
// public: virtual void hkpMotion::setPosition(class hkVector4const &);
// public: virtual void hkpMotion::setRotation(class hkQuaternion const &);
// public: virtual void hkpMotion::setPositionAndRotation(class hkVector4const &, class hkQuaternion const &);
// public: virtual void hkpMotion::setTransform(class hkTransform const &);
// public: void hkpMotion::approxTransformAt(float, class hkTransform &);
// public: virtual void hkpMotion::setLinearVelocity(class hkVector4const &);
// public: virtual void hkpMotion::setAngularVelocity(class hkVector4const &);
// public: virtual void hkpMotion::applyLinearImpulse(class hkVector4const &);
// public: virtual void hkpMotion::getMotionStateAndVelocitiesAndDeactivationType(class hkpMotion *);
// public: void hkpMotion::setDeactivationClass(int);

//public: hkpMotion::hkpMotion(class hkVector4const &, class hkQuaternion const &, bool)
//{
//    mangled_ppc("??0hkpMotion@@QAA@ABVhkVector4@@ABVhkQuaternion@@_N@Z");
//};

//public: virtual void hkpMotion::setMass(float)
//{
//    mangled_ppc("?setMass@hkpMotion@@UAAXM@Z");
//};

//public: float hkpMotion::getMass(void) const
//{
//    mangled_ppc("?getMass@hkpMotion@@QBAMXZ");
//};

//public: virtual void hkpMotion::setMassInv(float)
//{
//    mangled_ppc("?setMassInv@hkpMotion@@UAAXM@Z");
//};

//public: virtual void hkpMotion::setCenterOfMassInLocal(class hkVector4const &)
//{
//    mangled_ppc("?setCenterOfMassInLocal@hkpMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpMotion::setPosition(class hkVector4const &)
//{
//    mangled_ppc("?setPosition@hkpMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpMotion::setRotation(class hkQuaternion const &)
//{
//    mangled_ppc("?setRotation@hkpMotion@@UAAXABVhkQuaternion@@@Z");
//};

//public: virtual void hkpMotion::setPositionAndRotation(class hkVector4const &, class hkQuaternion const &)
//{
//    mangled_ppc("?setPositionAndRotation@hkpMotion@@UAAXABVhkVector4@@ABVhkQuaternion@@@Z");
//};

//public: virtual void hkpMotion::setTransform(class hkTransform const &)
//{
//    mangled_ppc("?setTransform@hkpMotion@@UAAXABVhkTransform@@@Z");
//};

//public: void hkpMotion::approxTransformAt(float, class hkTransform &)
//{
//    mangled_ppc("?approxTransformAt@hkpMotion@@QAAXMAAVhkTransform@@@Z");
//};

//public: virtual void hkpMotion::setLinearVelocity(class hkVector4const &)
//{
//    mangled_ppc("?setLinearVelocity@hkpMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpMotion::setAngularVelocity(class hkVector4const &)
//{
//    mangled_ppc("?setAngularVelocity@hkpMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpMotion::applyLinearImpulse(class hkVector4const &)
//{
//    mangled_ppc("?applyLinearImpulse@hkpMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpMotion::getMotionStateAndVelocitiesAndDeactivationType(class hkpMotion *)
//{
//    mangled_ppc("?getMotionStateAndVelocitiesAndDeactivationType@hkpMotion@@UAAXPAV1@@Z");
//};

//public: void hkpMotion::setDeactivationClass(int)
//{
//    mangled_ppc("?setDeactivationClass@hkpMotion@@QAAXH@Z");
//};

