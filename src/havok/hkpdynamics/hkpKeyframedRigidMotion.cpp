/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpdynamics\hkpKeyframedRigidMotion.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMathTypes.h"
#define __FILE_HAVOK__ ".\\Motion\\Rigid\\hkpKeyframedRigidMotion.cpp"

hkpKeyframedRigidMotion::hkpKeyframedRigidMotion(hkVector4 const & position, hkQuaternion const & rotation)
    : hkpMotion(position, rotation, false)
{
    m_savedMotion = HK_NULL;
    m_savedQualityTypeIndex = 0;
    m_inertiaAndMassInv.setZero4();
    m_type = MOTION_KEYFRAMED;
}

hkpKeyframedRigidMotion::~hkpKeyframedRigidMotion()
{
    if (m_savedMotion)
    {
        m_savedMotion->removeReference();
    }
}

void hkpKeyframedRigidMotion::setMass(float mass)
{
#line 37
    HK_ASSERT2(0xad67f4d3, 0, "Error: do not call setMass on a fixed or keyframed object(hkpKeyframedRigidMotion)");
}

void hkpKeyframedRigidMotion::setMassInv(float massInv)
{
#line 42
    HK_ASSERT2(0xad67f4d4, 0, "Error: do not call setMassInv on a fixed or keyframed object(hkpKeyframedRigidMotion)");
}

void hkpKeyframedRigidMotion::setInertiaLocal(hkMatrix3 const & inertia)
{
#line 63
    HK_ASSERT2(0x28204ab9, 0, "Error: do not call setInertiaLocal on a fixed of keyframed object (hkpKeyframedRigidMotion)");
}

void hkpKeyframedRigidMotion::setInertiaInvLocal(hkMatrix3 const & inertiaInv)
{
#line 69
    HK_ASSERT2(0x7b611123, 0, "Error: do not call setInertiaInvLocal on a fixed or keyframed object (hkpKeyframedRigidMotion)");
}

void hkpKeyframedRigidMotion::getInertiaLocal(hkMatrix3 & inertia) const
{
    inertia.setZero();
}

void hkpKeyframedRigidMotion::getInertiaWorld(hkMatrix3 & inertia) const
{
    inertia.setZero();
}

void hkpKeyframedRigidMotion::getInertiaInvLocal(hkMatrix3 & inertiaInv) const
{
    inertiaInv.setZero();
}

void hkpKeyframedRigidMotion::getInertiaInvWorld(hkMatrix3 & inertiaInv) const
{
    inertiaInv.setZero();
}

// A keyframed body follows its prescribed motion regardless of external forces.
void hkpKeyframedRigidMotion::applyLinearImpulse(hkVector4 const & impulse)
{
}

void hkpKeyframedRigidMotion::applyPointImpulse(hkVector4 const & impulse, hkVector4 const & point)
{
}

void hkpKeyframedRigidMotion::applyAngularImpulse(hkVector4 const & impulse)
{
}

void hkpKeyframedRigidMotion::applyForce(float deltaTime, hkVector4 const & force)
{
}

void hkpKeyframedRigidMotion::applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & point)
{
}

void hkpKeyframedRigidMotion::applyTorque(float deltaTime, hkVector4 const & torque)
{
}

void hkpKeyframedRigidMotion::setStepPosition(float position, float deltaTime)
{
    // The step position is prescribed by the keyframe.
}

void hkpKeyframedRigidMotion::setStoredMotion(hkpMaxSizeMotion * motion)
{
    if (motion)
    {
        motion->addReference();
    }
    if (m_savedMotion)
    {
        m_savedMotion->removeReference();
    }
    m_savedMotion = motion;
}

