/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpVehicle\hkpVehicleDefaultAerodynamics.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"
#include "havok/hkpVehicle/hkpVehicleData.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpVehicleAerodynamics::hkpVehicleAerodynamics()
{
}

hkpVehicleDefaultAerodynamics::hkpVehicleDefaultAerodynamics()
{
    m_airDensity = 0.f;
    m_frontalArea = 0.f;
    m_dragCoefficient = 0.f;
    m_liftCoefficient = 0.f;
    reinterpret_cast<hkVector4 &>(m_extraGravityws).setZero4();
}

float hkpVehicleDefaultAerodynamics::calcAerodynamicDrag(float forwardSpeed) const
{
    float drag = -0.5f * m_airDensity * m_dragCoefficient * m_frontalArea * hkMath::fabs(forwardSpeed) * forwardSpeed;
    return drag;
}

float hkpVehicleDefaultAerodynamics::calcAerodynamicLift(float forwardSpeed) const
{
    float lift = 0.5f * m_airDensity * m_liftCoefficient * m_frontalArea * forwardSpeed * forwardSpeed;
    return lift;
}

void hkpVehicleDefaultAerodynamics::calcAerodynamics(float deltaTime, hkpVehicleInstance const * vehicle, AerodynamicsDragOutput & output)
{
    hkpRigidBody * body = vehicle->getChassis();
    hkTransform const & chassisTrans = body->getTransform();
    hkVector4 const & forwardCS = vehicle->m_data->m_chassisOrientation.getColumn(1);
    hkVector4 const & upDirection = vehicle->m_data->m_chassisOrientation.getColumn(0);
    hkVector4 fwdWorld;
    hkVector4 upWorldVector;
    fwdWorld._setRotatedDir(chassisTrans.getRotation(), forwardCS);
    upWorldVector._setRotatedDir(chassisTrans.getRotation(), upDirection);
    hkVector4 const & bodyVelocity = body->getLinearVelocity();
    float forwardSpeed = bodyVelocity.dot3(fwdWorld);
    float dragMagnitude = calcAerodynamicDrag(forwardSpeed);
    float liftScalar = calcAerodynamicLift(forwardSpeed);
    output.m_aerodynamicsForce.setMul4(dragMagnitude, fwdWorld);
    output.m_aerodynamicsForce.addMul4(liftScalar, upWorldVector);
    output.m_aerodynamicsForce.addMul4(body->getMass(), reinterpret_cast<hkVector4 &>(m_extraGravityws));
    output.m_aerodynamicsTorque.setZero4();
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpVehicleDefaultAerodynamics::hkpVehicleDefaultAerodynamics(void);
// public: virtual float hkpVehicleDefaultAerodynamics::calcAerodynamicDrag(float) const;
// public: virtual float hkpVehicleDefaultAerodynamics::calcAerodynamicLift(float) const;
// public: virtual void hkpVehicleDefaultAerodynamics::calcAerodynamics(float, class hkpVehicleInstance const *, struct hkpVehicleAerodynamics::AerodynamicsDragOutput &);
// protected: hkpVehicleAerodynamics::hkpVehicleAerodynamics(void);

//public: hkpVehicleDefaultAerodynamics::hkpVehicleDefaultAerodynamics(void)
//{
//    mangled_ppc("??0hkpVehicleDefaultAerodynamics@@QAA@XZ");
//};

//public: virtual float hkpVehicleDefaultAerodynamics::calcAerodynamicDrag(float) const
//{
//    mangled_ppc("?calcAerodynamicDrag@hkpVehicleDefaultAerodynamics@@UBAMM@Z");
//};

//public: virtual float hkpVehicleDefaultAerodynamics::calcAerodynamicLift(float) const
//{
//    mangled_ppc("?calcAerodynamicLift@hkpVehicleDefaultAerodynamics@@UBAMM@Z");
//};

//public: virtual void hkpVehicleDefaultAerodynamics::calcAerodynamics(float, class hkpVehicleInstance const *, struct hkpVehicleAerodynamics::AerodynamicsDragOutput &)
//{
//    mangled_ppc("?calcAerodynamics@hkpVehicleDefaultAerodynamics@@UAAXMPBVhkpVehicleInstance@@AAUAerodynamicsDragOutput@hkpVehicleAerodynamics@@@Z");
//};

//protected: hkpVehicleAerodynamics::hkpVehicleAerodynamics(void)
//{
//    mangled_ppc("??0hkpVehicleAerodynamics@@IAA@XZ");
//};
