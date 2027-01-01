/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpconstraintsolver\hkpSimpleConstraintUtil.h"

/* ---------- constants */

#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Common/Base/Math/Vector/hkVector4Util.inl"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

hkBool HK_flyingcolors_constraintutil(false);

/* ---------- public code */

extern "C" void hkSimpleConstraintUtil_InitInfo(hkpSimpleConstraintInfoInitInput const & a,
    hkpSimpleConstraintInfoInitInput const & b, hkMatrix3 const & basis, hkpSimpleConstraintInfo & info)
{
    float detM12;
    hkVector4 const * bitangent;
    hkpSimpleConstraintInfoInitInput const * bodyInput = &a;
    {
        float invMassSum;
        invMassSum = a.m_inertiaAndMassInv(3) + b.m_inertiaAndMassInv(3);
        info.m_invMass.setDiagonal(invMassSum, invMassSum, invMassSum);
        hkVector4 const & contactNormal = basis.getColumn(0);
        hkVector4 const & axisY = basis.getColumn(1);
        bitangent = &basis.getColumn(2);
        info.m_contactBasis.setCols(contactNormal, axisY, *bitangent);
        float epsilon = 1.0e-11f;
        for (int i = 0; i < 2; ++i)
        {
            hkpSimpleConstraintInfo::BodyInfo & output = info.m_body[i];
            hkVector4 const & position = bodyInput->m_massRelativePos;
            output.m_jacobianTranspose.getColumn(0).setCross(position, contactNormal);
            output.m_jacobianTranspose.getColumn(1).setCross(position, axisY);
            output.m_jacobianTranspose.getColumn(2).setCross(position, *bitangent);
            hkVector4Util::setMul(bodyInput->m_inertiaInv, output.m_jacobianTranspose, output.m_invInertiaJacobian);
            hkVector4Util::transpose(output.m_jacobianTranspose);
            hkMatrix3 angularContribution;
            hkVector4Util::setMul(output.m_jacobianTranspose, output.m_invInertiaJacobian, angularContribution);
            hkVector4Util::add(info.m_invMass, angularContribution);
            output.m_invInertiaAndMass = bodyInput->m_inertiaAndMassInv;
            output.m_mass = 1.0f / hkMath::max2(bodyInput->m_inertiaAndMassInv(3), epsilon);
            output.m_transform = bodyInput->m_transform;
            bodyInput = &b;
        }
        hkVector4Util::invertSymmetric(info.m_invMass, epsilon, info.m_mass);
        info.getMass00() = 1.0f / hkMath::max2(epsilon, info.m_invMass(0, 0));
        detM12 = info.m_invMass(1, 1) * info.m_invMass(2, 2) - info.m_invMass(1, 2) * info.m_invMass(2, 1);
        info.getInvDetM12() = 1.0f / hkMath::max2(epsilon * epsilon, detM12);
    }
}

extern "C" void hkSimpleConstraintUtil_applyImpulse(hkpSimpleConstraintInfo const & info,
    hkVector4 const & impulse, hkpBodyVelocity & a, hkpBodyVelocity & b)
{
    hkVector4 linear;
    linear._setMul3(info.m_contactBasis, impulse);
    a.m_linear.addMul4(info.m_body[0].m_invInertiaAndMass.getSimdAt(3), linear);
    b.m_linear.subMul4(info.m_body[1].m_invInertiaAndMass.getSimdAt(3), linear);
    hkVector4 angularA;
    hkVector4 angularB;
    angularA._setMul3(info.m_body[0].m_invInertiaJacobian, impulse);
    a.m_angular.add4(angularA);
    angularB._setMul3(info.m_body[1].m_invInertiaJacobian, impulse);
    b.m_angular.sub4(angularB);
    a.m_angular.zeroElement(3);
    b.m_angular.zeroElement(3);
    a.m_linear.zeroElement(3);
    b.m_linear.zeroElement(3);
}

extern "C" void hkSimpleConstraintUtil_getPointVelocity(hkpSimpleConstraintInfo const & info,
    hkpBodyVelocity const & a, hkpBodyVelocity const & b, hkVector4 & velocity)
{
    hkVector4 angularA;
    hkVector4 angularB;
    hkVector4 linear;
    angularA._setMul3(info.m_body[0].m_jacobianTranspose, a.m_angular);
    angularB._setMul3(info.m_body[1].m_jacobianTranspose, b.m_angular);
    linear.setSub4(a.m_linear, b.m_linear);
    angularA.sub4(angularB);
    linear._setRotatedInverseDir(info.m_contactBasis, linear);
    velocity.setAdd4(angularA, linear);
}

