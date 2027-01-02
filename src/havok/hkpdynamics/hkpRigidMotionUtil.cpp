/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkpdynamics/hkpRigidMotionUtil.h"
#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpdynamics/hkpThinBoxMotion.h"
#include "havok/hkpconstraintsolver/hkpSolverInfo.h"
#include "havok/hkpconstraintsolver/hkpVelocityAccumulator.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

float calcVelocityForDeactivation(hkpMotion const & motion, float radius);
int hkRigidMotionUtilCheckDeactivation(hkpSolverInfo const & info, hkpMotion & motion);

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Motion\\Util\\hkpRigidMotionUtil.cpp"

extern "C" int hkRigidMotionUtilCanDeactivateFinal(hkpSolverInfo const & info, hkpMotion * const * motions, int numMotions, int motionOffset)
{
    int i = numMotions - 1;
    float val;
    for (; i >= 0; ++motions, --i)
    {
        hkpMotion & motion = *hkAddByteOffset(*motions, motionOffset);
#line 155
        HK_ASSERT2(0xf03245df, motion.m_type != hkpMotion::MOTION_FIXED, "Internal error, checking fixed motion is not allowed");
        float radius = hkMath::min2(1.0f, motion.m_motionState.m_objectRadius);
        float minSpeed = 0.1f;
        val = 0.25f * calcVelocityForDeactivation(motion, radius) - minSpeed * minSpeed;
        hkCheckDeterminismUtil::checkMt(0xf0000041, val);
        hkCheckDeterminismUtil::checkMt(0xf0000042, motion.getNumInactiveFrames(0));
        hkCheckDeterminismUtil::checkMt(0xf0000043, motion.getNumInactiveFrames(1));
        if (motion.getNumInactiveFrames(0) > motion.getNumInactiveFrames(1))
        {
            if (val > motion.m_deactivationRefPosition[0](3))
            {
                return 0;
            }
        }
        else
        {
            if (val > motion.m_deactivationRefPosition[1](3))
            {
                return 0;
            }
        }
    }
    return 1;
}

float calcVelocityForDeactivation(hkpMotion const & motion, float radius)
{
    float linearVelocitySquared = motion.m_linearVelocity.lengthSquared3();
    float angularVelocitySquared = motion.m_angularVelocity.lengthSquared3();
    float result = radius * radius * angularVelocitySquared + linearVelocitySquared;
    return result;
}

extern "C" void hkRigidMotionUtilStep(hkStepInfo const & step, hkpMotion * const * motions, int numMotions, int motionOffset)
{
    for (int i = numMotions - 1; i >= 0; ++motions, --i)
    {
        hkpMotion * motion = hkAddByteOffset(*motions, motionOffset);
        if (motion->m_type != hkpMotion::MOTION_FIXED)
        {
            hkSweptTransformUtil::_stepMotionState(step, motion->m_linearVelocity, motion->m_angularVelocity, motion->m_motionState);
        }
    }
}

