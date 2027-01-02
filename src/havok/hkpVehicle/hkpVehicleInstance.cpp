#define HK_VEHICLE_INSTANCE_INTERNAL
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok/hkbase/hkBaseTypes.h"
template<>
struct hkIsPodType<hkBool> : public hkTraitBool<true>
{
};

#include "havok/hkpVehicle/hkpVehicleInstance.h"
#include "havok/hkpVehicle/hkpVehicleData.h"
#include "havok/hkpVehicle/hkpVehicleDefaultEngine.h"
#include "havok/hkpVehicle/hkpVehicleDefaultVelocityDamper.h"
#include "havok/hkpVehicle/hkpTyremarksInfo.h"
#include "havok/hkpconstraintsolver/hkpVehicleFrictionSolver.h"
#include "havok/hkpconstraintsolver/hkpVelocityAccumulator.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkMath.h"

extern __vector4 const hkQuadReal0100;

extern "C" hkpVelocityAccumulator * hkRigidMotionUtilApplyForcesAndBuildAccumulators(
    hkStepInfo const & info, hkpMotion * const * motions, int numMotions, int motionOffset,
    hkpVelocityAccumulator * accumulators);

#define __FILE_HAVOK__ ".\\hkpVehicleInstance.cpp"

/* ---------- public code */

hkpVehicleInstance::hkpVehicleInstance(hkpRigidBody * chassis)
    : hkpUnaryAction(chassis, 0)
{
    m_data = 0;
    m_driverInput = 0;
    m_steering = 0;
    m_engine = 0;
    m_transmission = 0;
    m_brake = 0;
    m_suspension = 0;
    m_aerodynamics = 0;
    m_wheelCollide = 0;
    m_tyreMarks = 0;
    m_velocityDamper = 0;
    m_deviceStatus = 0;
}

void hkpVehicleInstance::setChassis(hkpRigidBody * chassis)
{
    setEntity(chassis);
}

void hkpVehicleInstance::WheelInfo::init()
{
    hkVector4 up;
    up = hkQuadReal0100;
    m_contactPoint.set(hkVector4::getZero(), up, 1.0f);
    m_contactFriction = 0.0f;
    m_contactBody = 0;
    m_contactShapeKey[0] = 0xffffffffu;
    m_rayEndPointWs.setZero4();
    m_hardPointWs.setZero4();
    m_rayEndPointWs.setZero4();
    m_currentSuspensionLength = 0.0f;
    m_suspensionDirectionWs.setZero4();
    m_spinAxisChassisSpace.setZero4();
    m_spinAxisWs.setZero4();
    m_spinAxisChassisSpace.set(1.0f, 0.0f, 0.0f, 0.0f);
    m_steeringOrientationChassisSpace.setIdentity();
    m_spinVelocity = 0.0f;
    m_spinAngle = 0.0f;
    m_skidEnergyDensity = 0.0f;
    m_sideForce = 0.0f;
    m_forwardSlipVelocity = 0.0f;
    m_sideSlipVelocity = 0.0f;
}

hkpVehicleInstance::~hkpVehicleInstance()
{
    if (m_data)
    {
        m_data->removeReference();
    }
    if (m_driverInput)
    {
        m_driverInput->removeReference();
    }
    if (m_steering)
    {
        m_steering->removeReference();
    }
    if (m_engine)
    {
        m_engine->removeReference();
    }
    if (m_transmission)
    {
        m_transmission->removeReference();
    }
    if (m_brake)
    {
        m_brake->removeReference();
    }
    if (m_suspension)
    {
        m_suspension->removeReference();
    }
    if (m_aerodynamics)
    {
        m_aerodynamics->removeReference();
    }
    if (m_wheelCollide)
    {
        m_wheelCollide->removeReference();
    }
    if (m_velocityDamper)
    {
        m_velocityDamper->removeReference();
    }
    if (m_deviceStatus)
    {
        m_deviceStatus->removeReference();
    }
    if (m_tyreMarks)
    {
        m_tyreMarks->removeReference();
    }
}