extern "C" float hkSimpleConstraintUtil_Collide(hkpSimpleConstraintInfo const & info,
    hkpSimpleConstraintUtilCollideParams & input, hkpBodyVelocity & a, hkpBodyVelocity & b)
{
    if (!HK_flyingcolors_constraintutil)
    {
        hkpProcessFlyingColors(HK_flyingcolors_constraintutil);
        if (!HK_flyingcolors_constraintutil)
        {
            return 0.0f;
        }
    }

    hkVector4 pointVelocity;
    hkSimpleConstraintUtil_getPointVelocity(info, a, b, pointVelocity);
    if (pointVelocity(0) > input.m_externalSeparatingVelocity)
    {
        pointVelocity(0) = input.m_externalSeparatingVelocity;
        if (input.m_externalSeparatingVelocity >= input.m_extraSeparatingVelocity)
        {
            return 0.0f;
        }
    }
    pointVelocity.setNeg4(pointVelocity);
    float restitutionVelocity = pointVelocity(0) * input.m_restitution;
    pointVelocity(0) += restitutionVelocity + input.m_extraSeparatingVelocity;
    {
        hkVector4 contactImpulse;
        contactImpulse._setMul3(info.m_mass, pointVelocity);
        {
            hkVector4 impulseSquared;
            {
                hkVector4 finalVelocity;
                float maxImpulse = input.m_maxImpulse;
                input.m_contactImpulseLimitBreached = false;
                if (contactImpulse(0) > maxImpulse)
                {
                    float impulseScale = maxImpulse / contactImpulse(0);
                    contactImpulse.mul4(impulseScale);
                    input.m_contactImpulseLimitBreached = true;
                }
                impulseSquared.setMul4(contactImpulse, contactImpulse);
                float tangential = impulseSquared(1) + impulseSquared(2);
                float frictionSquared = input.m_friction * input.m_friction * impulseSquared(0);
                if (tangential > frictionSquared || contactImpulse(0) < 0.0f)
                {
                    float oldSpeedSquared = pointVelocity(1) * pointVelocity(1) + pointVelocity(2) * pointVelocity(2);
                    {
                        contactImpulse.setZero4();
                        float normalImp = info.getMass00() * pointVelocity(0);
                        if (normalImp > maxImpulse)
                        {
                            normalImp = maxImpulse;
                            input.m_contactImpulseLimitBreached = true;
                        }
                        pointVelocity.subMul4(hkSimdReal::create(normalImp), info.m_invMass.getColumn(0));
                        contactImpulse(0) = normalImp;
                        float frictionLimit;
                        float iz;
                        {
                            float velY = pointVelocity(1);
                            {
                                float frictionY;
                                {
                                    float vz = pointVelocity(2);
                                    hkMatrix3 const & matrix = info.m_invMass;
                                    frictionY = info.getInvDetM12() * (velY * matrix(2, 2) - vz * matrix(1, 2));
                                    iz = info.getInvDetM12() * (vz * matrix(1, 1) - velY * matrix(1, 2));
                                    float frictionImpulseSquared = frictionY * frictionY + iz * iz;
                                    frictionLimit = contactImpulse(0) * input.m_friction;
                                    frictionSquared = frictionLimit * frictionLimit;
                                    if (frictionImpulseSquared > frictionSquared)
                                    {
                                        float scale = hkMath::sqrt(frictionSquared / frictionImpulseSquared);
                                        frictionY *= scale;
                                        iz *= scale;
                                    }
                                    contactImpulse(1) = frictionY;
                                    contactImpulse(2) = iz;
                                    pointVelocity.subMul4(hkSimdReal::create(frictionY), info.m_invMass.getColumn(1));
                                    pointVelocity.subMul4(hkSimdReal::create(iz), info.m_invMass.getColumn(2));
                                }
                            }
                        }
                    }


                    {
                        float impulseCorrection = hkMath::max2(0.0f, info.getMass00() * (pointVelocity(0) - restitutionVelocity));
                        if (contactImpulse(0) + impulseCorrection > maxImpulse)
                        {
                            impulseCorrection = maxImpulse - contactImpulse(0);
                            input.m_contactImpulseLimitBreached = true;
                        }
                        pointVelocity.subMul4(impulseCorrection, info.m_invMass.getColumn(0));
                        contactImpulse(0) += impulseCorrection;
                        {
                            float finalSpeedSquared = pointVelocity(1) * pointVelocity(1) + pointVelocity(2) * pointVelocity(2);
                            finalSpeedSquared = hkMath::min2(finalSpeedSquared, oldSpeedSquared);
                            float tangentialSpeed = hkMath::sqrt(finalSpeedSquared);
                            float effectiveMass = info.getMass00();
                            contactImpulse(0) += effectiveMass * tangentialSpeed * input.m_extraSlope;
                            if (contactImpulse(0) > maxImpulse)
                            {
                                contactImpulse(0) = maxImpulse;
                                input.m_contactImpulseLimitBreached = true;
                            }
                        }
                    }
                }
                hkSimpleConstraintUtil_applyImpulse(info, contactImpulse, a, b);
                hkSimpleConstraintUtil_getPointVelocity(info, a, b, finalVelocity);
            }
        }
        return contactImpulse(0);
    }
}

