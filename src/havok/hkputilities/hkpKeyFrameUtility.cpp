#include "havok/hkputilities/hkpKeyFrameUtility.h"

#define HK_FILE ".\\Constraint\\Keyframe\\hkpKeyFrameUtility.cpp"

void hkpKeyFrameUtility::KeyFrameInfo::fastSetUsingPositionOrientationPair(
    hkVector4 const & position, hkQuaternion const & rotation,
    hkVector4 const & nextPosition, hkQuaternion const & nextRotation, float invDeltaTime)
{
    m_position = position;
    m_linearVelocity.setSub4(nextPosition, position);
    m_linearVelocity.setMul4(invDeltaTime, m_linearVelocity);
    m_rotation = rotation;
    hkQuaternion delta;
    delta.setMulInverse(nextRotation, rotation);
    m_angularVelocity.setMul4(2.0f * invDeltaTime, delta.getImag());
    if (delta.getReal() < 0.0f)
        m_angularVelocity.setNeg4(m_angularVelocity);
}

hkpKeyFrameUtility::AccelerationInfo::AccelerationInfo()
{
    m_linearPositionFactor.setAll(1.0f);
    m_angularPositionFactor.setAll(1.0f);
    m_linearVelocityFactor.setAll(1.0f);
    m_angularVelocityFactor.setAll(1.0f);
    m_maxLinearAcceleration = 3.40282e38f;
    m_maxAngularAcceleration = 3.40282e38f;
    m_maxAllowedDistance = 3.40282e38f;
}

void hkpKeyFrameUtility::KeyFrameInfo::setUsingPositionOrientationPair(
    hkVector4 const & position, hkQuaternion const & rotation,
    hkVector4 const & nextPosition, hkQuaternion const & nextRotation, float invDeltaTime)
{
    m_position = position;
    m_linearVelocity.setSub4(nextPosition, position);
    m_linearVelocity.setMul4(invDeltaTime, m_linearVelocity);
    m_rotation = rotation;
    hkQuaternion delta;
    delta.setMulInverse(nextRotation, rotation);
    delta.normalize();
    if (!delta.hasValidAxis())
        m_angularVelocity.setZero4();
    else
    {
        float angle = delta.getAngle();
        delta.getAxis(m_angularVelocity);
        m_angularVelocity.setMul4(angle * invDeltaTime, m_angularVelocity);
    }
}

void hkpKeyFrameUtility::applyHardKeyFrame(
    hkVector4 const & position, hkQuaternion const & rotation, float invDeltaTime, hkpRigidBody * body)
{
    hkVector4 linearVelocity;
    hkVector4 centerOfMass;
    centerOfMass.setRotatedDir(rotation, body->getCenterOfMassLocal());
    centerOfMass.add4(position);
    linearVelocity.setSub4(centerOfMass, body->getCenterOfMassInWorld());
    linearVelocity.setMul4(invDeltaTime, linearVelocity);
    body->setLinearVelocity(linearVelocity);

    hkVector4 angularVelocity;
    hkQuaternion delta;
    delta.setMulInverse(rotation, body->getRotation());
    delta.normalize();
    if (!delta.hasValidAxis())
        angularVelocity.setZero4();
    else
    {
        float angle = delta.getAngle();
        delta.getAxis(angularVelocity);
        angularVelocity.setMul4(angle * invDeltaTime, angularVelocity);
    }
    body->setAngularVelocity(angularVelocity);
}

void hkpKeyFrameUtility::applyHardKeyFrameAsynchronously(
    hkVector4 const & position, hkQuaternion const & rotation, float invDeltaTime, hkpRigidBody * body)
{
    hkVector4 currentPosition;
    hkQuaternion currentRotation;
    hkSweptTransform const & swept = body->getRigidMotion()->m_motionState.getSweptTransform();
    hkSimdReal t = hkSimdReal::create((body->getWorld()->getCurrentTime() - swept.getBaseTime()) * swept.getInvDeltaTime());
    currentPosition.setInterpolate4(swept.m_centerOfMass0, swept.m_centerOfMass1, t);
    currentRotation.m_vec.setInterpolate4(swept.m_rotation0.m_vec, swept.m_rotation1.m_vec, t);
    currentRotation.m_vec.normalize4();

    {
        hkVector4 linearVelocity;
        hkVector4 centerOfMass;
        centerOfMass.setRotatedDir(rotation, body->getCenterOfMassLocal());
        centerOfMass.add4(position);
        linearVelocity.setSub4(centerOfMass, currentPosition);
        linearVelocity.setMul4(invDeltaTime, linearVelocity);
        body->setLinearVelocity(linearVelocity);

    }
    {
        hkVector4 angularVelocity;
        hkQuaternion delta;
        delta.setMulInverse(rotation, currentRotation);
        delta.normalize();
        if (!delta.hasValidAxis())
            angularVelocity.setZero4();
        else
        {
            delta.getAxis(angularVelocity);
            float angle = delta.getAngle();
            angularVelocity.setMul4(angle * invDeltaTime, angularVelocity);
        }
        body->setAngularVelocity(angularVelocity);
    }
}

hkSweptTransform & hkMotionState::getSweptTransform()
{
    return m_sweptTransform;
}

