/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpVehicle\hkpVehicleDefaultVelocityDamper.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpVehicleVelocityDamper::hkpVehicleVelocityDamper()
{
}

hkpVehicleDefaultVelocityDamper::hkpVehicleDefaultVelocityDamper()
{
    m_normalSpinDamping = 0.f;
    m_collisionSpinDamping = 0.f;
    m_collisionThreshold = 1.f;
}

void hkpVehicleDefaultVelocityDamper::applyVelocityDamping(float deltaTime, hkpVehicleInstance & vehicle)
{
    hkpRigidBody * chassis = vehicle.getChassis();
    hkVector4 spin;
    // Copy the 128-bit vector quad directly (matches Xbox 360 __vector4 m_quad while keeping hkVector4::m_quad as float[4]).
    *reinterpret_cast<__vector4 *>(&spin) = *reinterpret_cast<__vector4 const *>(&chassis->getAngularVelocity());
    float speedSquared = spin.lengthSquared3();
    hkVector4 newVelocity;
    {
        float scale;
        if (speedSquared > m_collisionThreshold * m_collisionThreshold)
        {
            scale = hkMath::max2(0.f, 1.f - deltaTime * m_collisionSpinDamping);
        }
        else
        {
            scale = hkMath::max2(0.f, 1.f - deltaTime * m_normalSpinDamping);
        }
        newVelocity.setMul4(scale, spin);
    }
    chassis->setAngularVelocity(newVelocity);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpVehicleDefaultVelocityDamper::hkpVehicleDefaultVelocityDamper(void);
// public: virtual void hkpVehicleDefaultVelocityDamper::applyVelocityDamping(float, class hkpVehicleInstance &);
// protected: hkpVehicleVelocityDamper::hkpVehicleVelocityDamper(void);

//public: hkpVehicleDefaultVelocityDamper::hkpVehicleDefaultVelocityDamper(void)
//{
//    mangled_ppc("??0hkpVehicleDefaultVelocityDamper@@QAA@XZ");
//};

//public: virtual void hkpVehicleDefaultVelocityDamper::applyVelocityDamping(float, class hkpVehicleInstance &)
//{
//    mangled_ppc("?applyVelocityDamping@hkpVehicleDefaultVelocityDamper@@UAAXMAAVhkpVehicleInstance@@@Z");
//};

//protected: hkpVehicleVelocityDamper::hkpVehicleVelocityDamper(void)
//{
//    mangled_ppc("??0hkpVehicleVelocityDamper@@IAA@XZ");
//};