void hkpVehicleInstance::init()
{
    if (!m_data->m_alreadyInitialised)
    {
        m_data->init(m_suspension->m_wheelParams, getChassis());
    }

    hkVector4 upVec;
    hkVector4 inertUnit;
    hkVector4 frontAxis;
    hkVector4 sideAxis;
    hkVector4 iDiag;
    upVec.setAbs4(m_data->m_chassisOrientation.getColumn(0));
    frontAxis.setAbs4(m_data->m_chassisOrientation.getColumn(1));
    sideAxis.setAbs4(m_data->m_chassisOrientation.getColumn(2));

    inertUnit.setMul4(m_data->m_chassisUnitInertiaYaw, upVec);
    inertUnit.addMul4(m_data->m_chassisUnitInertiaRoll, frontAxis);
    inertUnit.addMul4(m_data->m_chassisUnitInertiaPitch, sideAxis);

    iDiag.setMul4(getChassis()->getMass(), inertUnit);

    hkMatrix3 diagMat;
    diagMat.setIdentity();
    diagMat.setDiagonal(iDiag(0), iDiag(1), iDiag(2));
    getChassis()->setMass(getChassis()->getMass());
    getChassis()->setInertiaLocal(diagMat);

#line 145
    HK_ASSERT2(0x5c819b4e, (getChassis()->getMotionType() == hkpMotion::MOTION_BOX_INERTIA) || (getChassis()->getMotionType() == hkpMotion::MOTION_THIN_BOX_INERTIA), "Vehicle chassis MUST be of type hkpRigidBodyCinfo::MOTION_BOX_INERTIA or hkpRigidBodyCinfo::MOTION_THIN_BOX_INERTIA");

    m_wheelsInfo.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_wheelsInfo.getSize(); ++i)
    {
        m_wheelsInfo[i].init();
    }

    m_isFixed.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_isFixed.getSize(); ++i)
    {
        m_isFixed[i] = false;
    }

    m_wheelsTimeSinceMaxPedalInput = 0.0f;
    m_mainSteeringAngle = 0.0f;
    m_wheelsSteeringAngle.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); ++i)
    {
        m_wheelsSteeringAngle[i] = 0.0f;
    }

    m_torque = 0.0f;
    m_rpm = 0.0f;
    m_isReversing = false;
    m_currentGear = 0;
    m_delayed = false;
    m_clutchDelayCountdown = 0.0f;

    m_wheelCollide->init(this);
#line 174
    HK_ASSERT2(0x4e34565e, !m_wheelCollide->m_alreadyUsed, "The wheelCollide component cannot be shared between different vehicle instances.");
    m_wheelCollide->m_alreadyUsed = true;
}

void hkpVehicleInstance::getPhantoms(hkArray<hkpPhantom *> & phantomsOut)
{
    m_wheelCollide->getPhantoms(phantomsOut);
}

void hkpVehicleInstance::handleFixedGroundAccum(hkpRigidBody * ground, hkpVelocityAccumulator & accum)
{
    accum.setFixed();
}

void hkpVehicleInstance::updateBeforeCollisionDetection()
{
#line 194
    HK_ASSERT2(0x155bffe2, getChassis()->isAddedToWorld(), "Vehicle chassis is not added to world.");
    HK_MONITOR_TIMER("TtUpdateBeforeCD");

    hkTransform const & chassisTransform = getChassis()->getTransform();
    for (int i = 0; i < m_data->m_numWheels; ++i)
    {
        WheelInfo & curInfo = m_wheelsInfo[i];
        curInfo.m_suspensionDirectionWs.setRotatedDir(chassisTransform.getRotation(), m_suspension->m_wheelParams[i].m_directionChassisSpace);
        curInfo.m_hardPointWs.setTransformedPos(chassisTransform, m_suspension->m_wheelParams[i].m_hardpointChassisSpace);
        hkVector4 const & hardPt = curInfo.m_hardPointWs;
        float sLen = m_suspension->m_wheelParams[i].m_length;
        float rWheel = m_data->m_wheelParams[i].m_radius;
        curInfo.m_rayEndPointWs.setAddMul4(hardPt, curInfo.m_suspensionDirectionWs, sLen + rWheel);
    }

    m_wheelCollide->updateBeforeCollisionDetection(this);

    HK_MONITOR_TIMER("Et");
}

void hkpVehicleInstance::updateWheels(float deltaTime, hkpVehicleWheelCollide::CollisionDetectionWheelOutput const * cdInfo)
{
    hkTransform const & chassisTransform = getChassis()->getTransform();
    for (int i = 0; i < m_data->m_numWheels; ++i)
    {
        WheelInfo & wheel = m_wheelsInfo[i];
        int sIdx;
        m_wheelsInfo[i].m_currentSuspensionLength = cdInfo[i].m_currentSuspensionLength;
        m_wheelsInfo[i].m_contactPoint = cdInfo[i].m_contactPoint;
        m_wheelsInfo[i].m_contactFriction = cdInfo[i].m_contactFriction;
        m_wheelsInfo[i].m_contactBody = cdInfo[i].m_contactBody;
        for (sIdx = 0; sIdx < 8; ++sIdx)
        {
            m_wheelsInfo[i].m_contactShapeKey[sIdx] = cdInfo[i].m_contactShapeKey[sIdx];
        }

        float wheelAngle = m_wheelsSteeringAngle[i];
        hkQuaternion qSteer;
        float halfRot = 0.5f * wheelAngle;
        float hArg = halfRot;
        qSteer.m_vec.setMul4(hArg, m_suspension->m_wheelParams[i].m_directionChassisSpace);
        qSteer.m_vec(3) = 1.0f;
        qSteer.m_vec.normalize4();
        wheel.m_steeringOrientationChassisSpace = qSteer;

        wheel.m_spinAxisChassisSpace = m_data->m_chassisOrientation.getColumn(2);
        hkVector4 rotSpinAxis;
        rotSpinAxis.setRotatedDir(wheel.m_steeringOrientationChassisSpace, wheel.m_spinAxisChassisSpace);
        wheel.m_spinAxisWs.setRotatedDir(chassisTransform.getRotation(), rotSpinAxis);
    }
}

