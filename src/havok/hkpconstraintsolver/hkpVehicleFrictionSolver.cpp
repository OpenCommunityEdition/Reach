/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <float.h>
#include "havok/hkpconstraintsolver/hkpVehicleFrictionSolver.h"
#include "havok/hkpconstraintsolver/hkpSimpleConstraintUtil.h"

#define __FILE_HAVOK__ ".\\Vehiclefriction\\hkpVehicleFrictionSolver.cpp"

static hkBool vehicleFrictionValidated;

void hkVehicleFrictionDescriptionInitValues(hkpVehicleFrictionDescription::Cinfo const & in,
    hkpVehicleFrictionDescription & out)
{
    out.m_chassisMassInv = in.m_chassisMassInv;
    out.m_axleDescr[0].m_wheelRadius = in.m_wheelRadius[0];
    out.m_axleDescr[1].m_wheelRadius = in.m_wheelRadius[1];
    out.m_axleDescr[0].m_wheelRadiusInv = 1.0f / in.m_wheelRadius[0];
    out.m_axleDescr[1].m_wheelRadiusInv = 1.0f / in.m_wheelRadius[1];
    out.m_axleDescr[0].m_wheelSurfaceInertia = in.m_wheelAxleAngularInertia[0] * out.m_axleDescr[0].m_wheelRadiusInv;
    out.m_axleDescr[1].m_wheelSurfaceInertia = in.m_wheelAxleAngularInertia[1] * out.m_axleDescr[1].m_wheelRadiusInv;
    out.m_axleDescr[0].m_wheelSurfaceInertiaInv = 1.0f / out.m_axleDescr[0].m_wheelSurfaceInertia;
    out.m_axleDescr[1].m_wheelSurfaceInertiaInv = 1.0f / out.m_axleDescr[1].m_wheelSurfaceInertia;
    float frontDistance = in.m_wheelPosition[0].dot3(in.m_chassisForward);
    float rearFactor = in.m_wheelPosition[1].dot3(in.m_chassisForward);
    out.m_wheelDistance = hkMath::fabs(frontDistance - rearFactor);
#line 77
    HK_ASSERT2(0x6e5c0a34, hkMath::fabs( out.m_wheelDistance ) > 0.0f, "The distance between the axles must be non zero");
    float wheelSpanInv = 1.0f / out.m_wheelDistance;
    float frontWeight = hkMath::fabs(-rearFactor * wheelSpanInv);
    float rearDist = hkMath::fabs(frontDistance * wheelSpanInv);
    out.m_axleDescr[0].m_wheelDownForceFactor = 1.0f - in.m_frictionEqualizer;
    out.m_axleDescr[0].m_wheelDownForceSumFactor = frontWeight * in.m_frictionEqualizer;
    out.m_axleDescr[1].m_wheelDownForceFactor = 1.0f - in.m_frictionEqualizer;
    out.m_axleDescr[1].m_wheelDownForceSumFactor = rearDist * in.m_frictionEqualizer;

    float invMass[2];
    for (int i = 0; i < 2; ++i)
    {
        hkVector4 lever;
        lever.setSub4(in.m_wheelPosition[i], in.m_chassisCenterOfMass);
        lever.addMul4(hkSimdReal::create(-in.m_wheelRadius[i]), in.m_chassisUp);
        hkVector4 angular;
        angular.setCross(lever, in.m_chassisRight);
        hkVector4 weighted;
        weighted._setMul3(in.m_chassisInertiaInv, angular);
        invMass[i] = out.m_chassisMassInv;
        invMass[i] += weighted.dot3(angular);
    }
    for (int axle = 0; axle < 2; ++axle)
    {
        const int tableSize = 16;
        float wheelRatio = invMass[axle] * out.m_axleDescr[axle].m_wheelSurfaceInertia;
        out.m_axleDescr[axle].m_wheelChassisMassRatio = wheelRatio;
        float x = wheelRatio / tableSize;
        out.m_axleDescr[axle].m_xStart = x;
        float xStep = hkMath::pow(1.0f / x, 1.0f / (tableSize - 1));
        out.m_axleDescr[axle].m_xStep = xStep;
        int index;
        for (index = 0; index < tableSize - 1; ++index)
        {
            out.m_axleDescr[axle].m_frictionCircleYtab[index] = 1.0f - hkMath::pow(1.0f - x, 1.0f / wheelRatio);
            x *= xStep;
        }
        out.m_axleDescr[axle].m_frictionCircleYtab[index] = 1.0f;
    }
}