float hkpSimpleConstraintInfo::BodyInfo::getEnergy(hkpBodyVelocity const & velocity) const
{
    float totalEnergy;
    hkVector4 energyVector;
    hkVector4 localOmega;
    hkVector4 kineticEnergy;
    localOmega._setRotatedInverseDir(m_transform->getRotation(), velocity.m_angular);
    {
        hkVector4 inertiaInv;
        inertiaInv.setMax4(m_invInertiaAndMass, reinterpret_cast<hkVector4 const &>(hkQuadRealEps));
        {
            hkVector4 massAndInertia;
            massAndInertia.setReciprocal4(inertiaInv);
            {
                hkVector4 omegaSquared;
                {
                    hkVector4 angularEnergy;
                    hkVector4 linearSquared;
                    omegaSquared.setMul4(localOmega, localOmega);
                    linearSquared.setMul4(velocity.m_linear, velocity.m_linear);
                    angularEnergy.setMul4(massAndInertia, omegaSquared);
                    energyVector.setMul4(massAndInertia.getSimdAt(3), linearSquared);
                    kineticEnergy.setAdd4(angularEnergy, energyVector);
                }
            }
        }
    }
    totalEnergy = kineticEnergy.horizontalAdd3();
    return totalEnergy;
}

void hkVector4Util::setMul(hkMatrix3 const & aTb, hkMatrix3 const & bTc, hkMatrix3 & aTcOut)
{
#line 281
    HK_ASSERT(0x6d9d1d43, &aTcOut != &aTb);
    HK_ASSERT(0x64a8df81, &aTcOut != &bTc);
    rotatePoints(aTb, &bTc.getColumn(0), 3, &aTcOut.getColumn(0));
}

void hkVector4Util::transpose(hkMatrix3 & matrix)
{
    float a01 = matrix(0, 1);
    matrix(0, 1) = matrix(1, 0);
    matrix(1, 0) = a01;
    float m02 = matrix(0, 2);
    matrix(0, 2) = matrix(2, 0);
    matrix(2, 0) = m02;
    {
        float yz = matrix(1, 2);
        matrix(1, 2) = matrix(2, 1);
        matrix(2, 1) = yz;
    }
}

void hkVector4Util::add(hkMatrix3 & matrix, hkMatrix3 const & other)
{
    matrix.getColumn(0).add4(other.getColumn(0));
    matrix.getColumn(1).add4(other.getColumn(1));
    matrix.getColumn(2).add4(other.getColumn(2));
}

void hkVector4Util::invertSymmetric(hkMatrix3 const & matrix, float epsilon, hkMatrix3 & result)
{
    hkVector4 r0;
    hkVector4 col1;
    hkVector4 xy;
    r0.setCross(matrix.getColumn(1), matrix.getColumn(2));
    col1.setCross(matrix.getColumn(2), matrix.getColumn(0));
    xy.setCross(matrix.getColumn(0), matrix.getColumn(1));
    hkSimdReal minDeterminant = hkSimdReal::create(epsilon * epsilon * epsilon);
    hkSimdReal determinant = matrix.getColumn(0).dot3(r0);
    hkSimdReal_setMax(determinant, minDeterminant, determinant);
    hkSimdReal simdOne(hkQuadReal1111);
    hkSimdReal reciprocal = simdOne / determinant;
    result.getColumn(0).setMul4(reciprocal, r0);
    result.getColumn(1).setMul4(reciprocal, col1);
    result.getColumn(2).setMul4(reciprocal, xy);
}