void hkpVehicleInstance::updateDriverInput(float deltaTime, hkpVehicleDriverInput::FilteredDriverInputOutput & filteredDriverInputInfo)
{
    filteredDriverInputInfo.m_tryingToReverse = m_tryingToReverse;
    m_driverInput->calcDriverInput(deltaTime, this, m_deviceStatus, filteredDriverInputInfo);
    m_tryingToReverse = filteredDriverInputInfo.m_tryingToReverse;
}

void hkpVehicleInstance::updateSteering(float deltaTime, hkpVehicleDriverInput::FilteredDriverInputOutput const & filteredDriverInputInfo)
{
    hkpVehicleSteering::SteeringAnglesOutput steeringInfo;
    steeringInfo.m_mainSteeringAngle = m_mainSteeringAngle;
    steeringInfo.m_wheelsSteeringAngle.setSize(m_wheelsSteeringAngle.getSize());
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); ++i)
    {
        steeringInfo.m_wheelsSteeringAngle[i] = m_wheelsSteeringAngle[i];
    }

    m_steering->calcSteering(deltaTime, this, filteredDriverInputInfo, steeringInfo);

    m_mainSteeringAngle = steeringInfo.m_mainSteeringAngle;
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); ++i)
    {
        m_wheelsSteeringAngle[i] = steeringInfo.m_wheelsSteeringAngle[i];
    }
}

void hkpVehicleInstance::updateTransmission(float deltaTime, hkpVehicleTransmission::TransmissionOutput & transmissionInfo)
{
    transmissionInfo.m_numWheels = m_data->m_numWheels;
    transmissionInfo.m_reversing = m_isReversing;
    transmissionInfo.m_currentGear = m_currentGear;
    transmissionInfo.m_isDelayed = m_delayed;
    transmissionInfo.m_clutchDelayCountdown = m_clutchDelayCountdown;

    m_transmission->calcTransmission(deltaTime, this, transmissionInfo);

    m_isReversing = transmissionInfo.m_reversing;
    m_currentGear = transmissionInfo.m_currentGear;
    m_delayed = transmissionInfo.m_isDelayed;
    m_clutchDelayCountdown = transmissionInfo.m_clutchDelayCountdown;
}

void hkpVehicleInstance::updateEngine(float deltaTime, hkpVehicleDriverInput::FilteredDriverInputOutput const & filteredDriverInputInfo, hkpVehicleTransmission::TransmissionOutput const & transmissionInfo)
{
    hkpVehicleEngine::EngineOutput engineInfo;
    engineInfo.m_rpm = m_rpm;
    engineInfo.m_torque = m_torque;

    m_engine->calcEngineInfo(deltaTime, this, filteredDriverInputInfo, transmissionInfo, engineInfo);

    m_rpm = engineInfo.m_rpm;
    m_torque = engineInfo.m_torque;
}

void hkpVehicleInstance::updateBrake(float deltaTime, hkpVehicleDriverInput::FilteredDriverInputOutput const & filteredDriverInputInfo, hkpVehicleBrake::WheelBreakingOutput & wheelBreakingInfo)
{
    wheelBreakingInfo.m_isFixed.setSize(m_isFixed.getSize());
    wheelBreakingInfo.m_brakingTorque.setSize(m_isFixed.getSize());
    for (int i = 0; i < m_isFixed.getSize(); ++i)
    {
        wheelBreakingInfo.m_isFixed[i] = m_isFixed[i];
    }
    wheelBreakingInfo.m_wheelsTimeSinceMaxPedalInput = m_wheelsTimeSinceMaxPedalInput;

    m_brake->calcBreakingInfo(deltaTime, this, filteredDriverInputInfo, wheelBreakingInfo);

    for (int i = 0; i < wheelBreakingInfo.m_isFixed.getSize(); ++i)
    {
        m_isFixed[i] = wheelBreakingInfo.m_isFixed[i];
    }
    m_wheelsTimeSinceMaxPedalInput = wheelBreakingInfo.m_wheelsTimeSinceMaxPedalInput;
}