void hkVehicleFrictionSolverCalcRelativeForces(hkpVehicleFrictionAxisTmp const & axis,
    hkpVehicleFrictionStatus::AxisStatus & status)
{
    status.m_relativeSideForce = axis.m_sideImpulse * axis.m_invMaxSideImpulse;
    status.m_relativeForwardForce = axis.m_forwardImpulse * axis.m_invMaxForwardImpulse;
}

void hkVehicleFrictionSolverClipImpulse(hkpVehicleFrictionSolverAxleParams const & params,
    hkpVehicleFrictionAxisTmp & axis, hkpVehicleFrictionDescription::AxisDescription const & description,
    hkpVehicleFrictionStatus::AxisStatus & status)
{
    float sideForce = axis.m_sideImpulse * axis.m_invMaxSideImpulse;
    float fwdImpulseRatio = axis.m_forwardImpulse * axis.m_invMaxForwardImpulse;
    status.m_relativeSideForce = sideForce;
    status.m_relativeForwardForce = fwdImpulseRatio;
    if (sideForce * sideForce + fwdImpulseRatio * fwdImpulseRatio < 1.0f)
    {
        axis.m_forwardImpulseLoss = 0.0f;
        return;
    }

    float newX = description.m_xStart * sideForce;
    float prevXVal = 0.0f;
    float prevCircleY = 0.0f;
    float oldRadius = 0.0f;
    int index = 0;
    float coordY;
    float len;
    while (true)
    {
        coordY = description.m_frictionCircleYtab[index] * fwdImpulseRatio;
        len = newX * newX + coordY * coordY;
        if (len > 1.0f || ++index >= 16)
            break;
        prevXVal = newX;
        prevCircleY = coordY;
        oldRadius = len;
        newX *= description.m_xStep;
    }
    len = hkMath::sqrt(len) - 1.0f;
    oldRadius = hkMath::sqrt(oldRadius) - 1.0f;
    float delta = len - oldRadius;
    if (hkMath::equal(delta, 0.0f, FLT_EPSILON))
        delta = FLT_EPSILON;
    float invDelta = 1.0f / delta;
    float blend = -oldRadius * invDelta;
    float prevWeight = len * invDelta;
    float sideTargetScale = hkMath::clamp(newX * blend + prevXVal * prevWeight, -1.1f, 1.1f);
    float fwdClip = hkMath::clamp(coordY * blend + prevCircleY * prevWeight, -1.1f, 1.1f);
    float finalSideImpulse = sideTargetScale * axis.m_maxSideImpulse;
    float outForward = fwdClip * axis.m_maxForwardImpulse;
    float lostSide = axis.m_sideImpulse - finalSideImpulse;
    axis.m_sideImpulse = finalSideImpulse;
    axis.m_forwardImpulseLoss = axis.m_forwardImpulse - outForward;
    axis.m_forwardImpulse = outForward;
    {
        float velocitySq = axis.m_forwardVelocity * axis.m_forwardVelocity + axis.m_sideVelocity * axis.m_sideVelocity;
        if (hkMath::equal(velocitySq, 0.0f, FLT_EPSILON))
            velocitySq = FLT_EPSILON;
        float invSpeedSquared = 1.0f / velocitySq;
        float longitudinalEnergy = axis.m_forwardImpulseLoss * axis.m_forwardDiag * axis.m_maxForwardImpulse;
        float lateralEnergy = lostSide * axis.m_sideDiag * axis.m_maxSideImpulse;
        float energySquared = longitudinalEnergy * longitudinalEnergy + lateralEnergy * lateralEnergy;
        status.m_skid_energy_density = hkMath::sqrt(energySquared * invSpeedSquared);
    }
}

float hkJacobianBuilder::getNonDiagSameObjects(hkpVelocityAccumulator const * a, hkpVelocityAccumulator const * b,
    hkp1Lin2AngJacobian & first, hkp1Lin2AngJacobian & second)
{
    return first.getNonDiagSameObjects(*a, *b, second);
}

float hkJacobianBuilder::getNonDiagDifferentObjects(hkpVelocityAccumulator const * a,
    hkp1Lin2AngJacobian & first, hkp1Lin2AngJacobian & second)
{
    return first.getNonDiagDifferentObjects(*a, second);
}

