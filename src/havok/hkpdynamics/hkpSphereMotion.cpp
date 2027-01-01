/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpdynamics\hkpSphereMotion.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMathTypes.h"
#define __FILE_HAVOK__ ".\\Motion\\Rigid\\hkpSphereMotion.cpp"

#include "havok/hkbase/hkMath.h"
#include <float.h>

void hkpSphereMotion::getInertiaLocal(hkMatrix3 & inertia) const
{
    float value = 1.0f / hkMath::max2(FLT_EPSILON, m_inertiaAndMassInv(0));
    inertia.setDiagonal(value, value, value);
}

void hkpSphereMotion::getInertiaWorld(hkMatrix3 & inertia) const
{
    float value = 1.0f / hkMath::max2(FLT_EPSILON, m_inertiaAndMassInv(0));
    inertia.setDiagonal(value, value, value);
}

void hkpSphereMotion::setInertiaLocal(hkMatrix3 const & inertia)
{
    float value = hkMath::max2(hkMath::max2(inertia(0, 0), inertia(1, 1)), inertia(2, 2));
    float inverse;
    if (value > 0.0f)
    {
        inverse = 1.0f / value;
    }
    else
    {
#line 46
        HK_ASSERT2(0x7163b90d, 0, "Cannot set inertia of Oriented Particle: Diagonal of inertia tensor must have at least one positive element!");
        inverse = 0.0f;
    }
    m_inertiaAndMassInv(0) = inverse;
    m_inertiaAndMassInv(1) = inverse;
    m_inertiaAndMassInv(2) = inverse;
}

void hkpSphereMotion::setInertiaInvLocal(hkMatrix3 const & inertiaInv)
{
    float inverse = hkMath::min2(hkMath::min2(inertiaInv(0, 0), inertiaInv(1, 1)), inertiaInv(2, 2));
    m_inertiaAndMassInv(0) = inverse;
    m_inertiaAndMassInv(1) = inverse;
    m_inertiaAndMassInv(2) = inverse;
}

void hkpSphereMotion::getInertiaInvLocal(hkMatrix3 & inertiaInv) const
{
    float value = m_inertiaAndMassInv(0);
    inertiaInv.setDiagonal(value, value, value);
}

void hkpSphereMotion::getInertiaInvWorld(hkMatrix3 & inertiaInv) const
{
    float value = m_inertiaAndMassInv(0);
    inertiaInv.setDiagonal(value, value, value);
}

void hkpSphereMotion::applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point)
{
    m_linearVelocity.addMul4(getMassInv(), impulse);
    hkVector4 r;
    r.setSub4(point, getCenterOfMassInWorld());
    hkVector4 angularImpulse;
    angularImpulse.setCross(r, impulse);
    m_angularVelocity.addMul4(m_inertiaAndMassInv, angularImpulse);
}

void hkpSphereMotion::applyAngularImpulse(hkVector4 const & impulse)
{
    m_angularVelocity.addMul4(m_inertiaAndMassInv, impulse);
}

void hkpSphereMotion::applyForce(float deltaTime, hkVector4 const & force)
{
    hkVector4 impulse;
    impulse.setMul4(deltaTime, force);
    m_linearVelocity.addMul4(getMassInv(), impulse);
}

void hkpSphereMotion::applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point)
{
    hkVector4 impulse;
    impulse.setMul4(deltaTime, force);
    applyPointImpulse(impulse, point);
}

void hkpSphereMotion::applyTorque(float deltaTime, hkVector4 const & torque)
{
    hkVector4 impulse;
    impulse.setMul4(deltaTime, torque);
    applyAngularImpulse(impulse);
}

void hkpSphereMotion::getProjectedPointVelocity(hkVector4 const & point, hkVector4 const & normal, float & velocity, float & invVirtualMass) const
{
    hkVector4 relativePosition;
    relativePosition.setSub4(point, getCenterOfMassInWorld());
    hkVector4 angular;
    angular.setCross(normal, relativePosition);
    float projectedVelocity = angular.dot3(m_angularVelocity) + m_linearVelocity.dot3(normal);
    velocity = projectedVelocity;
    invVirtualMass = m_inertiaAndMassInv(3) + m_inertiaAndMassInv(0) * float(angular.dot3(angular));
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual void hkpSphereMotion::getInertiaLocal(class hkMatrix3&) const;
// public: virtual void hkpSphereMotion::getInertiaWorld(class hkMatrix3&) const;
// public: virtual void hkpSphereMotion::setInertiaLocal(class hkMatrix3const &);
// public: virtual void hkpSphereMotion::setInertiaInvLocal(class hkMatrix3const &);
// public: virtual void hkpSphereMotion::getInertiaInvLocal(class hkMatrix3&) const;
// public: virtual void hkpSphereMotion::getInertiaInvWorld(class hkMatrix3&) const;
// public: virtual void hkpSphereMotion::applyPointImpulse(class hkVector4const &, class hkVector4const &);
// public: virtual void hkpSphereMotion::applyAngularImpulse(class hkVector4const &);
// public: virtual void hkpSphereMotion::applyForce(float, class hkVector4const &);
// public: virtual void hkpSphereMotion::applyForce(float, class hkVector4const &, class hkVector4const &);
// public: virtual void hkpSphereMotion::applyTorque(float, class hkVector4const &);
// public: virtual void hkpSphereMotion::getProjectedPointVelocity(class hkVector4const &, class hkVector4const &, float &, float &) const;

//public: virtual void hkpSphereMotion::getInertiaLocal(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaLocal@hkpSphereMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpSphereMotion::getInertiaWorld(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaWorld@hkpSphereMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpSphereMotion::setInertiaLocal(class hkMatrix3const &)
//{
//    mangled_ppc("?setInertiaLocal@hkpSphereMotion@@UAAXABVhkMatrix3@@@Z");
//};

//public: virtual void hkpSphereMotion::setInertiaInvLocal(class hkMatrix3const &)
//{
//    mangled_ppc("?setInertiaInvLocal@hkpSphereMotion@@UAAXABVhkMatrix3@@@Z");
//};

//public: virtual void hkpSphereMotion::getInertiaInvLocal(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaInvLocal@hkpSphereMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpSphereMotion::getInertiaInvWorld(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaInvWorld@hkpSphereMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpSphereMotion::applyPointImpulse(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?applyPointImpulse@hkpSphereMotion@@UAAXABVhkVector4@@0@Z");
//};

//public: virtual void hkpSphereMotion::applyAngularImpulse(class hkVector4const &)
//{
//    mangled_ppc("?applyAngularImpulse@hkpSphereMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpSphereMotion::applyForce(float, class hkVector4const &)
//{
//    mangled_ppc("?applyForce@hkpSphereMotion@@UAAXMABVhkVector4@@@Z");
//};

//public: virtual void hkpSphereMotion::applyForce(float, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?applyForce@hkpSphereMotion@@UAAXMABVhkVector4@@0@Z");
//};

//public: virtual void hkpSphereMotion::applyTorque(float, class hkVector4const &)
//{
//    mangled_ppc("?applyTorque@hkpSphereMotion@@UAAXMABVhkVector4@@@Z");
//};

//public: virtual void hkpSphereMotion::getProjectedPointVelocity(class hkVector4const &, class hkVector4const &, float &, float &) const
//{
//    mangled_ppc("?getProjectedPointVelocity@hkpSphereMotion@@UBAXABVhkVector4@@0AAM1@Z");
//};

