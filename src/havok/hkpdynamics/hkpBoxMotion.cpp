/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpdynamics\hkpBoxMotion.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMathTypes.h"
#define __FILE_HAVOK__ ".\\Motion\\Rigid\\hkpBoxMotion.cpp"

#include <float.h>

extern struct __vector4 const hkQuadRealEps;

hkpBoxMotion::hkpBoxMotion(hkVector4 const & position, hkQuaternion const & rotation)
    : hkpMotion(position, rotation, false)
{
    m_inertiaAndMassInv.set(1.0f, 1.0f, 1.0f, 1.0f);
    m_type = MOTION_BOX_INERTIA;
}

void hkpBoxMotion::getInertiaLocal(hkMatrix3 & inertia) const
{
    hkVector4 epsilon;
    epsilon.setAll(FLT_EPSILON);
    hkVector4 inverse;
    inverse.setMax4(epsilon, m_inertiaAndMassInv);
    float ix = 1.0f / inverse(0);
    float iy = 1.0f / inverse(1);
    float iz = 1.0f / inverse(2);
    inertia.setDiagonal(ix, iy, iz);
}

void hkpBoxMotion::setInertiaLocal(hkMatrix3 const & inertia)
{
#line 36
    HK_ASSERT(0x7708edc8, inertia(0,0) >0);
    HK_ASSERT(0x1ff66a9d, inertia(1,1) >0);
    HK_ASSERT(0x51ff9422, inertia(2,2) >0);

    float ix = 1.0f / inertia(0, 0);
    float iy = 1.0f / inertia(1, 1);
    float iz = 1.0f / inertia(2, 2);
    m_inertiaAndMassInv.set(ix, iy, iz, m_inertiaAndMassInv(3));
}

void hkpBoxMotion::getInertiaInvLocal(hkMatrix3 & inertiaInv) const
{
    float ix = m_inertiaAndMassInv(0);
    float iy = m_inertiaAndMassInv(1);
    float iz = m_inertiaAndMassInv(2);
    inertiaInv.setDiagonal(ix, iy, iz);
}

void hkpBoxMotion::setInertiaInvLocal(hkMatrix3 const & inertiaInv)
{
    m_inertiaAndMassInv.set(inertiaInv(0, 0), inertiaInv(1, 1), inertiaInv(2, 2), m_inertiaAndMassInv(3));
}

void hkpBoxMotion::getInertiaInvWorld(hkMatrix3 & inertiaInv) const
{
    hkMatrix3 scaledRotation;
    hkVector4 ix, iy, iz;
    ix.setBroadcast3clobberW(m_inertiaAndMassInv, 0);
    iy.setBroadcast3clobberW(m_inertiaAndMassInv, 1);
    iz.setBroadcast3clobberW(m_inertiaAndMassInv, 2);
    scaledRotation.getColumn(0).setMul4(ix, getTransform().getColumn(0));
    scaledRotation.getColumn(1).setMul4(iy, getTransform().getColumn(1));
    scaledRotation.getColumn(2).setMul4(iz, getTransform().getColumn(2));
    inertiaInv.setMulInverse(scaledRotation, getTransform().getRotation());
}

void hkpBoxMotion::getInertiaWorld(hkMatrix3 & inertia) const
{
    hkVector4 inverse;
    inverse.setMax4(m_inertiaAndMassInv, reinterpret_cast<hkVector4 const &>(hkQuadRealEps));
    float ix = 1.0f / inverse(0);
    float iy = 1.0f / inverse(1);
    float iz = 1.0f / inverse(2);
    inertia.setDiagonal(ix, iy, iz);
    inertia.changeBasis(getTransform().getRotation());
}

void hkpBoxMotion::setMass(float mass)
{
#line 90
    HK_ASSERT2(0x16462fdb, mass > 0.0f, "If you want to set the mass to zero, use a fixed rigid body");
    float inverseMass = 1.0f / mass;
    setMassInv(inverseMass);
}

void hkpBoxMotion::applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point)
{
    m_linearVelocity.addMul4(getMassInv(), impulse);
    hkVector4 r;
    r.setSub4(point, m_motionState.getSweptTransform().m_centerOfMass1);
    hkVector4 angularImpulse;
    angularImpulse.setCross(r, impulse);
    hkVector4 deltaLocal;
    deltaLocal._setRotatedInverseDir(getTransform().getRotation(), angularImpulse);
    hkVector4 localDelta;
    localDelta.setMul4(m_inertiaAndMassInv, deltaLocal);
    hkVector4 deltaWorld;
    deltaWorld._setRotatedDir(getTransform().getRotation(), localDelta);
    m_angularVelocity.add4(deltaWorld);
}

void hkpBoxMotion::applyAngularImpulse(hkVector4 const & impulse)
{
    hkVector4 impulseLocal;
    impulseLocal._setRotatedInverseDir(getTransform().getRotation(), impulse);
    hkVector4 deltaLocal;
    deltaLocal.setMul4(m_inertiaAndMassInv, impulseLocal);
    hkVector4 deltaWorld;
    deltaWorld._setRotatedDir(getTransform().getRotation(), deltaLocal);
    m_angularVelocity.add4(deltaWorld);
}