float hkp1Lin2AngJacobian::getNonDiagDifferentObjects(hkpVelocityAccumulator const & a, hkp1Lin2AngJacobian const & other) const
{
    hkp1Lin2AngJacobian const & lhs = *this;
    hkVector4 linear;
    linear.setMul4(lhs.m_linear0, other.m_linear0);
    hkVector4 ang;
    ang.setMul4(lhs.m_angular0, other.m_angular0);
    hkVector4 inverseMass4;
    inverseMass4.setBroadcast(a.m_invMasses, 3);
    hkVector4 weighted;
    weighted.setMul4(inverseMass4, linear);
    ang.mul4(a.m_invMasses);
    ang.add4(weighted);
    float result = ang.horizontalAdd3();
    return result;
}

hkSimdReal hkSolver::getVelocity(hkp1Lin2AngJacobian const & jacobian,
    hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b)
{
    hkVector4 velocity;
    velocity.setSub4(a.m_linearVel, b.m_linearVel);
    hkVector4 angular0;
    angular0.setMul4(a.m_angularVel, jacobian.m_angular0);
    hkVector4 angular1;
    angular1.setMul4(b.m_angularVel, jacobian.m_angular1);
    velocity.mul4(jacobian.m_linear0);
    angular0.add4(angular1);
    angular0.add4(velocity);
    hkSimdReal result = angular0.horizontalAdd3();
    return result;
}

hkBool hkMathUtil::invert2x2Matrix(float const * matrix, float * inverse, float epsilon)
{
    float const * inMat = matrix;
    float const * src0 = inMat + 2;
    float determinant = inMat[0] * src0[1] - inMat[1] * src0[0];
    if (determinant * determinant < epsilon * epsilon)
        return false;
    float reciprocal = 1.0f / determinant;
    float a = src0[1] * reciprocal;
    float m01 = -inMat[1] * reciprocal;
    float m10 = -src0[0] * reciprocal;
    float m11 = inMat[0] * reciprocal;
    float * out0 = inverse;
    float * res1 = out0 + 2;
    out0[0] = a;
    res1[0] = m01;
    out0[1] = m10;
    res1[1] = m11;
    return true;
}