float & hkpSimpleConstraintInfo::getMass00()
{
    return m_invMass.getColumn(0)(3);
}

float hkpSimpleConstraintInfo::getMass00() const
{
    return m_invMass.getColumn(0)(3);
}

float & hkpSimpleConstraintInfo::getInvDetM12()
{
    return m_invMass.getColumn(1)(3);
}

float hkpSimpleConstraintInfo::getInvDetM12() const
{
    return m_invMass.getColumn(1)(3);
}

/* ---------- private code */

/* ---------- reverse engineering */

// class hkBool HK_flyingcolors_constraintutil; // "?HK_flyingcolors_constraintutil@@3VhkBool@@A"

// hkSimpleConstraintUtil_InitInfo;
// hkSimpleConstraintUtil_applyImpulse;
// hkSimpleConstraintUtil_getPointVelocity;
// hkSimpleConstraintUtil_Collide;
// public: float hkpSimpleConstraintInfo::BodyInfo::getEnergy(struct hkpBodyVelocity const &) const;
// void hkVector4Util::setMul(class hkMatrix3const &, class hkMatrix3const &, class hkMatrix3&);
// void hkVector4Util::transpose(class hkMatrix3&);
// void hkVector4Util::add(class hkMatrix3&, class hkMatrix3const &);
// void hkVector4Util::invertSymmetric(class hkMatrix3const &, float, class hkMatrix3&);
// public: float & hkpSimpleConstraintInfo::getMass00(void);
// public: float & hkpSimpleConstraintInfo::getInvDetM12(void);
// public: float hkpSimpleConstraintInfo::getMass00(void) const;
// public: float hkpSimpleConstraintInfo::getInvDetM12(void) const;

//hkSimpleConstraintUtil_InitInfo
//{
//    mangled_ppc("hkSimpleConstraintUtil_InitInfo");
//};

//hkSimpleConstraintUtil_applyImpulse
//{
//    mangled_ppc("hkSimpleConstraintUtil_applyImpulse");
//};

//hkSimpleConstraintUtil_getPointVelocity
//{
//    mangled_ppc("hkSimpleConstraintUtil_getPointVelocity");
//};

//hkSimpleConstraintUtil_Collide
//{
//    mangled_ppc("hkSimpleConstraintUtil_Collide");
//};

//public: float hkpSimpleConstraintInfo::BodyInfo::getEnergy(struct hkpBodyVelocity const &) const
//{
//    mangled_ppc("?getEnergy@BodyInfo@hkpSimpleConstraintInfo@@QBAMABUhkpBodyVelocity@@@Z");
//};

//void hkVector4Util::setMul(class hkMatrix3const &, class hkMatrix3const &, class hkMatrix3&)
//{
//    mangled_ppc("?setMul@hkVector4Util@@YAXABVhkMatrix3@@0AAV2@@Z");
//};

//void hkVector4Util::transpose(class hkMatrix3&)
//{
//    mangled_ppc("?transpose@hkVector4Util@@YAXAAVhkMatrix3@@@Z");
//};

//void hkVector4Util::add(class hkMatrix3&, class hkMatrix3const &)
//{
//    mangled_ppc("?add@hkVector4Util@@YAXAAVhkMatrix3@@ABV2@@Z");
//};

//void hkVector4Util::invertSymmetric(class hkMatrix3const &, float, class hkMatrix3&)
//{
//    mangled_ppc("?invertSymmetric@hkVector4Util@@YAXABVhkMatrix3@@MAAV2@@Z");
//};

//public: float & hkpSimpleConstraintInfo::getMass00(void)
//{
//    mangled_ppc("?getMass00@hkpSimpleConstraintInfo@@QAAAAMXZ");
//};

//public: float & hkpSimpleConstraintInfo::getInvDetM12(void)
//{
//    mangled_ppc("?getInvDetM12@hkpSimpleConstraintInfo@@QAAAAMXZ");
//};

//public: float hkpSimpleConstraintInfo::getMass00(void) const
//{
//    mangled_ppc("?getMass00@hkpSimpleConstraintInfo@@QBAMXZ");
//};

//public: float hkpSimpleConstraintInfo::getInvDetM12(void) const
//{
//    mangled_ppc("?getInvDetM12@hkpSimpleConstraintInfo@@QBAMXZ");
//};

