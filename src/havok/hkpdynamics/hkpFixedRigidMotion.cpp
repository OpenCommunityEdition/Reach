/* ---------- headers */

#include "havok\hkpdynamics\hkpFixedRigidMotion.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkError.h"
#define __FILE_HAVOK__ ".\\Motion\\Rigid\\hkpFixedRigidMotion.cpp"

hkpFixedRigidMotion::hkpFixedRigidMotion(hkVector4 const & position, hkQuaternion const & rotation)
    : hkpKeyframedRigidMotion(position, rotation)
{
    m_type = MOTION_FIXED;
}

void hkpFixedRigidMotion::setStepPosition(float position, float deltaTime)
{
    // Fixed bodies keep the same position throughout a step.
}

void hkpFixedRigidMotion::getPositionAndVelocities(hkpMotion * motion)
{
    motion->m_motionState = m_motionState;
    motion->m_linearVelocity.setZero4();
    motion->m_angularVelocity.setZero4();
}

void hkpFixedRigidMotion::setLinearVelocity(hkVector4 const & velocity)
{
    char buffer[512];
    hkErrStream message(buffer, sizeof(buffer));
    message << "Do not call setLinearVelocity on a fixed object(hkpFixedRigidMotion)";
#line 37
    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xdbc34901, buffer, __FILE_HAVOK__, __LINE__);
}

void hkpFixedRigidMotion::setAngularVelocity(hkVector4 const & velocity)
{
    char buffer[512];
    hkErrStream message(buffer, sizeof(buffer));
    message << "Do not call setAngularVelocity on a fixed object(hkpFixedRigidMotion)";
#line 42
    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xdbc34902, buffer, __FILE_HAVOK__, __LINE__);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpFixedRigidMotion::hkpFixedRigidMotion(class hkVector4const &, class hkQuaternion const &);
// public: virtual void hkpFixedRigidMotion::setStepPosition(float, float);
// public: virtual void hkpFixedRigidMotion::getPositionAndVelocities(class hkpMotion *);
// public: virtual void hkpFixedRigidMotion::setLinearVelocity(class hkVector4const &);
// public: virtual void hkpFixedRigidMotion::setAngularVelocity(class hkVector4const &);

//public: hkpFixedRigidMotion::hkpFixedRigidMotion(class hkVector4const &, class hkQuaternion const &)
//{
//    mangled_ppc("??0hkpFixedRigidMotion@@QAA@ABVhkVector4@@ABVhkQuaternion@@@Z");
//};

//public: virtual void hkpFixedRigidMotion::setStepPosition(float, float)
//{
//    mangled_ppc("?setStepPosition@hkpFixedRigidMotion@@UAAXMM@Z");
//};

//public: virtual void hkpFixedRigidMotion::getPositionAndVelocities(class hkpMotion *)
//{
//    mangled_ppc("?getPositionAndVelocities@hkpFixedRigidMotion@@UAAXPAVhkpMotion@@@Z");
//};

//public: virtual void hkpFixedRigidMotion::setLinearVelocity(class hkVector4const &)
//{
//    mangled_ppc("?setLinearVelocity@hkpFixedRigidMotion@@UAAXABVhkVector4@@@Z");
//};

//public: virtual void hkpFixedRigidMotion::setAngularVelocity(class hkVector4const &)
//{
//    mangled_ppc("?setAngularVelocity@hkpFixedRigidMotion@@UAAXABVhkVector4@@@Z");
//};