void hkVehicleFrictionApplyVehicleFriction(hkpVehicleFrictionSolverStepInfo const & step,
    hkpVehicleFrictionDescription const & description, hkpVehicleFrictionSolverParams & params,
    hkpVehicleFrictionStatus & status)
{
    if (!vehicleFrictionValidated)
    {
        hkpProcessFlyingColors(vehicleFrictionValidated);
        if (!vehicleFrictionValidated)
            return;
    }

    hkpVehicleFrictionAxisTmp axes[2];
    for (int i = 0; i < 2; ++i)
    {
        hkpVehicleFrictionSolverAxleParams const & wheelParams = params.m_axle[i];
        hkpVehicleFrictionAxisTmp & tmp = axes[i];
        hkpVelocityAccumulator const * chassisAccumulator = &params.m_chassis;
        hkpVelocityAccumulator const * body = wheelParams.m_ground;
        hkJacobianBuilder::initBuilder(chassisAccumulator, body, 0.0f);
        hkJacobianBuilder::buildLinearBegin(chassisAccumulator, body, wheelParams.m_contactPoint, wheelParams.m_forwardDir, 1.0f, tmp.m_forwardJacobian);
        hkJacobianBuilder::buildLinearEnd(tmp.m_forwardJacobian);
        hkJacobianBuilder::flush();
        tmp.m_forwardDiag = tmp.m_forwardJacobian.getUserValue() + description.m_axleDescr[i].m_wheelSurfaceInertiaInv;
        tmp.m_forwardInvDiag = 1.0f / tmp.m_forwardDiag;
        hkJacobianBuilder::buildLinearBegin(chassisAccumulator, body, wheelParams.m_contactPoint, wheelParams.m_constraintNormal, 1.0f, tmp.m_sideJacobian);
        hkJacobianBuilder::buildLinearEnd(tmp.m_sideJacobian);
        hkJacobianBuilder::flush();
        tmp.m_sideInvDiag = tmp.m_sideJacobian.getInvJacDiag();
        tmp.m_sideDiag = tmp.m_sideJacobian.getUserValue();
        hkJacobianBuilder::exitBuilder();
        hkpVehicleFrictionStatus::AxisStatus & wheelStatus = status.m_axis[i];
        {
            hkpVelocityAccumulator const & lastChassis = params.m_chassisAtLastIntegration;
            hkpVelocityAccumulator const & groundLast = *wheelParams.m_groundAtLastIntegration;
            hkSolver::loadVelocityAccumulators(lastChassis, groundLast);
            hkSolver::loadFixedRegisters();
            float forward = hkSolver::getVelocity(tmp.m_forwardJacobian, lastChassis, groundLast);
            float side = hkSolver::getVelocity(tmp.m_sideJacobian, lastChassis, groundLast);
            wheelStatus.m_sideRhs += side;
            wheelStatus.m_forwardRhs += forward;
            hkSolver::popVelocityAccumulators();
        }
    }
    float nonDiagonal;
    {
        hkpVelocityAccumulator const * chassisAccumulator = &params.m_chassis;
        hkpVelocityAccumulator const * body = params.m_axle[0].m_ground;
        hkJacobianBuilder::initBuilder(chassisAccumulator, body, 0.0f);
        nonDiagonal = body == params.m_axle[1].m_ground
            ? hkJacobianBuilder::getNonDiagSameObjects(chassisAccumulator, body, axes[0].m_sideJacobian, axes[1].m_sideJacobian)
            : hkJacobianBuilder::getNonDiagDifferentObjects(chassisAccumulator, axes[0].m_sideJacobian, axes[1].m_sideJacobian);
        hkJacobianBuilder::exitBuilder();
    }
    float sideMatrix[4];
    sideMatrix[0] = axes[0].m_sideDiag;
    sideMatrix[3] = axes[1].m_sideDiag;
    sideMatrix[1] = nonDiagonal;
    sideMatrix[2] = nonDiagonal;

    hkSolver::loadFixedRegisters();
    for (int i = 0; i < 2; ++i)
    {
        hkpVehicleFrictionAxisTmp & axisTmp = axes[i];
        float impulse = status.m_axis[i].m_delayed_forward_impulse;
        if (impulse == 0.0f)
            continue;
        hkpVelocityAccumulator & chassisAccumulator = params.m_chassis;
        hkpVelocityAccumulator & body = *params.m_axle[i].m_ground;
        hkp1Lin2AngJacobian const & constraint = axisTmp.m_forwardJacobian;
        hkSolver::loadVelocityAccumulators(chassisAccumulator, body);
        {
            hkpSolverElemTemp result;
            result.m_impulseApplied = 0.0f;
            hkSolver::applyImpulse(hkSimdReal::create(impulse), constraint, chassisAccumulator, body, result);
        }
        hkSolver::storeVelocityAccumulators(chassisAccumulator, body);
    }
    {
        float front = params.m_axle[0].m_wheelDownForce;
        float rearForce = params.m_axle[1].m_wheelDownForce;
        float total = front + rearForce;
        axes[0].m_downForce = description.m_axleDescr[0].m_wheelDownForceFactor * front + description.m_axleDescr[0].m_wheelDownForceSumFactor * total;
        axes[1].m_downForce = description.m_axleDescr[1].m_wheelDownForceFactor * rearForce + description.m_axleDescr[1].m_wheelDownForceSumFactor * total;
    }
    status.m_axis[0].m_skid_energy_density = 0.0f;
    status.m_axis[1].m_skid_energy_density = 0.0f;

    for (int i = 0; i < 2; ++i)
    {
        hkpVehicleFrictionAxisTmp & axisTmp = axes[i];
        hkpVehicleFrictionSolverAxleParams const & wheelParams = params.m_axle[i];
        hkpVehicleFrictionStatus::AxisStatus & wheelStatus = status.m_axis[i];
        {
            hkpVelocityAccumulator const & chassisAccumulator = params.m_chassis;
            hkpVelocityAccumulator const & body = *wheelParams.m_ground;
            hkSolver::loadVelocityAccumulators(chassisAccumulator, body);
            {
                hkp1Lin2AngJacobian const & forward = axisTmp.m_forwardJacobian;
                axisTmp.m_forwardVelocity = hkSolver::getVelocity(forward, chassisAccumulator, body);
            }
            {
                hkp1Lin2AngJacobian const & side = axisTmp.m_sideJacobian;
                axisTmp.m_sideVelocity = hkSolver::getVelocity(side, chassisAccumulator, body);
            }
            axisTmp.m_sideVelocity += wheelStatus.m_sideRhs * 0.25f;
            hkSolver::popVelocityAccumulators();
        }
        float staticImpulse = hkMath::fabs(axisTmp.m_downForce) * step.m_deltaTime;
        float force = wheelParams.m_forwardForce;
        float slipVelocity;
        if (wheelParams.m_wheelFixed)
        {
            float massRatio = axisTmp.m_sideInvDiag * axisTmp.m_forwardDiag;
            axisTmp.m_forwardSlip = -axisTmp.m_forwardVelocity;
            slipVelocity = axisTmp.m_forwardSlip;
            float brakeImpulse = (wheelStatus.m_forwardRhs * 0.5f + axisTmp.m_forwardVelocity) * massRatio * 0.5f;
            float limit = staticImpulse * wheelParams.m_friction * axisTmp.m_forwardDiag;
            if (hkMath::fabs(brakeImpulse) > limit)
                brakeImpulse = brakeImpulse > 0.0f ? limit : -limit;
            axisTmp.m_forwardSlip -= brakeImpulse;
            force = 0.0f;
        }
        else
        {
            wheelStatus.m_forwardRhs = 0.0f;
            axisTmp.m_forwardSlip = status.m_axis[i].m_forward_slip_velocity;
            slipVelocity = axisTmp.m_forwardSlip;
        }
        {
            float friction = wheelParams.m_friction;
            if (wheelParams.m_viscosityFriction != 0.0f)
            {
                float slipSquared = slipVelocity * slipVelocity + axisTmp.m_sideVelocity * axisTmp.m_sideVelocity;
                float speed = hkMath::sqrt(slipSquared);
                friction += speed * wheelParams.m_viscosityFriction;
                friction = hkMath::min2(friction, wheelParams.m_maxFriction);
                friction = hkMath::max2(0.0f, friction);
            }
            axisTmp.m_maxForwardImpulse = staticImpulse * friction;
            axisTmp.m_maxSideImpulse = axisTmp.m_maxForwardImpulse;
            axisTmp.m_invMaxForwardImpulse = 1.0f / (axisTmp.m_maxSideImpulse + FLT_EPSILON);
            axisTmp.m_invMaxSideImpulse = axisTmp.m_invMaxForwardImpulse;
            float impulse = axisTmp.m_forwardSlip * axisTmp.m_forwardInvDiag + step.m_deltaTime * force;
            axisTmp.m_forwardImpulse = impulse;
        }
    }
    if (params.m_axle[0].m_slipVelocity + params.m_axle[1].m_slipVelocity > 0.0f)
    {
        float totalForce = hkMath::fabs(params.m_axle[0].m_wheelDownForce) + hkMath::fabs(params.m_axle[1].m_wheelDownForce);
        float accel = totalForce * description.m_chassisMassInv;
        float scaleFactors[2];
        for (int i = 0; i < 2; ++i)
        {
            float deltaTime = accel * step.m_deltaTime;
            float slipVelocity = hkMath::max2(params.m_axle[i].m_slipVelocity, 0.0f);
            scaleFactors[i] = deltaTime >= slipVelocity ? 1.0f : deltaTime / slipVelocity;
            scaleFactors[i] = hkMath::max2(0.0001f, scaleFactors[i]);
        }
        sideMatrix[0] *= scaleFactors[0];
        sideMatrix[2] *= scaleFactors[1];
        {
            float scale = hkMath::sqrt(scaleFactors[0] * scaleFactors[1]);
            sideMatrix[1] *= scale;
            sideMatrix[3] *= scale;
        }
        for (int i = 0; i < 2; ++i)
        {
            hkpVehicleFrictionAxisTmp & axis = axes[i];
            axis.m_sideInvDiag *= scaleFactors[i];
            axis.m_sideDiag /= scaleFactors[i];
        }
    }
    {
        float inverse[4];
        inverse[0] = 1.0f;
        inverse[1] = 0.0f;
        inverse[2] = 0.0f;
        inverse[3] = 1.0f;
        {
            hkBool success = hkMathUtil::invert2x2Matrix(sideMatrix, inverse, 0.0f);
#line 553
        HK_ASSERT2(0x4e7da39b, success, "determinant of vehicle friction matrix = 0, maybe your position of the wheels are not set correctly");
        }
        axes[0].m_sideImpulse = -(inverse[0] * axes[0].m_sideVelocity + inverse[1] * axes[1].m_sideVelocity);
        axes[1].m_sideImpulse = -(inverse[2] * axes[0].m_sideVelocity + inverse[3] * axes[1].m_sideVelocity);
    }
    float relative[2];
    for (int i = 0; i < 2; ++i)
    {
        hkpVehicleFrictionAxisTmp const & axisTmp = axes[i];
        float relativeForward = axisTmp.m_forwardImpulse * axisTmp.m_invMaxForwardImpulse;
        float relativeSide = axisTmp.m_sideImpulse * axisTmp.m_invMaxSideImpulse;
        relative[i] = relativeForward * relativeForward + relativeSide * relativeSide;
    }
    if (hkMath::fabs(axes[0].m_forwardVelocity) >= params.m_maxVelocityForPositionalFriction)
    {
        status.m_axis[0].m_sideRhs = 0.0f;
        status.m_axis[0].m_forwardRhs = 0.0f;
        status.m_axis[1].m_sideRhs = 0.0f;
        status.m_axis[1].m_forwardRhs = 0.0f;
    }
    if (relative[0] > 1.0f || relative[1] > 1.0f)
    {
        if (relative[0] > 1.0f)
        {
            float scale = 1.0f / relative[0];
            status.m_axis[0].m_sideRhs *= scale;
            status.m_axis[0].m_forwardRhs *= scale;
        }
        if (relative[1] > 1.0f)
        {
            float scale = 1.0f / relative[1];
            status.m_axis[1].m_sideRhs *= scale;
            status.m_axis[1].m_forwardRhs *= scale;
        }
        int next, second;
        if (relative[0] > relative[1])
        {
            next = 0;
            second = 1;
        }
        else
        {
            next = 1;
            second = 0;
        }
        for (int i = 0; i < 2; ++i)
        {
            hkpVehicleFrictionAxisTmp & axis = axes[next];
            axis.m_sideImpulse = -axis.m_sideVelocity * axis.m_sideInvDiag;
            hkVehicleFrictionSolverClipImpulse(params.m_axle[next], axis, description.m_axleDescr[next], status.m_axis[next]);
            axes[second].m_sideVelocity += axis.m_sideImpulse * sideMatrix[1];
            next = second;
        }
        status.m_axis[0].m_forward_slip_velocity = axes[0].m_forwardImpulseLoss * axes[0].m_forwardDiag;
        status.m_axis[1].m_forward_slip_velocity = axes[1].m_forwardImpulseLoss * axes[1].m_forwardDiag;
        status.m_axis[0].m_side_slip_velocity = axes[0].m_sideVelocity;
        status.m_axis[1].m_side_slip_velocity = axes[1].m_sideVelocity;
    }
    else
    {
        hkVehicleFrictionSolverCalcRelativeForces(axes[0], status.m_axis[0]);
        hkVehicleFrictionSolverCalcRelativeForces(axes[1], status.m_axis[1]);
        status.m_axis[0].m_forward_slip_velocity = 0.0f;
        status.m_axis[1].m_forward_slip_velocity = 0.0f;
        status.m_axis[0].m_side_slip_velocity = 0.0f;
        status.m_axis[1].m_side_slip_velocity = 0.0f;
    }
    status.m_axis[0].m_delayed_forward_impulse = axes[0].m_forwardImpulse;
    status.m_axis[1].m_delayed_forward_impulse = axes[1].m_forwardImpulse;
    status.m_axis[0].m_side_force = axes[0].m_sideImpulse * step.m_invDeltaTime;
    status.m_axis[1].m_side_force = axes[1].m_sideImpulse * step.m_invDeltaTime;
    for (int i = 0; i < 2; ++i)
    {
        hkpVehicleFrictionAxisTmp const & axisTmp = axes[i];
        hkpVelocityAccumulator & chassisAccumulator = params.m_chassis;
        hkpVelocityAccumulator & body = *params.m_axle[i].m_ground;
        hkp1Lin2AngJacobian const & constraint = axisTmp.m_sideJacobian;
        hkSolver::loadVelocityAccumulators(chassisAccumulator, body);
        {
            hkpSolverElemTemp result;
            result.m_impulseApplied = 0.0f;
            hkSolver::applyImpulse(hkSimdReal::create(axisTmp.m_sideImpulse), constraint, chassisAccumulator, body, result);
        }
        hkSolver::storeVelocityAccumulators(chassisAccumulator, body);
    }
}