extern "C" int hkRigidMotionUtilApplyForcesAndStep(hkpSolverInfo const & info, hkStepInfo const & step, hkVector4 const & deltaVelocity, hkpMotion * const * motions, int numMotions, int motionOffset)
{
    int minInactive = 0x7fffffff;
    for (int i = numMotions - 1; i >= 0; ++motions, --i)
    {
        hkpMotion * motion = hkAddByteOffset(*motions, motionOffset);
        hkSimdReal gravityFactor(motion->m_gravityFactor);
        switch (motion->m_type)
        {
        case hkpMotion::MOTION_FIXED:
            continue;
        case hkpMotion::MOTION_THIN_BOX_INERTIA:
            {
                hkpThinBoxMotion * box = static_cast<hkpThinBoxMotion *>(motion);
                box->m_linearVelocity.addMul4(gravityFactor, deltaVelocity);
                float one = 1.0f;
                float deltaTime = step.m_deltaTime;
                box->m_linearVelocity.mul4(hkMath::max2(0.0f, one - deltaTime * box->m_motionState.m_linearDamping));
                box->m_angularVelocity.mul4(hkMath::max2(0.0f, one - deltaTime * box->m_motionState.m_angularDamping));

                hkVector4 angularMomentum;
                {
                    hkVector4 localMomentum;
                    hkVector4 inertia;
                    localMomentum.setRotatedInverseDir(box->getTransform().getRotation(), box->m_angularVelocity);
                    inertia.setReciprocal4(box->m_inertiaAndMassInv);
                    localMomentum.mul4(inertia);
                    angularMomentum.setRotatedDir(box->getTransform().getRotation(), localMomentum);
                }
                hkSweptTransformUtil::_stepMotionState(step, box->m_linearVelocity, box->m_angularVelocity, box->m_motionState);
                {
                    hkVector4 localVelocity;
                    localVelocity.setRotatedInverseDir(box->getTransform().getRotation(), angularMomentum);
                    localVelocity.mul4(box->m_inertiaAndMassInv);
                    box->m_angularVelocity.setRotatedDir(box->getTransform().getRotation(), localVelocity);
                }
                hkSweptTransformUtil::_clipVelocities(motion->m_motionState, motion->m_linearVelocity, motion->m_angularVelocity);
            }
            goto checkDeactivation;
        case hkpMotion::MOTION_KEYFRAMED:
            break;
        default:
            motion->m_linearVelocity.addMul4(gravityFactor, deltaVelocity);
        case hkpMotion::MOTION_CHARACTER:
            {
                float one = 1.0f;
                float deltaTime = step.m_deltaTime;
                motion->m_linearVelocity.mul4(hkMath::max2(0.0f, one - deltaTime * motion->m_motionState.m_linearDamping));
                motion->m_angularVelocity.mul4(hkMath::max2(0.0f, one - deltaTime * motion->m_motionState.m_angularDamping));
            }
        }
        hkSweptTransformUtil::_stepMotionState(step, motion->m_linearVelocity, motion->m_angularVelocity, motion->m_motionState);
    checkDeactivation:
        minInactive = hkMath::min2(minInactive, hkRigidMotionUtilCheckDeactivation(info, *motion));
    }
    return minInactive;
}