void hkpVehicleInstance::updateSuspension(float deltaTime, hkpVehicleWheelCollide::CollisionDetectionWheelOutput const * cdInfo, hkArray<float> & suspensionForces)
{
    m_suspension->calcSuspension(deltaTime, this, cdInfo, suspensionForces.begin());
}

void hkpVehicleInstance::updateAerodynamics(float deltaTime, hkpVehicleAerodynamics::AerodynamicsDragOutput & aerodynamicsDragInfo)
{
    m_aerodynamics->calcAerodynamics(deltaTime, this, aerodynamicsDragInfo);
}

void hkpVehicleInstance::applySuspensionForcesAtWheel(float deltaTime, int w_it, float suspensionForceAtWheel)
{
    WheelInfo & wi = m_wheelsInfo[w_it];
    hkVector4 wheelImp;
    wheelImp.setMul4(deltaTime * suspensionForceAtWheel, wi.m_contactPoint.getNormal());
    if (suspensionForceAtWheel > 0.0f)
    {
        getChassis()->applyPointImpulse(wheelImp, wi.m_hardPointWs);
    }

    hkpRigidBody * hitRb = wi.m_contactBody;
    if (hitRb)
    {
#line 394
        HK_ASSERT2(0x38521c64, m_data->m_wheelParams[w_it].m_forceFeedbackMultiplier >= 0.0f, "Negative values are not allowed for the force feedback multiplier");
        if (m_data->m_wheelParams[w_it].m_forceFeedbackMultiplier > 20.0f)
        {
#line 395
            HK_WARN_ONCE(0x5582dad2, "The force feedback multiplier value is large - the forces being applied to objects the vehicle runs over will be clipped.");
        }

        wheelImp.setMul4(-m_data->m_wheelParams[w_it].m_forceFeedbackMultiplier, wheelImp);
        float maxImpulse = hitRb->getMass() * m_data->m_wheelParams[w_it].m_maxContactBodyAcceleration * deltaTime;
        float impLenSq = wheelImp.lengthSquared3();
        if (maxImpulse * maxImpulse < impLenSq)
        {
            wheelImp.mul4(maxImpulse * hkMath::sqrtInverse(impLenSq));
        }
        hitRb->getRigidMotion()->applyPointImpulse(wheelImp, wi.m_hardPointWs);
    }
}

void hkpVehicleInstance::getAxleParamsFromWheel(int w_it, float linearForceAtWheel, float suspensionForceAtWheel, float estimatedCarSpeed, hkpVehicleFrictionSolverAxleParams & axle_params)
{
    int ax = m_data->m_wheelParams[w_it].m_axle;
    WheelInfo const & wInfo = m_wheelsInfo[w_it];
    float weight;
    hkVector4 const & spinDirection = wInfo.m_spinAxisWs;
    hkVector4 const & pt = wInfo.m_contactPoint.getPosition();
    hkVector4 const & contactNormal = wInfo.m_contactPoint.getNormal();

    hkVector4 frontDir;
    frontDir.setCross(contactNormal, spinDirection);
    if (frontDir.lengthSquared3() < 1.1920928955078125e-07f)
    {
        frontDir.setCross(spinDirection, m_wheelsInfo[w_it].m_suspensionDirectionWs);
    }
    frontDir.normalize3();

    hkVector4 normalDir;
    normalDir.setCross(frontDir, contactNormal);

    float invN = 1.0f / static_cast<float>(m_data->m_numWheelsPerAxle[ax]);
    float cFric = m_wheelsInfo[w_it].m_contactFriction;
    weight = invN * cFric;

    axle_params.m_contactPoint.addMul4(invN, pt);
    axle_params.m_constraintNormal.add4(normalDir);
    axle_params.m_forwardDir.add4(frontDir);

    axle_params.m_friction += weight * m_data->m_wheelParams[w_it].m_friction;
    axle_params.m_viscosityFriction += weight * m_data->m_wheelParams[w_it].m_viscosityFriction;
    axle_params.m_maxFriction += weight * m_data->m_wheelParams[w_it].m_maxFriction;

    axle_params.m_wheelDownForce += suspensionForceAtWheel;
    axle_params.m_forwardForce += linearForceAtWheel;
    axle_params.m_wheelFixed = (axle_params.m_wheelFixed || m_isFixed[w_it]) ? true : false;
    axle_params.m_slipVelocity += invN * m_data->m_wheelParams[w_it].m_slipAngle * estimatedCarSpeed;
}

