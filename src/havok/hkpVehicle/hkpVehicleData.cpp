/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include <float.h>
#include "havok/hkpVehicle/hkpVehicleData.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"

#define HK_REAL_EPSILON FLT_EPSILON
#define __FILE_HAVOK__ ".\\hkpVehicleData.cpp"

/* ---------- public code */

hkpVehicleData::hkpVehicleData()
{
    m_numWheels = 0;
    m_chassisOrientation.setZero();
    m_torqueRollFactor = 0.0f;
    m_torquePitchFactor = 0.0f;
    m_torqueYawFactor = 1.0f;
    m_extraTorqueFactor = 0.0f;
    m_maxVelocityForPositionalFriction = 10.0f;
    m_chassisUnitInertiaYaw = 1.0f;
    m_chassisUnitInertiaRoll = 1.0f;
    m_chassisUnitInertiaPitch = 1.0f;
    m_frictionEqualizer = 0.0f;
    m_normalClippingAngleCos = 0.1f;
    m_chassisFrictionInertiaInvDiag.setZero4();
    m_gravity.setZero4();
    m_alreadyInitialised = false;
    m_maxFrictionSolverMassRatio = 30.0f;
}

void hkpVehicleData::init(hkArray<hkpVehicleSuspension::SuspensionWheelParameters> const & suspension, hkpRigidBody * chassis)
{
#line 41
    HK_ASSERT(0x3f55ea27, !m_alreadyInitialised);
    m_alreadyInitialised = true;

#line 48
    HK_ASSERT(0x37c79b1e, m_numWheels > 0);
    HK_ASSERT(0x70620a0b, m_wheelParams.getSize() == m_numWheels);

    float determinant;
    {
        hkVector4 cross;
        cross.setCross(m_chassisOrientation.getColumn(1), m_chassisOrientation.getColumn(2));
        determinant = m_chassisOrientation.getColumn(0).dot3(cross);
    }
#line 59
    HK_ASSERT2(0x65456786, hkMath::fabs(determinant) > HK_REAL_EPSILON * 100, " Please specify a non-zero rotation for the chassis orientation system.");

    int numAxles = 0;
    int i;
    for (i = 0; i < m_numWheels; ++i)
    {
        int axle = m_wheelParams[i].m_axle;
        if (axle + 1 > numAxles)
            numAxles = axle + 1;
    }
    if (numAxles > m_numWheelsPerAxle.getSize())
        m_numWheelsPerAxle.setSize(numAxles);
    for (int a = 0; a < m_numWheelsPerAxle.getSize(); ++a)
        m_numWheelsPerAxle[a] = 0;
    for (i = 0; i < m_numWheels; ++i)
    {
        int axle = m_wheelParams[i].m_axle;
        ++m_numWheelsPerAxle[axle];
    }

    {
        // Retail init calls hkMatrix3() and setIdentity() at +0x3cc and +0x3d4.
        hkMatrix3 identity;
        identity.setIdentity();
        hkVector4 vertical, absForward, rightAxis;
        vertical.setAbs4(m_chassisOrientation.getColumn(0));
        absForward.setAbs4(m_chassisOrientation.getColumn(1));
        rightAxis.setAbs4(m_chassisOrientation.getColumn(2));
#line 113
        HK_ASSERT2(0x5adbef9e, m_torqueYawFactor != 0.0f, "m_torqueYawFactor cannot be zero! Leave at default or change value.");

        hkVector4 invInertia;
        invInertia.setMul4(m_torqueYawFactor / m_chassisUnitInertiaYaw, vertical);
        invInertia.addMul4(m_torqueRollFactor / m_chassisUnitInertiaRoll, absForward);
        invInertia.addMul4(m_torquePitchFactor / m_chassisUnitInertiaPitch, rightAxis);
        invInertia(3) = 1.0f;
        m_chassisFrictionInertiaInvDiag.setMul4(1.0f / chassis->getMass(), invInertia);
    }

    {
        hkpVehicleFrictionDescription::Cinfo info;
        info.m_chassisCenterOfMass = chassis->getCenterOfMassLocal();
        {
            hkRotation const & chassisBasis = chassis->getTransform().getRotation();
            hkVector4 const & diag = m_chassisFrictionInertiaInvDiag;
            hkMatrix3 scaled;
            scaled.getColumn(0).setMul4(diag(0), chassisBasis.getColumn(0));
            scaled.getColumn(1).setMul4(diag(1), chassisBasis.getColumn(1));
            scaled.getColumn(2).setMul4(diag(2), chassisBasis.getColumn(2));
            info.m_chassisInertiaInv.setMulInverse(scaled, chassisBasis);
        }
        info.m_chassisMassInv = chassis->getMassInv();
        info.m_chassisUp.setAbs4(m_chassisOrientation.getColumn(0));
        info.m_chassisForward.setAbs4(m_chassisOrientation.getColumn(1));
        info.m_chassisRight.setAbs4(m_chassisOrientation.getColumn(2));
        info.m_frictionEqualizer = m_frictionEqualizer;
        for (int axle = 0; axle < 2; ++axle)
            info.m_wheelAxleAngularInertia[axle] = 0.0f;
        for (int wheel = 0; wheel < m_numWheels; ++wheel)
        {
            int axle = m_wheelParams[wheel].m_axle;
            info.m_wheelRadius[axle] = m_wheelParams[wheel].m_radius;
            info.m_wheelPosition[axle].setAddMul4(suspension[wheel].m_hardpointChassisSpace,
                suspension[wheel].m_directionChassisSpace, suspension[wheel].m_length);
            info.m_wheelAxleAngularInertia[axle] += m_wheelParams[wheel].m_radius * m_wheelParams[wheel].m_mass;
        }
        hkVehicleFrictionDescriptionInitValues(info, m_frictionDescription);
    }
}
