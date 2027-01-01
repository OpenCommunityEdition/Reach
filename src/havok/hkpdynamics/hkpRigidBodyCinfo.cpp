/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpdynamics\hkpRigidBodyCinfo.h"

#include "havok/hkputilities/hkpInertiaTensorComputer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpRigidBodyCinfo::hkpRigidBodyCinfo()
{
    m_position.setZero4();
    m_rotation.setIdentity();
    m_linearVelocity.setZero4();
    m_angularVelocity.setZero4();
    m_inertiaTensor.setDiagonal(1.0f, 1.0f, 1.0f);
    m_centerOfMass.setZero4();

    m_mass = 1.0f;
    m_linearDamping = 0.0f;
    m_angularDamping = 0.05f;
    m_gravityFactor = 1.0f;
    m_friction = 0.5f;
    m_restitution = 0.4f;
    m_maxLinearVelocity = 200.0f;
    m_maxAngularVelocity = 200.0f;
    m_allowedPenetrationDepth = -1.0f;

    m_motionType = hkpMotion::MOTION_DYNAMIC;
    m_enableDeactivation = true;
    m_solverDeactivation = SOLVER_DEACTIVATION_LOW;
    m_qualityType = HK_COLLIDABLE_QUALITY_INVALID;
    m_collisionResponse = hkpMaterial::RESPONSE_SIMPLE_CONTACT;
    m_contactPointCallbackDelay = 0xffff;
    m_collisionFilterInfo = 0;
    m_shape = HK_NULL;
    m_localFrame = HK_NULL;
    m_autoRemoveLevel = 0;
    m_responseModifierFlags = 0;
    m_numShapeKeysInContactPointProperties = 0;
    m_forceCollideOntoPpu = false;
}

void hkpRigidBodyCinfo::setMassProperties(hkpMassProperties const & properties)
{
    m_mass = properties.m_mass;
    m_inertiaTensor = properties.m_inertiaTensor;
    m_centerOfMass = properties.m_centerOfMass;
}

void hkpRigidBodyCinfo::setTransform(hkTransform const & transform)
{
    m_position = transform.getTranslation();
    m_rotation.set(transform.getRotation());
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpRigidBodyCinfo::hkpRigidBodyCinfo(void);
// public: void hkpRigidBodyCinfo::setMassProperties(struct hkpMassProperties const &);
// public: void hkpRigidBodyCinfo::setTransform(class hkTransform const &);
// public: hkEnum<enum hkpMotion::MotionType, signed char>::hkEnum<enum hkpMotion::MotionType, signed char>(void);
// public: hkEnum<enum hkpRigidBodyCinfo::SolverDeactivation, signed char>::hkEnum<enum hkpRigidBodyCinfo::SolverDeactivation, signed char>(void);
// public: hkEnum<enum hkpCollidableQualityType, signed char>::hkEnum<enum hkpCollidableQualityType, signed char>(void);

//public: hkpRigidBodyCinfo::hkpRigidBodyCinfo(void)
//{
//    mangled_ppc("??0hkpRigidBodyCinfo@@QAA@XZ");
//};

//public: void hkpRigidBodyCinfo::setMassProperties(struct hkpMassProperties const &)
//{
//    mangled_ppc("?setMassProperties@hkpRigidBodyCinfo@@QAAXABUhkpMassProperties@@@Z");
//};

//public: void hkpRigidBodyCinfo::setTransform(class hkTransform const &)
//{
//    mangled_ppc("?setTransform@hkpRigidBodyCinfo@@QAAXABVhkTransform@@@Z");
//};

//public: hkEnum<enum hkpMotion::MotionType, signed char>::hkEnum<enum hkpMotion::MotionType, signed char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4MotionType@hkpMotion@@C@@QAA@XZ");
//};

//public: hkEnum<enum hkpRigidBodyCinfo::SolverDeactivation, signed char>::hkEnum<enum hkpRigidBodyCinfo::SolverDeactivation, signed char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4SolverDeactivation@hkpRigidBodyCinfo@@C@@QAA@XZ");
//};

//public: hkEnum<enum hkpCollidableQualityType, signed char>::hkEnum<enum hkpCollidableQualityType, signed char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4hkpCollidableQualityType@@C@@QAA@XZ");
//};