void hkpVehicleInstance::perWheelBehavior(float deltaTime, hkArray<float> const & suspensionForceAtWheel, hkArray<float> const & totalLinearForceAtWheel, hkpRigidBody * groundBody[], hkpVehicleFrictionSolverAxleParams axleParams[])
{
    float estimatedCarSpeed = getChassis()->getLinearVelocity().length3();
    for (int i = 0; i < m_data->m_numWheels; ++i)
    {
        int axle = m_data->m_wheelParams[i].m_axle;
        WheelInfo & wheel = m_wheelsInfo[i];
        applySuspensionForcesAtWheel(deltaTime, i, suspensionForceAtWheel[i]);
        hkpRigidBody * ground = wheel.m_contactBody;
        if (ground)
        {
            if (!groundBody[axle] || ground->getMassInv() < groundBody[axle]->getMassInv())
            {
                groundBody[axle] = ground;
            }
        }
        getAxleParamsFromWheel(i, totalLinearForceAtWheel[i], suspensionForceAtWheel[i], estimatedCarSpeed, axleParams[axle]);
    }
}

void hkpVehicleInstance::getAxleParams(hkStepInfo const & stepInfo, hkpRigidBody * groundBody[], hkpVelocityAccumulator groundAccum[], hkpVelocityAccumulator groundAccumAtIntegration[], hkpVehicleFrictionSolverAxleParams axleParams[])
{
    for (int a_it = 0; a_it < m_data->m_numWheelsPerAxle.getSize(); ++a_it)
    {
        hkpVehicleFrictionSolverAxleParams & axle = axleParams[a_it];
        axle.m_constraintNormal.normalize3();
        axle.m_forwardDir.normalize3();

        hkpRigidBody * ground = groundBody[a_it];
        axle.m_ground = &groundAccum[a_it];
        axle.m_groundAtLastIntegration = &groundAccum[a_it];

        if (!ground)
        {
            groundAccum[a_it].setFixed();
        }
        else if (ground->isFixed())
        {
            handleFixedGroundAccum(ground, groundAccum[a_it]);
        }
        else if (a_it > 0 && ground == groundBody[0])
        {
            axle.m_ground = axleParams[0].m_ground;
            axle.m_groundAtLastIntegration = axleParams[0].m_groundAtLastIntegration;
        }
        else
        {
            hkpMotion * gMotion = ground->getRigidMotion();
            hkRigidMotionUtilApplyForcesAndBuildAccumulators(stepInfo, &gMotion, 1, 0, &groundAccum[a_it]);

            float chMassInv = getChassis()->getRigidMotion()->getMassInv();
            float gMI = gMotion->getMassInv();
            float maxScale = m_data->m_maxFrictionSolverMassRatio;
            if (chMassInv * maxScale < gMI)
            {
                float mRatio = chMassInv / gMI;
                float invMassScale = mRatio * maxScale;
                groundAccum[a_it].m_invMasses.mul4(invMassScale);
            }

            hkVector4 velLin;
            hkVector4 vAng;
            hkMotionState * groundMs = gMotion->getMotionState();
            hkSweptTransformUtil::getVelocity(*groundMs, vAng, velLin);
            groundAccumAtIntegration[a_it] = groundAccum[a_it];
            axle.m_groundAtLastIntegration = &groundAccumAtIntegration[a_it];
            groundAccumAtIntegration[a_it].m_angularVel._setRotatedDir(groundAccum[a_it].getCoreFromWorldMatrix(), velLin);
            groundAccumAtIntegration[a_it].m_linearVel = vAng;
        }
    }
}

void hkpVehicleInstance::getExtraTorqueFactor(float deltaTime, hkpVelocityAccumulator & accumulatorForChassis) const
{
    if (m_data->m_extraTorqueFactor != 0.0f)
    {
        float factor = m_mainSteeringAngle * m_data->m_extraTorqueFactor * deltaTime;
        hkVector4 extraTorque;
        extraTorque.setMul4(factor, m_data->m_chassisOrientation.getColumn(0));
        extraTorque.mul4(m_data->m_chassisFrictionInertiaInvDiag);
        accumulatorForChassis.m_angularVel.add4(extraTorque);
    }
}

void hkpVehicleInstance::applyFrictionSolver(hkStepInfo const & stepInfo, hkpVehicleFrictionSolverParams & frictionParams)
{
    hkpVehicleFrictionSolverStepInfo step;
    step.m_deltaTime = stepInfo.m_deltaTime;
    step.m_invDeltaTime = stepInfo.m_invDeltaTime;
    hkVehicleFrictionApplyVehicleFriction(step, m_data->m_frictionDescription, frictionParams, m_frictionStatus);
}