void hkpBoxMotion::applyForce(float deltaTime, hkVector4 const & force)
{
    hkVector4 impulse;
    impulse.setMul4(deltaTime, force);
    m_linearVelocity.addMul4(getMassInv(), impulse);
}

void hkpBoxMotion::applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point)
{
    hkVector4 impulse;
    impulse.setMul4(deltaTime, force);
    applyPointImpulse(impulse, point);
}

void hkpBoxMotion::applyTorque(float deltaTime, hkVector4 const & torque)
{
    hkVector4 impulse;
    impulse.setMul4(deltaTime, torque);
    applyAngularImpulse(impulse);
}

void hkpBoxMotion::getProjectedPointVelocity(hkVector4 const & point, hkVector4 const & normal, float & velocity, float & invVirtualMass) const
{
    hkVector4 relativePosition;
    relativePosition.setSub4(point, getCenterOfMassInWorld());
    hkVector4 arm;
    arm.setCross(relativePosition, normal);
    float result = arm.dot3(m_angularVelocity) + m_linearVelocity.dot3(normal);
    velocity = result;

    hkVector4 angular;
    angular._setRotatedInverseDir(m_motionState.getTransform().getRotation(), arm);
    hkVector4 scaledAngular;
    scaledAngular.setMul4(angular, m_inertiaAndMassInv);
    invVirtualMass = m_inertiaAndMassInv(3) + float(angular.dot3(scaledAngular));
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpBoxMotion::hkpBoxMotion(class hkVector4const &, class hkQuaternion const &);
// public: virtual void hkpBoxMotion::getInertiaLocal(class hkMatrix3&) const;
// public: virtual void hkpBoxMotion::setInertiaLocal(class hkMatrix3const &);
// public: virtual void hkpBoxMotion::getInertiaInvLocal(class hkMatrix3&) const;
// public: virtual void hkpBoxMotion::setInertiaInvLocal(class hkMatrix3const &);
// public: virtual void hkpBoxMotion::getInertiaInvWorld(class hkMatrix3&) const;
// public: virtual void hkpBoxMotion::getInertiaWorld(class hkMatrix3&) const;
// public: virtual void hkpBoxMotion::setMass(float);
// public: virtual void hkpBoxMotion::applyPointImpulse(class hkVector4const &, class hkVector4const &);
// public: virtual void hkpBoxMotion::applyAngularImpulse(class hkVector4const &);
// public: virtual void hkpBoxMotion::applyForce(float, class hkVector4const &);
// public: virtual void hkpBoxMotion::applyForce(float, class hkVector4const &, class hkVector4const &);
// public: virtual void hkpBoxMotion::applyTorque(float, class hkVector4const &);
// public: virtual void hkpBoxMotion::getProjectedPointVelocity(class hkVector4const &, class hkVector4const &, float &, float &) const;

//public: hkpBoxMotion::hkpBoxMotion(class hkVector4const &, class hkQuaternion const &)
//{
//    mangled_ppc("??0hkpBoxMotion@@QAA@ABVhkVector4@@ABVhkQuaternion@@@Z");
//};

//public: virtual void hkpBoxMotion::getInertiaLocal(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaLocal@hkpBoxMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpBoxMotion::setInertiaLocal(class hkMatrix3const &)
//{
//    mangled_ppc("?setInertiaLocal@hkpBoxMotion@@UAAXABVhkMatrix3@@@Z");
//};

//public: virtual void hkpBoxMotion::getInertiaInvLocal(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaInvLocal@hkpBoxMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpBoxMotion::setInertiaInvLocal(class hkMatrix3const &)
//{
//    mangled_ppc("?setInertiaInvLocal@hkpBoxMotion@@UAAXABVhkMatrix3@@@Z");
//};

//public: virtual void hkpBoxMotion::getInertiaInvWorld(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaInvWorld@hkpBoxMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpBoxMotion::getInertiaWorld(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaWorld@hkpBoxMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpBoxMotion::setMass(float)
//{
//    mangled_ppc("?setMass@hkpBoxMotion@@UAAXM@Z");
//};

//public: virtual void hkpBoxMotion::applyPointImpulse(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?applyPointImpulse@hkpBoxMotion@@UAAXABVhkVector4@@0@Z");
//};

//public: virtual void hkpBoxMotion::applyAngularImpulse(class hkVector4const &)
//{
//    mangled_ppc("?applyAngularImpulse@hkpBoxMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpBoxMotion::applyForce(float, class hkVector4const &)
//{
//    mangled_ppc("?applyForce@hkpBoxMotion@@UAAXMABVhkVector4@@@Z");
//};

//public: virtual void hkpBoxMotion::applyForce(float, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?applyForce@hkpBoxMotion@@UAAXMABVhkVector4@@0@Z");
//};

//public: virtual void hkpBoxMotion::applyTorque(float, class hkVector4const &)
//{
//    mangled_ppc("?applyTorque@hkpBoxMotion@@UAAXMABVhkVector4@@@Z");
//};

//public: virtual void hkpBoxMotion::getProjectedPointVelocity(class hkVector4const &, class hkVector4const &, float &, float &) const
//{
//    mangled_ppc("?getProjectedPointVelocity@hkpBoxMotion@@UBAXABVhkVector4@@0AAM1@Z");
//};