extern "C" hkpVelocityAccumulator * hkRigidMotionUtilApplyForcesAndBuildAccumulators(hkStepInfo const & info, hkpMotion * const * motions, int numMotions, int motionOffset, hkpVelocityAccumulator * accumulators)
{
    for (int i = numMotions - 1; i >= 0; ++motions, ++accumulators, --i)
    {
        hkpMotion * motion = hkAddByteOffset(*motions, motionOffset);
        if (i > 1)
        {
            hkpVelocityAccumulator * nextAcc;
            {
                hkpMotion * nextMotion = hkAddByteOffset(motions[2], motionOffset);
                nextAcc = hkAddByteOffset(accumulators, 256);
                hkMath::forcePrefetch<256>(nextMotion);
            }
            hkMath::prefetch128(nextAcc);
        }
        switch (motion->m_type)
        {
        case hkpMotion::MOTION_INVALID:
#line 299
            HK_ASSERT2(0xf03243ee, 0, "hkpMotion::MOTION_INVALID detected");
        case hkpMotion::MOTION_BOX_INERTIA:
        case hkpMotion::MOTION_THIN_BOX_INERTIA:
            {
                float deltaTime;
                hkMotionState const * state;
                {
                    float one = 1.0f;
                    deltaTime = info.m_deltaTime;
                    motion->m_linearVelocity.mul4(hkMath::max2(0.0f, one - deltaTime * motion->m_motionState.m_linearDamping));
                    motion->m_angularVelocity.mul4(hkMath::max2(0.0f, one - deltaTime * motion->m_motionState.m_angularDamping));
                    hkpVelocityAccumulator * acc = accumulators;
                    acc->getCoreFromWorldMatrix().setTranspose(motion->getTransform().getRotation());
                    acc->m_type = hkpVelocityAccumulator::HK_RIGID_BODY;
                    hkpMotion * m = motion;
                    acc->m_invMasses = m->m_inertiaAndMassInv;
                    acc->m_linearVel = motion->m_linearVelocity;
                    state = &motion->m_motionState;
                    hkSweptTransformUtil::calcCenterOfMassAt(*state, info.m_startTime, acc->getCenterOfMassInWorld());
                    acc->m_angularVel._setRotatedDir(acc->getCoreFromWorldMatrix(), motion->m_angularVelocity);
                    acc->m_deactivationClass = motion->getDeactivationClass();
                    acc->m_gravityFactor = motion->m_gravityFactor;
                }
            }
            break;
        case hkpMotion::MOTION_CHARACTER:
            accumulators->m_type = hkpVelocityAccumulator::HK_NO_GRAVITY_RIGID_BODY;
            goto sphere;
        case hkpMotion::MOTION_SPHERE_INERTIA:
            accumulators->m_type = hkpVelocityAccumulator::HK_RIGID_BODY;
        sphere:
            {
                float deltaTime;
                hkMotionState const * state;
                {
                    float one = 1.0f;
                    deltaTime = info.m_deltaTime;
                    motion->m_linearVelocity.mul4(hkMath::max2(0.0f, one - deltaTime * motion->m_motionState.m_linearDamping));
                    motion->m_angularVelocity.mul4(hkMath::max2(0.0f, one - deltaTime * motion->m_motionState.m_angularDamping));
                    hkpVelocityAccumulator * acc = accumulators;
                    acc->m_invMasses = motion->m_inertiaAndMassInv;
                    state = &motion->m_motionState;
                    hkSweptTransformUtil::calcCenterOfMassAt(*state, info.m_startTime, acc->getCenterOfMassInWorld());
                    acc->m_angularVel = motion->m_angularVelocity;
                    acc->m_linearVel = motion->m_linearVelocity;
                    acc->getCoreFromWorldMatrix().setIdentity();
                    acc->m_deactivationClass = motion->getDeactivationClass();
                    acc->m_gravityFactor = motion->m_gravityFactor;
                }
            }
            break;
        case hkpMotion::MOTION_FIXED:
            {
                hkpVelocityAccumulator * acc;
#line 367
                HK_ASSERT2(0x7a3053cc, 0, "fixed rigid bodies cannot go into the solver");
                acc = accumulators;
                acc->setFixed();
            }
            break;
        case hkpMotion::MOTION_KEYFRAMED:
            {
                hkpVelocityAccumulator * acc = accumulators;
                acc->m_type = hkpVelocityAccumulator::HK_KEYFRAMED_RIGID_BODY;
                acc->m_invMasses.setZero4();
                acc->getCenterOfMassInWorld() = motion->getCenterOfMassInWorld();
                acc->m_angularVel = motion->m_angularVelocity;
                acc->m_linearVel = motion->m_linearVelocity;
                acc->getCoreFromWorldMatrix().setIdentity();
                acc->m_gravityFactor = motion->m_gravityFactor;
            }
            break;
        default:
#line 393
            HK_ASSERT2(0xf0323456, 0, "Unknown motion");
            break;
        }
    }
    return accumulators;
}