void hkpVehicleInstance::prepareFrictionSolverParams(hkStepInfo const & stepInfo, hkpVehicleFrictionSolverParams & frictionParams)
{
    hkpRigidBody * chassis = getChassis();
    hkpMotion * chassisMotion = chassis->getRigidMotion();
    hkRigidMotionUtilApplyForcesAndBuildAccumulators(stepInfo, &chassisMotion, 1, 0, &frictionParams.m_chassis);
    hkMotionState * motionState = getChassis()->getRigidMotion()->getMotionState();
    hkVector4 linVel;
    hkVector4 angVel;
    hkSweptTransformUtil::getVelocity(*motionState, linVel, angVel);
    frictionParams.m_chassis.m_invMasses = m_data->m_chassisFrictionInertiaInvDiag;
    frictionParams.m_chassisAtLastIntegration = frictionParams.m_chassis;
    frictionParams.m_chassisAtLastIntegration.m_angularVel.setRotatedDir(frictionParams.m_chassis.getCoreFromWorldMatrix(), angVel);
    frictionParams.m_chassisAtLastIntegration.m_linearVel = linVel;
}

void hkpVehicleInstance::applyResultsToChassis(hkpVelocityAccumulator const & accumulatorForChassis)
{
    hkVector4 linOrAng;
    hkpMotion * motion = getChassis()->getRigidMotion();
    linOrAng._setMul3(motion->getTransform().getRotation(), accumulatorForChassis.m_angularVel);
    motion->setAngularVelocity(linOrAng);
    motion->setLinearVelocity(accumulatorForChassis.m_linearVel);
}

void hkpVehicleInstance::applyResultsToGround(float deltaTime, hkpVehicleFrictionSolverAxleParams const axleParams[], hkpRigidBody * groundBody[])
{
    for (int a_it = 0; a_it < m_data->m_numWheelsPerAxle.getSize(); ++a_it)
    {
        hkpVehicleFrictionSolverAxleParams const & axle = axleParams[a_it];
        if (groundBody[a_it] && !groundBody[a_it]->isFixed())
        {
            if (a_it == 0 || groundBody[0] != groundBody[1])
            {
                hkpMotion * gMotion = groundBody[a_it]->getRigidMotion();
                hkVector4 omega;
                omega._setRotatedInverseDir(axle.m_ground->getCoreFromWorldMatrix(), axle.m_ground->m_angularVel);
                hkVector4 gVel;
                reinterpret_cast<__vector4 &>(gVel) = reinterpret_cast<__vector4 const &>(axle.m_ground->m_linearVel);

                hkVector4 maxChangeA;
                maxChangeA.setAll3(deltaTime * 10.0f);
                hkVector4 origAng;
                reinterpret_cast<__vector4 &>(origAng) = reinterpret_cast<__vector4 const &>(gMotion->getAngularVelocity());
                hkVector4 angLimit;
                angLimit.setSub4(omega, origAng);
                angLimit.setMin4(angLimit, maxChangeA);
                maxChangeA.setNeg4(maxChangeA);
                angLimit.setMax4(angLimit, maxChangeA);
                omega.setAdd4(origAng, angLimit);

                hkVector4 lChange;
                hkVector4 baseLin;
                hkVector4 linLimit;
                linLimit.setAll3(deltaTime * 10.0f);
                reinterpret_cast<__vector4 &>(baseLin) = reinterpret_cast<__vector4 const &>(gMotion->getLinearVelocity());
                lChange.setSub4(gVel, baseLin);
                lChange.setMin4(lChange, linLimit);
                linLimit.setNeg4(linLimit);
                lChange.setMax4(lChange, linLimit);
                gVel.setAdd4(baseLin, lChange);

                gMotion->setAngularVelocity(omega);
                gMotion->setLinearVelocity(gVel);
            }
        }
    }
}

void hkpVehicleInstance::applyResultsToWheelInfo(float deltaTime, hkpRigidBody const * const groundBody[], hkpVehicleFrictionSolverParams const & frictionParams)
{
    for (int i = 0; i < m_data->m_numWheels; ++i)
    {
        hkVector4 moveDir;
        WheelInfo & wi = m_wheelsInfo[i];
        int axId = m_data->m_wheelParams[i].m_axle;
        hkpVehicleFrictionStatus::AxisStatus & frictionStatus = m_frictionStatus.m_axis[axId];

        wi.m_skidEnergyDensity = (wi.m_contactBody && wi.m_contactBody->isFixed()) ? frictionStatus.m_skid_energy_density : 0.0f;
        wi.m_sideForce = frictionStatus.m_side_force;
        wi.m_sideSlipVelocity = frictionStatus.m_side_slip_velocity;
        wi.m_forwardSlipVelocity = frictionStatus.m_forward_slip_velocity;

        moveDir.setRotatedDir(getChassis()->getTransform().getRotation(), m_data->m_chassisOrientation.getColumn(1));
        float vFwdSpeed = getChassis()->getLinearVelocity().dot3(moveDir);

        if (!m_isFixed[i])
        {
            float rawVel = vFwdSpeed + wi.m_forwardSlipVelocity;
            float netSpeed = rawVel;
            if (groundBody[axId])
            {
                hkVector4 groundVelocity;
                reinterpret_cast<__vector4 &>(groundVelocity) = reinterpret_cast<__vector4 const &>(frictionParams.m_axle[axId].m_ground->m_linearVel);
                netSpeed = rawVel - static_cast<float>(groundVelocity.dot3(moveDir));
            }
            float rotSpeed = (netSpeed) / (m_data->m_wheelParams[i].m_radius);
            wi.m_spinVelocity = rotSpeed;
            float sAng = wi.m_spinAngle;
            float angInc = rotSpeed * deltaTime;
            wi.m_spinAngle = sAng + angInc;
        }
        else
        {
            wi.m_spinVelocity = 0.0f;
        }
    }
}

