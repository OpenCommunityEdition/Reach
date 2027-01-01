/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpdynamics\hkpCharacterMotion.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMathTypes.h"
#define __FILE_HAVOK__ ".\\Motion\\Rigid\\hkpCharacterMotion.cpp"

#include "havok/hkbase/hkMath.h"
#include <float.h>

void hkpCharacterMotion::getInertiaLocal(hkMatrix3 & inertia) const
{
    float value = 1.0f / m_inertiaAndMassInv(0);
    inertia.setDiagonal(value, value, value);
}

void hkpCharacterMotion::getInertiaWorld(hkMatrix3 & inertia) const
{
    float value = 1.0f / m_inertiaAndMassInv(0);
    inertia.setDiagonal(value, value, value);
}

void hkpCharacterMotion::setInertiaLocal(hkMatrix3 const & inertia)
{
    float value = hkMath::max2(hkMath::max2(inertia(0, 0), inertia(1, 1)), inertia(2, 2));
    float inverse;
    if (value > 0.0f)
    {
        inverse = 1.0f / value;
    }
    else
    {
#line 54
        HK_ASSERT2(0x7163b90d, 0, "Cannot set inertia of Oriented Particle: Diagonal of inertia tensor must have at least one positive element!");
        inverse = 0.0f;
    }
    m_inertiaAndMassInv(0) = inverse;
    m_inertiaAndMassInv(1) = inverse;
    m_inertiaAndMassInv(2) = inverse;
}

void hkpCharacterMotion::setInertiaInvLocal(hkMatrix3 const & inertiaInv)
{
    float inverse = hkMath::min2(hkMath::min2(inertiaInv(0, 0), inertiaInv(1, 1)), inertiaInv(2, 2));
    m_inertiaAndMassInv(0) = inverse;
    m_inertiaAndMassInv(1) = inverse;
    m_inertiaAndMassInv(2) = inverse;
}

void hkpCharacterMotion::getInertiaInvLocal(hkMatrix3 & inertiaInv) const
{
    float value = m_inertiaAndMassInv(0);
    inertiaInv.setDiagonal(value, value, value);
}

void hkpCharacterMotion::getInertiaInvWorld(hkMatrix3 & inertiaInv) const
{
    float value = m_inertiaAndMassInv(0);
    inertiaInv.setDiagonal(value, value, value);
}

void hkpCharacterMotion::applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point)
{
    m_linearVelocity.addMul4(getMassInv(), impulse);
    hkVector4 r;
    r.setSub4(point, getCenterOfMassInWorld());
    hkVector4 angularImpulse;
    angularImpulse.setCross(r, impulse);
    m_angularVelocity.addMul4(m_inertiaAndMassInv, angularImpulse);
}

void hkpCharacterMotion::applyAngularImpulse(hkVector4 const & impulse)
{
    m_angularVelocity.addMul4(m_inertiaAndMassInv, impulse);
}

void hkpCharacterMotion::applyForce(float deltaTime, hkVector4 const & force)
{
    hkVector4 impulse;
    impulse.setMul4(deltaTime, force);
    m_linearVelocity.addMul4(getMassInv(), impulse);
}

void hkpCharacterMotion::applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point)
{
    hkVector4 impulse;
    impulse.setMul4(deltaTime, force);
    applyPointImpulse(impulse, point);
}

void hkpCharacterMotion::applyTorque(float deltaTime, hkVector4 const & torque)
{
    hkVector4 impulse;
    impulse.setMul4(deltaTime, torque);
    applyAngularImpulse(impulse);
}

void hkpCharacterMotion::getProjectedPointVelocity(hkVector4 const & point, hkVector4 const & normal, float & velocity, float & invVirtualMass) const
{
    hkVector4 relativePosition;
    relativePosition.setSub4(point, getCenterOfMassInWorld());
    hkVector4 angular;
    angular.setCross(normal, relativePosition);
    float projectedVelocity = angular.dot3(m_angularVelocity) + m_linearVelocity.dot3(normal);
    velocity = projectedVelocity;
    invVirtualMass = m_inertiaAndMassInv(3);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual void hkpCharacterMotion::getInertiaLocal(class hkMatrix3&) const;
// public: virtual void hkpCharacterMotion::getInertiaWorld(class hkMatrix3&) const;
// public: virtual void hkpCharacterMotion::setInertiaLocal(class hkMatrix3const &);
// public: virtual void hkpCharacterMotion::setInertiaInvLocal(class hkMatrix3const &);
// public: virtual void hkpCharacterMotion::getInertiaInvLocal(class hkMatrix3&) const;
// public: virtual void hkpCharacterMotion::getInertiaInvWorld(class hkMatrix3&) const;
// public: virtual void hkpCharacterMotion::applyPointImpulse(class hkVector4const &, class hkVector4const &);
// public: virtual void hkpCharacterMotion::applyAngularImpulse(class hkVector4const &);
// public: virtual void hkpCharacterMotion::applyForce(float, class hkVector4const &);
// public: virtual void hkpCharacterMotion::applyForce(float, class hkVector4const &, class hkVector4const &);
// public: virtual void hkpCharacterMotion::applyTorque(float, class hkVector4const &);
// public: virtual void hkpCharacterMotion::getProjectedPointVelocity(class hkVector4const &, class hkVector4const &, float &, float &) const;

//public: virtual void hkpCharacterMotion::getInertiaLocal(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaLocal@hkpCharacterMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpCharacterMotion::getInertiaWorld(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaWorld@hkpCharacterMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpCharacterMotion::setInertiaLocal(class hkMatrix3const &)
//{
//    mangled_ppc("?setInertiaLocal@hkpCharacterMotion@@UAAXABVhkMatrix3@@@Z");
//};

//public: virtual void hkpCharacterMotion::setInertiaInvLocal(class hkMatrix3const &)
//{
//    mangled_ppc("?setInertiaInvLocal@hkpCharacterMotion@@UAAXABVhkMatrix3@@@Z");
//};

//public: virtual void hkpCharacterMotion::getInertiaInvLocal(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaInvLocal@hkpCharacterMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpCharacterMotion::getInertiaInvWorld(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaInvWorld@hkpCharacterMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpCharacterMotion::applyPointImpulse(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?applyPointImpulse@hkpCharacterMotion@@UAAXABVhkVector4@@0@Z");
//};

//public: virtual void hkpCharacterMotion::applyAngularImpulse(class hkVector4const &)
//{
//    mangled_ppc("?applyAngularImpulse@hkpCharacterMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpCharacterMotion::applyForce(float, class hkVector4const &)
//{
//    mangled_ppc("?applyForce@hkpCharacterMotion@@UAAXMABVhkVector4@@@Z");
//};

//public: virtual void hkpCharacterMotion::applyForce(float, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?applyForce@hkpCharacterMotion@@UAAXMABVhkVector4@@0@Z");
//};

//public: virtual void hkpCharacterMotion::applyTorque(float, class hkVector4const &)
//{
//    mangled_ppc("?applyTorque@hkpCharacterMotion@@UAAXMABVhkVector4@@@Z");
//};

//public: virtual void hkpCharacterMotion::getProjectedPointVelocity(class hkVector4const &, class hkVector4const &, float &, float &) const
//{
//    mangled_ppc("?getProjectedPointVelocity@hkpCharacterMotion@@UBAXABVhkVector4@@0AAM1@Z");
//};