void hkpKeyframedRigidMotion::getProjectedPointVelocity(hkVector4 const & point, hkVector4 const & normal, float & velocity, float & invVirtualMass) const
{
    hkVector4 relativePosition;
    relativePosition.setSub4(point, getCenterOfMassInWorld());
    hkVector4 angular;
    angular.setCross(normal, relativePosition);
    float projectedVelocity = angular.dot3(m_angularVelocity) + m_linearVelocity.dot3(normal);
    velocity = projectedVelocity;
    invVirtualMass = 0.0f;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpKeyframedRigidMotion::hkpKeyframedRigidMotion(class hkVector4const &, class hkQuaternion const &);
// public: virtual hkpKeyframedRigidMotion::~hkpKeyframedRigidMotion(void);
// public: virtual void hkpKeyframedRigidMotion::setMass(float);
// public: virtual void hkpKeyframedRigidMotion::setMassInv(float);
// public: virtual void hkpKeyframedRigidMotion::getInertiaLocal(class hkMatrix3&) const;
// public: virtual void hkpKeyframedRigidMotion::getInertiaWorld(class hkMatrix3&) const;
// public: virtual void hkpKeyframedRigidMotion::setInertiaLocal(class hkMatrix3const &);
// public: virtual void hkpKeyframedRigidMotion::setInertiaInvLocal(class hkMatrix3const &);
// public: virtual void hkpKeyframedRigidMotion::getInertiaInvLocal(class hkMatrix3&) const;
// public: virtual void hkpKeyframedRigidMotion::getInertiaInvWorld(class hkMatrix3&) const;
// public: virtual void hkpKeyframedRigidMotion::applyLinearImpulse(class hkVector4const &);
// public: virtual void hkpKeyframedRigidMotion::applyPointImpulse(class hkVector4const &, class hkVector4const &);
// public: virtual void hkpKeyframedRigidMotion::applyAngularImpulse(class hkVector4const &);
// public: virtual void hkpKeyframedRigidMotion::applyForce(float, class hkVector4const &);
// public: virtual void hkpKeyframedRigidMotion::applyForce(float, class hkVector4const &, class hkVector4const &);
// public: virtual void hkpKeyframedRigidMotion::applyTorque(float, class hkVector4const &);
// public: virtual void hkpKeyframedRigidMotion::setStepPosition(float, float);
// public: virtual void hkpKeyframedRigidMotion::setStoredMotion(class hkpMaxSizeMotion *);
// public: virtual void hkpKeyframedRigidMotion::getProjectedPointVelocity(class hkVector4const &, class hkVector4const &, float &, float &) const;

//public: hkpKeyframedRigidMotion::hkpKeyframedRigidMotion(class hkVector4const &, class hkQuaternion const &)
//{
//    mangled_ppc("??0hkpKeyframedRigidMotion@@QAA@ABVhkVector4@@ABVhkQuaternion@@@Z");
//};

//public: virtual hkpKeyframedRigidMotion::~hkpKeyframedRigidMotion(void)
//{
//    mangled_ppc("??1hkpKeyframedRigidMotion@@UAA@XZ");
//};

//public: virtual void hkpKeyframedRigidMotion::setMass(float)
//{
//    mangled_ppc("?setMass@hkpKeyframedRigidMotion@@UAAXM@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::setMassInv(float)
//{
//    mangled_ppc("?setMassInv@hkpKeyframedRigidMotion@@UAAXM@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::getInertiaLocal(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaLocal@hkpKeyframedRigidMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::getInertiaWorld(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaWorld@hkpKeyframedRigidMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::setInertiaLocal(class hkMatrix3const &)
//{
//    mangled_ppc("?setInertiaLocal@hkpKeyframedRigidMotion@@UAAXABVhkMatrix3@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::setInertiaInvLocal(class hkMatrix3const &)
//{
//    mangled_ppc("?setInertiaInvLocal@hkpKeyframedRigidMotion@@UAAXABVhkMatrix3@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::getInertiaInvLocal(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaInvLocal@hkpKeyframedRigidMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::getInertiaInvWorld(class hkMatrix3&) const
//{
//    mangled_ppc("?getInertiaInvWorld@hkpKeyframedRigidMotion@@UBAXAAVhkMatrix3@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::applyLinearImpulse(class hkVector4const &)
//{
//    mangled_ppc("?applyLinearImpulse@hkpKeyframedRigidMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::applyPointImpulse(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?applyPointImpulse@hkpKeyframedRigidMotion@@UAAXABVhkVector4@@0@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::applyAngularImpulse(class hkVector4const &)
//{
//    mangled_ppc("?applyAngularImpulse@hkpKeyframedRigidMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::applyForce(float, class hkVector4const &)
//{
//    mangled_ppc("?applyForce@hkpKeyframedRigidMotion@@UAAXMABVhkVector4@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::applyForce(float, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?applyForce@hkpKeyframedRigidMotion@@UAAXMABVhkVector4@@0@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::applyTorque(float, class hkVector4const &)
//{
//    mangled_ppc("?applyTorque@hkpKeyframedRigidMotion@@UAAXMABVhkVector4@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::setStepPosition(float, float)
//{
//    mangled_ppc("?setStepPosition@hkpKeyframedRigidMotion@@UAAXMM@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::setStoredMotion(class hkpMaxSizeMotion *)
//{
//    mangled_ppc("?setStoredMotion@hkpKeyframedRigidMotion@@UAAXPAVhkpMaxSizeMotion@@@Z");
//};

//public: virtual void hkpKeyframedRigidMotion::getProjectedPointVelocity(class hkVector4const &, class hkVector4const &, float &, float &) const
//{
//    mangled_ppc("?getProjectedPointVelocity@hkpKeyframedRigidMotion@@UBAXABVhkVector4@@0AAM1@Z");
//};