void hkpVehicleInstance::updateComponents(hkStepInfo const & stepInfo, hkpVehicleWheelCollide::CollisionDetectionWheelOutput const * cdInfo, hkpVehicleAerodynamics::AerodynamicsDragOutput & aerodynamicsDragInfo, hkArray<float> & suspensionForceAtWheel, hkArray<float> & totalLinearForceAtWheel)
{
    HK_MONITOR_TIMER("TtUpdateComponents");

    hkpVehicleBrake::WheelBreakingOutput brakeOutput;
    hkpVehicleTransmission::TransmissionOutput txInfo;
    txInfo.m_wheelsTransmittedTorque = hkAllocateStack<float>(m_data->m_numWheels, 0);
    {
        hkpVehicleDriverInput::FilteredDriverInputOutput inputInfo;

        float tStep = stepInfo.m_deltaTime;
        updateWheels(tStep, cdInfo);
        updateDriverInput(tStep, inputInfo);
        updateSteering(tStep, inputInfo);
        updateTransmission(tStep, txInfo);
        updateEngine(tStep, inputInfo, txInfo);
        updateBrake(tStep, inputInfo, brakeOutput);
        updateSuspension(tStep, cdInfo, suspensionForceAtWheel);
        updateAerodynamics(tStep, aerodynamicsDragInfo);

        for (int i = 0; i < m_data->m_numWheels; ++i)
        {
            float sumTorque = brakeOutput.m_brakingTorque[i] + txInfo.m_wheelsTransmittedTorque[i];
            totalLinearForceAtWheel[i] = sumTorque / m_data->m_wheelParams[i].m_radius;
        }

        hkDeallocateStack(txInfo.m_wheelsTransmittedTorque);
    }

    HK_MONITOR_TIMER("Et");
}

void hkpVehicleInstance::simulateVehicle(hkStepInfo const & stepInfo, hkpVehicleAerodynamics::AerodynamicsDragOutput const & aerodynamicsDragInfo, hkArray<float> const & suspensionForceAtWheel, hkArray<float> const & totalLinearForceAtWheel)
{
#line 731
    HK_ASSERT2(0x155bffe2, getChassis()->isAddedToWorld(), "Vehicle chassis is not added to world.");
    HK_MONITOR_TIMER("TtSimulateVehicle");

#line 736
    HK_ASSERT(0x606560c5, m_data->m_numWheelsPerAxle.getSize() == 2);

    float deltaTime = stepInfo.m_deltaTime;
    getChassis()->applyForce(deltaTime, aerodynamicsDragInfo.m_aerodynamicsForce);
    getChassis()->applyTorque(deltaTime, aerodynamicsDragInfo.m_aerodynamicsTorque);

    if (m_velocityDamper)
    {
        m_velocityDamper->applyVelocityDamping(deltaTime, *this);
    }

    hkpVehicleFrictionSolverParams frictionParams;
    for (int i = 0; i < 2; ++i)
    {
        frictionParams.m_axle[i].initialize();
    }

    hkpRigidBody * groundBody[2] = { 0, 0 };
    hkpVelocityAccumulator groundAccum[2];
    hkpVelocityAccumulator groundAccumAtIntegration[2];

    perWheelBehavior(deltaTime, suspensionForceAtWheel, totalLinearForceAtWheel, groundBody, frictionParams.m_axle);
    frictionParams.m_maxVelocityForPositionalFriction = m_data->m_maxVelocityForPositionalFriction;
    getAxleParams(stepInfo, groundBody, groundAccum, groundAccumAtIntegration, frictionParams.m_axle);
    prepareFrictionSolverParams(stepInfo, frictionParams);
    getExtraTorqueFactor(deltaTime, frictionParams.m_chassis);
    applyFrictionSolver(stepInfo, frictionParams);
    applyResultsToChassis(frictionParams.m_chassis);
    applyResultsToGround(deltaTime, frictionParams.m_axle, groundBody);
    applyResultsToWheelInfo(deltaTime, groundBody, frictionParams);

    HK_MONITOR_TIMER("Et");
}