void hkpKeyFrameUtility::applySoftKeyFrame(KeyFrameInfo const & key, AccelerationInfo & accelInfo, float deltaTime, float invDeltaTime, hkpRigidBody * body)
{
#line 82
    HK_ASSERT2(0x34182658, accelInfo.m_linearPositionFactor(0) <= invDeltaTime, "SoftKeyframe will be unstable if linear position factor is greater than 1/detaTime");
    HK_ASSERT2(0x4cd1fff6, accelInfo.m_linearPositionFactor(1) <= invDeltaTime, "SoftKeyframe will be unstable if linear position factor is greater than 1/detaTime");
    HK_ASSERT2(0x67023fd1, accelInfo.m_linearPositionFactor(2) <= invDeltaTime, "SoftKeyframe will be unstable if linear position factor is greater than 1/detaTime");
    HK_ASSERT2(0x2b641943, accelInfo.m_angularPositionFactor(0) <= invDeltaTime, "SoftKeyframe will be unstable if angular position factor is greater than 1/detaTime");
    HK_ASSERT2(0x53542f40, accelInfo.m_angularPositionFactor(1) <= invDeltaTime, "SoftKeyframe will be unstable if angular position factor is greater than 1/detaTime");
    HK_ASSERT2(0x659b5db2, accelInfo.m_angularPositionFactor(2) <= invDeltaTime, "SoftKeyframe will be unstable if angular position factor is greater than 1/detaTime");

    HK_ASSERT2(0x63571671, accelInfo.m_linearVelocityFactor(0) <= invDeltaTime, "SoftKeyframe will be unstable if linear velocity factor is greater than 1/detaTime");
    HK_ASSERT2(0x649deeae, accelInfo.m_linearVelocityFactor(1) <= invDeltaTime, "SoftKeyframe will be unstable if linear velocity factor is greater than 1/detaTime");
    HK_ASSERT2(0x7d8c14ac, accelInfo.m_linearVelocityFactor(2) <= invDeltaTime, "SoftKeyframe will be unstable if linear velocity factor is greater than 1/detaTime");
    HK_ASSERT2(0x70b3e40f, accelInfo.m_angularVelocityFactor(0) <= invDeltaTime, "SoftKeyframe will be unstable if angular velocity factor is greater than 1/detaTime");
    HK_ASSERT2(0x46dcedad, accelInfo.m_angularVelocityFactor(1) <= invDeltaTime, "SoftKeyframe will be unstable if angular velocity factor is greater than 1/detaTime");
    HK_ASSERT2(0x3516ed27, accelInfo.m_angularVelocityFactor(2) <= invDeltaTime, "SoftKeyframe will be unstable if angular velocity factor is greater than 1/detaTime");

    hkVector4 deltaTime4;
    deltaTime4.setAll(deltaTime);
    hkVector4 positionError;
    positionError.setSub4(key.m_position, body->getPosition());
    if (positionError.lengthSquared3() > accelInfo.m_maxAllowedDistance * accelInfo.m_maxAllowedDistance)
    {
        positionError.setZero4();
        body->setPositionAndRotation(key.m_position, key.m_rotation);
        body->setAngularVelocity(key.m_angularVelocity);
        body->setLinearVelocity(key.m_linearVelocity);
    }
    hkQuaternion delta;
    delta.setMulInverse(key.m_rotation, body->getRotation());
    hkVector4 angularDifference;
    angularDifference.setMul4(2.0f, delta.getImag());
    if (delta.getReal() < 0.0f)
        angularDifference.setNeg4(angularDifference);

    hkVector4 linearPosDelta;
    linearPosDelta.setMul4(accelInfo.m_linearPositionFactor, positionError);
    hkVector4 deltaAngularVelocity;
    // Angular velocity correction from the rotation error.
    deltaAngularVelocity.setMul4(accelInfo.m_angularPositionFactor, angularDifference);
    hkVector4 linearMultiplier;
    linearMultiplier.setMul4(deltaTime4, accelInfo.m_linearVelocityFactor);
    hkVector4 angularFactor;
    angularFactor.setMul4(deltaTime4, accelInfo.m_angularVelocityFactor);
    hkVector4 linearVelocityError;
    linearVelocityError.setSub4(key.m_linearVelocity, body->getLinearVelocity());
    hkVector4 rotationChange;
    rotationChange.setSub4(key.m_angularVelocity, body->getAngularVelocity());
    linearVelocityError.mul4(linearMultiplier);
    rotationChange.mul4(angularFactor);
    linearVelocityError.add4(linearPosDelta);
    rotationChange.add4(deltaAngularVelocity);

    {
        float maxLinear = deltaTime * accelInfo.m_maxLinearAcceleration;
        float linearLengthSq = linearVelocityError.lengthSquared3();
        if (linearLengthSq > maxLinear * maxLinear)
        {
            float linearScale = maxLinear * hkMath::sqrtInverse(linearLengthSq);
            linearVelocityError.mul4(linearScale);
        }
        float maxAngularChange = deltaTime * accelInfo.m_maxAngularAcceleration;
        float angularLengthSq = rotationChange.lengthSquared3();
        if (angularLengthSq > maxAngularChange * maxAngularChange)
        {
            float angularScale = maxAngularChange * hkMath::sqrtInverse(angularLengthSq);
            rotationChange.mul4(angularScale);
        }

        {
            hkVector4 angularVelocity;
            angularVelocity.setAdd4(body->getAngularVelocity(), rotationChange);
            hkVector4 linearVelocity;
            linearVelocity.setAdd4(body->getLinearVelocity(), linearVelocityError);
            body->setAngularVelocity(angularVelocity);
            body->setLinearVelocity(linearVelocity);
        }
    }
}