extern "C" int hkRigidMotionUtilApplyAccumulators(hkpSolverInfo const & solverInfo, hkStepInfo const & stepInfo, hkpVelocityAccumulator const * accumulators, hkpMotion * const * motions, int numMotions, int motionOffset)
{
    hkVector4 angularMomentum;
    int minInactive;
    {
        hkpVelocityAccumulator const * acc = accumulators;
        minInactive = 0x7fffffff;
        {
            hkVector4 angVel;
            hkVector4 linVel;
        for (int i = numMotions - 1; i >= 0; ++motions, ++acc, --i)
        {
            hkpMotion * motion = hkAddByteOffset(*motions, motionOffset);
            if (i > 1)
            {
                hkpVelocityAccumulator const * nextAcc;
                {
                    hkpMotion * nextMotion = hkAddByteOffset(motions[2], motionOffset);
                    nextAcc = hkAddByteOffsetConst(acc, 256);
                    hkMath::forcePrefetch<256>(nextMotion);
                }
                hkMath::prefetch128(nextAcc);
            }
            switch (motion->m_type)
            {
            case hkpMotion::MOTION_INVALID:
#line 433
                HK_ASSERT2(0xf03243ed, 0, "hkpMotion::MOTION_INVALID detected");
            case hkpMotion::MOTION_THIN_BOX_INERTIA:
                {
                    hkpMotion * box = motion;
                    hkVector4 inertia;
                    {
                        hkVector4 localMomentum;
                        reinterpret_cast<__vector4 &>(localMomentum) = reinterpret_cast<__vector4 const &>(acc->m_angularVel);
                        inertia.setReciprocal4(box->m_inertiaAndMassInv);
                        localMomentum.mul4(inertia);
                        angularMomentum.setRotatedDir(box->getTransform().getRotation(), localMomentum);
                    }
                }
            case hkpMotion::MOTION_BOX_INERTIA:
                motion->m_linearVelocity = acc->m_linearVel;
                motion->m_angularVelocity._setRotatedDir(motion->getTransform().getRotation(), acc->m_angularVel);
                linVel = acc->getSumLinearVel();
                angVel.setRotatedDir(motion->getTransform().getRotation(), acc->getSumAngularVel());
                goto integrate;
            case hkpMotion::MOTION_KEYFRAMED:
                motion->m_linearVelocity = motion->m_linearVelocity;
                motion->m_angularVelocity = motion->m_angularVelocity;
                linVel = motion->m_linearVelocity;
                angVel = motion->m_angularVelocity;
                goto integrate;
            case hkpMotion::MOTION_SPHERE_INERTIA:
            case hkpMotion::MOTION_CHARACTER:
                motion->m_linearVelocity = acc->m_linearVel;
                motion->m_angularVelocity = acc->m_angularVel;
                linVel = acc->getSumLinearVel();
                angVel = acc->getSumAngularVel();
            integrate:
                hkSweptTransformUtil::_stepMotionState(stepInfo, linVel, angVel, motion->m_motionState);
                break;
            case hkpMotion::MOTION_DYNAMIC:
            case hkpMotion::MOTION_FIXED:
            default:
                break;
            }
            if (motion->m_type == hkpMotion::MOTION_THIN_BOX_INERTIA)
            {
                hkpMotion * box = motion;
                box->m_linearVelocity = acc->m_linearVel;
                {
                    hkVector4 localVel;
                    localVel.setRotatedInverseDir(box->getTransform().getRotation(), angularMomentum);
                    localVel.mul4(box->m_inertiaAndMassInv);
                    box->m_angularVelocity.setRotatedDir(box->getTransform().getRotation(), localVel);
                }
            }
            hkSweptTransformUtil::_clipVelocities(motion->m_motionState, motion->m_linearVelocity, motion->m_angularVelocity);
            minInactive = hkMath::min2(minInactive, hkRigidMotionUtilCheckDeactivation(solverInfo, *motion));
        }
        }
    }
    return minInactive;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/SweptTransform/hkSweptTransformUtil.inl"

void hkSweptTransformUtil::_stepMotionState(hkStepInfo const & info, hkVector4 & linearVelocity, hkVector4 & angularVelocity, hkMotionState & motionState)
{
    {
        if (motionState.getSweptTransform().getInvDeltaTime() != 0.0f)
        {
            float motionEndTime = motionState.getSweptTransform().getBaseTime() + 1.0f / motionState.getSweptTransform().getInvDeltaTime();
#line 116
            HK_ASSERT(0xf0f0083, hkMath::equal(info.m_startTime, motionEndTime ));
        }
    }
    {
        hkVector4 absLin;
        absLin.setAbs4(linearVelocity);
        hkVector4 absAng;
        absAng.setAbs4(angularVelocity);

        hkVector4 maxVel;
        maxVel.getQuad() = _stepMotionStateMaxVelf;
        int mask = absLin.compareLessThan4(maxVel).getMask() & absAng.compareLessThan4(maxVel).getMask();
        mask &= linearVelocity.compareEqual4(linearVelocity).getMask() & angularVelocity.compareEqual4(angularVelocity).getMask();
        if ((mask & hkVector4Comparison::MASK_XYZ) != hkVector4Comparison::MASK_XYZ)
        {
#line 132
            HK_WARN(0xf0123244, "Nan velocity or velocity > 1e6f detected, something is seriously wrong (probably bad inertia tensors ");
            linearVelocity = hkTransform::getIdentity().getColumn(0);
            angularVelocity = hkTransform::getIdentity().getColumn(0);
        }
    }

    motionState.getSweptTransform().m_centerOfMass0 = motionState.getSweptTransform().m_centerOfMass1;
    motionState.getSweptTransform().m_centerOfMass0(3) = info.m_startTime;

    float linVelSq = linearVelocity.lengthSquared3();
    if (linVelSq > motionState.m_maxLinearVelocity * motionState.m_maxLinearVelocity)
    {
        float f = motionState.m_maxLinearVelocity * hkMath::sqrtInverse(linVelSq);
        linearVelocity.mul4(f);
    }

    motionState.getSweptTransform().m_centerOfMass1.addMul4(info.m_deltaTime.val(), linearVelocity);
    motionState.getSweptTransform().m_centerOfMass1(3) = info.m_invDeltaTime;

    hkQuaternion newRotation = motionState.getSweptTransform().m_rotation1;
    motionState.getSweptTransform().m_rotation0 = newRotation;

    float angle;
    {
        hkQuaternion dq;
        dq.m_vec.setMul4(info.m_deltaTime * 0.5f, angularVelocity);
        float const pi = 3.14159274f;
        float dx2 = float(dq.m_vec.lengthSquared3()) * (4.0f / (pi * pi));

        float const a = 0.822948f;
        float const b = 0.130529f;
        float const c = 0.044408f;

        float const maxAnglePerStep = hkMath::min2(0.9f, info.m_deltaTime.val() * motionState.m_maxAngularVelocity);

        if (dx2 <= maxAnglePerStep * maxAnglePerStep)
        {
            float const dx4 = dx2 * dx2;
            float const w = 1.0f - a * dx2 - b * dx4 - c * dx2 * dx4;
            dq.m_vec(3) = w;
        }
        else
        {
            float factor = maxAnglePerStep * hkMath::sqrtInverse(dx2);
            angularVelocity.mul4(factor);
            dq.m_vec.mul4(factor);

            dx2 = maxAnglePerStep * maxAnglePerStep;
            float const dx4 = dx2 * dx2;
            float const w = 1.0f - a * dx2 - b * dx4 - c * dx2 * dx4;
            dq.m_vec(3) = w;
        }

        newRotation.setMul(dq, newRotation);
        newRotation.normalize();

        motionState.m_deltaAngle.setAdd4(dq.m_vec, dq.m_vec);
        angle = hkMath::sqrt(dx2) * pi;
        motionState.m_deltaAngle(3) = angle;
    }
    motionState.getSweptTransform().m_rotation1 = newRotation;
    hkSweptTransformUtil::calcTransAtT1(motionState.getSweptTransform(), motionState.getTransform());
}

void hkSweptTransformUtil::_clipVelocities(hkMotionState const & state, hkVector4 & linear, hkVector4 & angular)
{
    float linearVelocitySquared = linear.lengthSquared3();
    float angularVelocitySquared = angular.lengthSquared3();
    float maxLinear = state.m_maxLinearVelocity * state.m_maxLinearVelocity;
    float maxAngular = state.m_maxAngularVelocity * state.m_maxAngularVelocity;
    if (linearVelocitySquared > maxLinear || linearVelocitySquared != linearVelocitySquared)
    {
        float scale = state.m_maxLinearVelocity * hkMath::sqrtInverse(linearVelocitySquared);
        linear.mul4(scale);
        if (linearVelocitySquared != linearVelocitySquared)
        {
            linear = hkTransform::getIdentity().getColumn(0);
#line 91
            HK_WARN(0xf0124242, "Nan velocity detected, something is seriously wrong (probably bad inertia tensors)");
        }
    }
    if (angularVelocitySquared > maxAngular || angularVelocitySquared != angularVelocitySquared)
    {
        float scale = state.m_maxAngularVelocity * hkMath::sqrtInverse(angularVelocitySquared);
        angular.mul4(scale);
        if (angularVelocitySquared != angularVelocitySquared)
        {
            angular = hkTransform::getIdentity().getColumn(0);
#line 101
            HK_WARN(0xf0143243, "Nan velocity detected, something is seriously wrong (probably bad inertia tensors ");
        }
    }
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Motion\\Util\\hkpRigidMotionUtil.cpp"

int hkRigidMotionUtilCheckDeactivation(hkpSolverInfo const & info, hkpMotion & motion)
{
    hkCheckDeterminismUtil::checkMt(0xf0000030, motion.getNumInactiveFrames(0));
    hkCheckDeterminismUtil::checkMt(0xf0000031, motion.getNumInactiveFrames(1));
    unsigned int counter = motion.m_deactivationIntegrateCounter;
    hkCheckDeterminismUtil::checkMt(0xf0000032, counter);
    counter++;
    motion.m_deactivationIntegrateCounter = hkUint8(counter);
    if ((counter & 3) == 0)
    {
        int select;
        if ((counter & 15) != 0)
        {
            select = 0;
        }
        else
        {
            if (counter == 256)
            {
                motion.m_deactivationIntegrateCounter = 0xff;
                goto done;
            }
            motion.m_deactivationIntegrateCounter = 0;
            select = 1;
        }

        hkVector4 * refPos;
        hkSweptTransform * sweptTransform;
        float radius;
        unsigned int * refOrient;
        hkVector4 * position;
        hkVector4 * orientation;
        float velSqrd;
        radius = hkMath::min2(1.0f, motion.m_motionState.m_objectRadius);
#line 72
        HK_ASSERT2(0x5c457c12, radius > 0, "Radius was not set correctly for entity ");

        velSqrd = calcVelocityForDeactivation(motion, radius);
        {
            float & refVel = motion.m_deactivationRefPosition[select](3);
            refVel = hkMath::max2(refVel, velSqrd);
        }
        hkCheckDeterminismUtil::checkMt(0xf0000033, velSqrd);
        refPos = &motion.m_deactivationRefPosition[select];
        hkCheckDeterminismUtil::checkMt(0xf0000034, *refPos);
        refOrient = &motion.m_deactivationRefOrientation[select];
        sweptTransform = &motion.m_motionState.getSweptTransform();
        position = &sweptTransform->m_centerOfMass1;
        orientation = &sweptTransform->m_rotation1.m_vec;

        while (true)
        {
            hkpSolverInfo::DeactivationInfo const & deactInfo = info.m_deactivationInfo[motion.m_motionState.m_deactivationClass];
            float maxDistSqrd = deactInfo.m_maxDistSqrd[select];
            hkVector4 diff;
            diff.setSub4(*refPos, *position);
            {
                float distSq = diff.lengthSquared3();
                if (distSq > maxDistSqrd) break;
                float maxRotSqrd;
                float rotSqrd;
                {
                    hkQuaternion q;
                    hkVector4Util::unPackInt32IntoQuaternion(*refOrient, q.m_vec);
                    maxRotSqrd = deactInfo.m_maxRotSqrd[select];
                    {
                        hkVector4 diffRot;
                        diffRot.setSub4(q.m_vec, *orientation);
                        rotSqrd = diffRot.lengthSquared4();
                        if (rotSqrd > maxRotSqrd) break;
                    }
                }
            }
            motion.incrementNumInactiveFramesMt(select, info.m_deactivationNumInactiveFramesSelectFlag[select]);
            hkCheckDeterminismUtil::checkMt(0xf0000035, select);
            hkCheckDeterminismUtil::checkMt(0xf0000036, motion.getNumInactiveFrames(select));
            goto done;
        }
        motion.zeroNumInactiveFramesMt(select, info.m_deactivationNumInactiveFramesSelectFlag[select]);
        {
            hkVector4 newRefPos;
            reinterpret_cast<__vector4 &>(newRefPos) = reinterpret_cast<__vector4 const &>(*position);
            newRefPos.zeroElement(3);
            *refPos = newRefPos;
        }
        hkCheckDeterminismUtil::checkMt(0xf0000037, *refPos);
        *refOrient = hkVector4Util::packQuaternionIntoInt32(*orientation);
    }
done:
    return hkMath::max2(motion.getNumInactiveFrames(0), motion.getNumInactiveFrames(1));
}

void hkSweptTransformUtil::calcCenterOfMassAt(hkMotionState const & state, float time, hkVector4 & center)
{
    float t = state.getSweptTransform().getInterpolationValue(time);
    center.setInterpolate4(state.getSweptTransform().m_centerOfMass0, state.getSweptTransform().m_centerOfMass1, t);
}

hkVector4 const & hkpVelocityAccumulator::getSumLinearVel() const
{
    return getScratch0();
}

hkVector4 const & hkpVelocityAccumulator::getSumAngularVel() const
{
    return getScratch1();
}

hkVector4 const & hkpVelocityAccumulator::getScratch0() const
{
    return m_scratch0;
}

hkVector4 const & hkpVelocityAccumulator::getScratch1() const
{
    return m_coreFromWorldMatrix.getColumn(0);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/SweptTransform/hkSweptTransform.inl"

float hkSweptTransform::getInterpolationValue(float t) const
{
#line 28
    HK_ASSERT2(0xf0ff0080, getInvDeltaTime() == 0 || getInvDeltaTime() > 0.01f, "hkSweptTransforms time period (which corresponds to simulation-step deltaTime) is neither set to infinity (as for fixed/not-integrated motion) nor is less than 100 seconds.");
    float dt = (t - getBaseTime()) * getInvDeltaTime();
#line 31
    HK_ASSERT2(0xf0ff0080, dt >= 0.0f, "Disable this assert if it gets fired from your user code. It is only used to check internal consistency.");
#line 32
    HK_ASSERT2(0xf0ff0080, dt <= 1.01f, "Disable this assert if it gets fired from your user code. It is only used to check internal consistency.");
    return dt;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Motion/hkpMotion.inl"

void hkpMotion::incrementNumInactiveFramesMt(int select, int worldDeactivationNumInactiveFramesSelectFlag)
{
#line 207
    HK_ASSERT2(0xad7654db, (worldDeactivationNumInactiveFramesSelectFlag & 0xfffffffc) == 0, "World's deactivation flag must be 0 or 1.");
    int numInactiveFrames = getNumInactiveFramesMt(select, worldDeactivationNumInactiveFramesSelectFlag);
    int dc = m_deactivationNumInactiveFrames[select];
    int motionDeactivationFlag = dc >> 14;
#line 211
    HK_ASSERT2(0xad8155dd, motionDeactivationFlag != worldDeactivationNumInactiveFramesSelectFlag, "Flags match -- deactivation run for the 2nd time?");
    dc = dc & 0x7f;
    int newdc = dc + 1 - (dc >> 6);
    dc = newdc | (dc << 7) | (worldDeactivationNumInactiveFramesSelectFlag << 14);
    m_deactivationNumInactiveFrames[select] = hkUint16(dc);
#line 216
    HK_ASSERT2(0xad8555dd, numInactiveFrames == getNumInactiveFramesMt(select, worldDeactivationNumInactiveFramesSelectFlag), "Num inactive frames changed.");
}

void hkpMotion::zeroNumInactiveFramesMt(int select, int worldDeactivationNumInactiveFramesSelectFlag)
{
    int numInactiveFrames = getNumInactiveFramesMt(select, worldDeactivationNumInactiveFramesSelectFlag);
    int dc = m_deactivationNumInactiveFrames[select];
    int motionDeactivationFlag = dc >> 14;
#line 225
    HK_ASSERT2(0xad8455dd, motionDeactivationFlag != worldDeactivationNumInactiveFramesSelectFlag, "Flags match -- deactivation run for the 2nd time?");
    dc = dc & 0x7f;
    dc = (dc << 7) | (worldDeactivationNumInactiveFramesSelectFlag << 14);
    m_deactivationNumInactiveFrames[select] = hkUint16(dc);
#line 229
    HK_ASSERT2(0xad8756dd, numInactiveFrames == getNumInactiveFramesMt(select, worldDeactivationNumInactiveFramesSelectFlag), "Num inactive frames changed.");
}