void hkpVehicleInstance::stepVehicleUsingWheelCollideOutput(hkStepInfo const & stepInfo, hkpVehicleWheelCollide::CollisionDetectionWheelOutput const * cdInfo)
{
#line 791
    HK_ASSERT2(0x155bffe2, getChassis()->isAddedToWorld(), "Vehicle chassis is not added to world.");
    HK_MONITOR_TIMER("TtDoVehicle");

    hkInplaceArray<float, s_maxNumLocalWheels> suspensionForceAtWheel(m_data->m_numWheels);
    hkInplaceArray<float, s_maxNumLocalWheels> totalLinearForceAtWheel(m_data->m_numWheels);
    hkpVehicleAerodynamics::AerodynamicsDragOutput aerodynamicsDragInfo;
    updateComponents(stepInfo, cdInfo, aerodynamicsDragInfo, suspensionForceAtWheel, totalLinearForceAtWheel);
    simulateVehicle(stepInfo, aerodynamicsDragInfo, suspensionForceAtWheel, totalLinearForceAtWheel);

    HK_MONITOR_TIMER("Et");
}

void hkpVehicleInstance::applyAction(hkStepInfo const & step)
{
    stepVehicle(step);
}

void hkpVehicleInstance::stepVehicle(hkStepInfo const & stepInfo)
{
    updateBeforeCollisionDetection();
    hkLocalArray<hkpVehicleWheelCollide::CollisionDetectionWheelOutput> cdInfo(m_data->m_numWheels);
    m_wheelCollide->collideWheels(stepInfo.m_deltaTime, this, cdInfo.begin());
    stepVehicleUsingWheelCollideOutput(stepInfo, cdInfo.begin());
}

void hkpVehicleInstance::calcCurrentPositionAndRotation(hkpRigidBody const * chassis, hkpVehicleSuspension const * suspension, int wheelNo, hkVector4 & posOut, hkQuaternion & rotOut)
{
    WheelInfo & wheel = m_wheelsInfo[wheelNo];
    float prevAngle = wheel.m_spinAngle;
    hkQuaternion qSpin(wheel.m_spinAxisChassisSpace, -prevAngle);
    hkQuaternion const & bodyQuat = chassis->getRotation();
    hkQuaternion steerWorldRot;
    steerWorldRot.setMul(bodyQuat, wheel.m_steeringOrientationChassisSpace);
    rotOut.setMul(steerWorldRot, qSpin);

    float outLen = hkMath::max2(0.0f, wheel.m_currentSuspensionLength);
    posOut._setTransformedPos(chassis->getTransform(), suspension->m_wheelParams[wheelNo].m_hardpointChassisSpace);
    posOut.addMul4(outLen, wheel.m_suspensionDirectionWs);
}

float hkpVehicleInstance::calcRPM() const
{
    return m_rpm;
}

float hkpVehicleInstance::calcKMPH() const
{
    float speed = getChassis()->getLinearVelocity().length3();
    float velKmh = speed / 1000.0f * 3600.0f;
    return velKmh;
}

float hkpVehicleInstance::calcMPH() const
{
    float speed = getChassis()->getLinearVelocity().length3();
    float mph = speed / 1609.3f * 3600.0f;
    return mph;
}

hkpAction * hkpVehicleInstance::clone(hkArray<hkpEntity *> const & newEntities, hkArray<hkpPhantom *> const & newPhantoms) const
{
    hkpRigidBody * chassis = static_cast<hkpRigidBody *>(newEntities[0]);
    hkpVehicleInstance * instance = new hkpVehicleInstance(chassis);
    *instance = *this;
    instance->setWorld(0);
    instance->setSimulationIsland(0);
    instance->m_entity = chassis;
    instance->m_wheelCollide = m_wheelCollide->clone(*chassis, newPhantoms);
    instance->m_wheelCollide->m_alreadyUsed = true;
    instance->m_deviceStatus = m_deviceStatus->clone();
    instance->m_data->addReference();
    instance->m_driverInput->addReference();
    instance->m_steering->addReference();
    instance->m_engine->addReference();
    instance->m_transmission->addReference();
    instance->m_brake->addReference();
    instance->m_suspension->addReference();
    instance->m_aerodynamics->addReference();
    instance->m_velocityDamper->addReference();
    if (m_tyreMarks)
    {
        instance->m_tyreMarks->addReference();
    }
    return instance;
}

void hkpVehicleInstance::addToWorld(hkpWorld * world)
{
    world->addEntity(getChassis());
    m_wheelCollide->addToWorld(world);
}

void hkpVehicleInstance::removeFromWorld()
{
    m_wheelCollide->removeFromWorld();
#line 927
    HK_ASSERT2(0xa45edda8, getChassis()->isAddedToWorld(), "The vehicle is not added to the world.");
    hkpWorld * world = getChassis()->getWorld();
    world->removeEntity(getChassis());
}
