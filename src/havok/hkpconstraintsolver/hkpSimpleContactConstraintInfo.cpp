/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkpconstraintsolver/hkpSimpleContactConstraintInfo.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpdynamics/hkpCollisionListener.h"
#include "havok/hkbase/hkContactPointClass.h"

/* ---------- globals */

float HK_CONTACT_LINEAR_ERROR_RECOVERY_VELOCITY = 1.0f;
float HK_CONTACT_EXPONENTIAL_ERROR_RECOVERY_VELOCITY = 0.05f;
extern "C" float const hkUFloat8_intToReal[256];

namespace hkVector4Util
{
    void releaseRegisters(unsigned int mask);
}

/* ---------- public code */

namespace hkJacobianBuilder
{
    void exitBuilder()
    {
        hkVector4Util::releaseRegisters(0x0fff0000);
    }

    void mulInvJacDiag(hkp2AngJacobian * jac, float scale)
    {
        jac->setInvJacDiag(jac->getInvJacDiag() * scale);
    }

    // The Xbox 360 build returns immediately without copying any registers.
    void copyJacRegToJac1Reg()
    {
    }

    float getInvJac01Optimized(hkpVelocityAccumulator const * a, hkpVelocityAccumulator const * b,
        hkp1Lin2AngJacobian * jac, float virtualMassFactor, float strength)
    {
        float diagA;
        {
            float nonDiag = jac[1].getNonDiagOptimized(*a, *b, jac[0]);
            diagA = jac[0].getUserValue();
            float diagB = jac[1].getUserValue();
            nonDiag *= strength;
            float invDet = virtualMassFactor / (diagA * diagB - nonDiag * nonDiag);
            jac[0].setUserValue(diagB * invDet);
            jac[1].setUserValue(diagA * invDet);
            return -nonDiag * invDet;
        }
    }

    void addLastPosition(hkVector4 const & position, hkVector4 const & normal, hkVector4 & sumPosition, hkVector4 & sumNormal)
    {
        sumPosition.add4(position);
        sumNormal.add4(normal);
    }
}

void hkpJacobianSingleContactSchema::initSingleContact(hkp1Lin2AngJacobian const & jac, int flags)
{
    hkpJacobianSchema::SchemaType type = hkpJacobianSchema::SchemaType(hkpJacobianSchema::SCHEMA_TYPE_SINGLE_CONTACT + flags);
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), type);
}

#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/ConstraintSolver/Jacobian/hkpJacobianPairContactSchema.h"
#define HK_GET_SCHEMA_TYPE(schema) hkpJacobianSchema::getType(reinterpret_cast<hkpJacobianSchema const *>(schema))
void hkpJacobianPairContactSchema::initPairContact(hkpJacDouble2Bil const & jac, float invJac01, int flags)
{
#line 24
    HK_ASSERT(0x6447f720, HK_GET_SCHEMA_TYPE(this) == hkpJacobianSchema::SCHEMA_TYPE_SINGLE_CONTACT || HK_GET_SCHEMA_TYPE(this) == hkpJacobianSchema::SCHEMA_TYPE_SINGLE_CONTACT_WITH_ACCESSOR_CHECK);
    m_invJac01 = invJac01;
    hkpJacobianSchema::SchemaType type = hkpJacobianSchema::SchemaType(hkpJacobianSchema::SCHEMA_TYPE_PAIR_CONTACT + flags);
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), type);
}
#undef HK_GET_SCHEMA_TYPE
#undef __FILE_HAVOK__

void hkpJacobian2dFrictionSchema::init2dFriction(hkpJacDouble2Bil const & jac, float friction, float invJac01, hkpSolverResults * results)
{
    m_invJac01 = invJac01;
    m_friction = friction;
    m_results = results;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_2D_FRICTION);
}

void hkpJacobian3dFrictionSchema::init3dFriction(hkpJacTriple2Bil1Ang const & jac, float friction, float invJac01, float radius, hkpSolverResults * results)
{
    m_invJac01 = invJac01;
    m_friction = friction;
    m_radius = radius;
    m_results = results;
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_3D_FRICTION);
}

extern "C" void hkSimpleContactConstraintDataAddALittleSurfaceViscosity(hkpSimpleContactConstraintDataInfo & data)
{
    hkpSimpleContactConstraintInfo & info = reinterpret_cast<hkpSimpleContactConstraintInfo &>(data);
    info.m_friction[0].m_internalSolverData = 0.0f;
    info.m_friction[1].m_internalSolverData = 0.0f;
    info.m_friction[2].m_internalSolverData = 0.0f;
}

float calculateRhs(hkContactPoint const * point, hkpContactPointProperties & properties, float distance, float deltaTime, int & numViolations)
{
    float linearRecovery;
    float correction;
    {
        float change;
        {
            float penetration = properties.m_internalData;
            float effectiveDistance = distance - penetration;
            float previousRhs = -properties.m_internalSolverData;
            change = previousRhs - effectiveDistance;
            linearRecovery = deltaTime * HK_CONTACT_LINEAR_ERROR_RECOVERY_VELOCITY;
            correction = hkMath::min2(penetration * -HK_CONTACT_EXPONENTIAL_ERROR_RECOVERY_VELOCITY, linearRecovery);
            penetration += correction;
            effectiveDistance -= correction;
            if (change > linearRecovery + correction * 2.0f)
            {
                penetration -= change;
                effectiveDistance += change;
            }
            properties.m_internalData = hkMath::min2(penetration, -1.192092896e-7f);
            return effectiveDistance;
        }
    }
}

#define __FILE_HAVOK__ ".\\Constraint\\Contact\\hkpSimpleContactConstraintInfo.cpp"
extern "C" void hkSimpleContactConstraintDataBuildJacobian(hkpSimpleContactConstraintAtom & atom,
    hkpConstraintQueryIn const & in, hkBool writeHeader, hkpConstraintQueryOut & out)
{
    // The local scopes preserve the original contact and friction workspaces.
    int numViolations = 0;
    hkContactPoint const * contacts = atom.getContactPoints();
    int numContacts = atom.m_numContactPoints;
    hkpContactPointPropertiesStream * contactProperties = atom.getContactPointPropertiesStream();
    int stride = atom.getContactPointPropertiesStriding();
    hkVector4 frictionDirection;

    {
        float friction;
        float invNumContacts;
        hkVector4 sumPosition;

        {
            hkpContactPointPropertiesStream * firstResult = contactProperties;
            hkpVelocityAccumulator const * bodyB;
            float sumImpulse;

            {
                hkVector4 contactNormal;
                hkpJacobianSchema * schemas;
                hkpSimpleContactConstraintInfo & info = reinterpret_cast<hkpSimpleContactConstraintInfo &>(atom.m_info);

                {
#line 163
                    HK_ASSERT2(0x790a47dd, numContacts > 0, "hkSimpleContactGroup::buildJacobian called with no active constraints");
                    hkVector4 tangent0;
                    sumPosition.setZero4();
                    contactNormal.setZero4();
                    sumImpulse = 0.0f;
                    invNumContacts = 1.0f / numContacts;
                    float sumFriction = 0.0f;
                    schemas = out.m_jacobianSchemas;
#line 173
                    HK_ASSERT(0x525f3857, in.m_bodyA->m_type >= hkpVelocityAccumulator::HK_RIGID_BODY && hkpVelocityAccumulator::HK_NO_GRAVITY_RIGID_BODY >= in.m_bodyA->m_type);
                    HK_ASSERT(0x7b8dfca8, in.m_bodyB->m_type >= hkpVelocityAccumulator::HK_RIGID_BODY && hkpVelocityAccumulator::HK_NO_GRAVITY_RIGID_BODY >= in.m_bodyB->m_type);
                    hkpVelocityAccumulator const * bodyA = in.m_bodyA;
                    bodyB = in.m_bodyB;
                    if (writeHeader)
                    {
                        hkpJacobianHeaderSchema * header = reinterpret_cast<hkpJacobianHeaderSchema *>(schemas);
                        header->initHeader(in.m_constraintInstance, in.m_accumulatorAIndex, in.m_accumulatorBIndex, firstResult->asProperties(), atom.getContactPointPropertiesStriding());
                        schemas = reinterpret_cast<hkpJacobianSchema *>(header + 1);
                    }
                    hkJacobianBuilder::initBuilder(bodyA, bodyB, in.m_invMicroStepDeltaTime);

                    // A paired constraint reuses the previous single-contact Jacobian.
                    {
                        hkBool jac0Initialized = false;
                        hkContactPoint const * cp = contacts;
                        hkpContactPointPropertiesStream * sr = contactProperties;
                        int striding = stride;
                        {
                            int previousCheck = 0;
                            int i = 0;
                            do
                            {
                                int requestAccessorCheck = ((i & 7) + 1) >> 3;
#line 206
                                HK_ASSERT(0x370d6684, requestAccessorCheck == ((i&7)==7));
                                int usePair = sr->asProperties()->m_flags & hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2;
                                hkp1Lin2AngJacobian * jac = reinterpret_cast<hkp1Lin2AngJacobian *>(schemas);
                                // Both in-place contact builders start at Jacobian zero.
                                int const jacIdx = 0;
                                hkJacobianBuilder::buildLinearBegin(bodyA, bodyB, cp->getPosition(), cp->getNormal(), in.m_virtualMassFactor, *jac);
                                sumFriction += sr->asProperties()->getFriction();
                                sumImpulse += sr->asProperties()->m_impulseApplied;
                                {
                                    float rhs = -calculateRhs(cp, *sr->asProperties(), cp->getDistance(), in.m_subStepDeltaTime, numViolations);
                                    hkJacobianBuilder::buildLinearEnd(*jac, rhs, in.m_rhsFactor);
                                }
                                hkJacobianBuilder::addLastPosition(cp->getPosition(), cp->getNormal(), sumPosition, contactNormal);
                                if (!usePair)
                                {
                                    int maxImpulse = sr->asProperties()->m_maxImpulse.m_value;
                                    hkpJacobianSingleContactSchema * jacobian = reinterpret_cast<hkpJacobianSingleContactSchema *>(schemas);
                                    hkJacobianBuilder::copyJacRegToJac1Reg();
                                    jacobian->initSingleContact(*jac, requestAccessorCheck);
                                    schemas = reinterpret_cast<hkpJacobianSchema *>(jacobian + 1);
                                    jac0Initialized = true;
                                    if (maxImpulse)
                                    {
                                        hkpContactPointPropertiesStream * sr_1 = hkAddByteOffset(sr, striding);
                                        if (!((i + 1 == numContacts) ||
                                            ((sr_1->asProperties()->m_flags & hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2) == 0) ||
                                            (sr_1->asProperties()->m_maxImpulse.m_value == 0)))
                                        {
                                            char buf[512];
                                            hkErrStream ostr(buf, sizeof(buf));
                                            ostr << "(i+1 == numContacts) || ((sr_1->asProperties()->m_flags&hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2)==0) || (sr_1->asProperties()->m_maxImpulse.m_value==0)" << "\n";
                                            ostr << "You can currently only call setMaxImpulsePerStep in a contactPointAddedCallback";
                                            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf02fef56, buf, __FILE_HAVOK__, 240))
                                            {
                                                __debugbreak();
                                            }
                                        }
                                        int flags = requestAccessorCheck + 2;
                                        jacobian->initSingleContact(*jac, flags);
                                        jac->setUserValue(hkUFloat8_intToReal[maxImpulse]);
                                    }
                                }
                                else
                                {
#line 248
                                    HK_ASSERT2(0xad678bcd, jac0Initialized, "Previous jacobian not initialized or already used by a previously built hkpJacobianPairContactSchema.");
                                    hkp1Lin2AngJacobian * currentJacobian = reinterpret_cast<hkp1Lin2AngJacobian *>(schemas);
                                    hkpJacobianPairContactSchema * jacobian = reinterpret_cast<hkpJacobianPairContactSchema *>(currentJacobian - 1);
                                    float factor = 0.99f;
                                    int const jacIdx2 = 0;
#line 254
                                    if (jacIdx2 != jacIdx)
                                    {
                                        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xad65443d, "jacIdx2 == jacIdx", __FILE_HAVOK__, 254))
                                        {
                                            __debugbreak();
                                        }
                                    }
                                    float invJac01 = hkJacobianBuilder::getInvJac01Optimized(bodyA, bodyB, jac - 1, in.m_virtualMassFactor, factor);
                                    jacobian->initPairContact(*reinterpret_cast<hkpJacDouble2Bil *>(jac - 1), invJac01, previousCheck | requestAccessorCheck);
                                    schemas = reinterpret_cast<hkpJacobianSchema *>(jacobian + 1);
                                    jac0Initialized = false;
                                }
                                sr = hkAddByteOffset(sr, striding);
                                ++cp;
                                previousCheck = requestAccessorCheck;
                            }
                            while (++i < numContacts);
                        }
                    }

                    // Build the friction basis from the mean point and total normal impulse.
                    friction = sumImpulse * sumFriction * invNumContacts;
                    if (friction > 0.0f)
                    {
                        hkpSolverResults * frictionResults;
                        hkpJacobian2dFrictionSchema * frictionSchema;
                        float invJac01;
                        {
                            hkpJacTriple2Bil1Ang * jac;
                            {
                                float invNumContactsSquared = invNumContacts * invNumContacts;
                                float lengthSquared = contactNormal.lengthSquared3();
                                if (lengthSquared * invNumContactsSquared > 0.9999f)
                                {
                                    contactNormal = contacts->getNormal();
                                }
                                else if (lengthSquared > 0.1f)
                                {
                                    contactNormal.normalize3();
                                }
                                else
                                {
                                    contactNormal = contacts->getNormal();
                                    lengthSquared = contactNormal.dot3(contactNormal);
                                    if (lengthSquared < 0.9f)
                                    {
                                        friction = 0.0f;
                                        contactNormal.setZero4();
                                        contactNormal(1) = 1.0f;
                                    }
                                }
                                tangent0 = hkTransform::getIdentity().getColumn(info.m_index);
                                frictionDirection.setCross(tangent0, contactNormal);
                                hkSimdReal tangentLengthSq = frictionDirection.dot3(frictionDirection);
                                if (tangentLengthSq > 0.1f)
                                {
                                    goto haveBasis;
                                }
                                {
                                    hkVector4 absNormal;
                                    absNormal.setAbs4(contactNormal);
                                    if (absNormal(0) < absNormal(1))
                                    {
                                        info.m_index = absNormal(0) < absNormal(2) ? hkUint16(0) : hkUint16(2);
                                    }
                                    else
                                    {
                                        info.m_index = absNormal(1) < absNormal(2) ? hkUint16(1) : hkUint16(2);
                                    }
                                    info.m_friction[0].m_internalSolverData = 0.0f;
                                    info.m_friction[1].m_internalSolverData = 0.0f;
                                    tangent0 = hkTransform::getIdentity().getColumn(info.m_index);
                                    frictionDirection.setCross(tangent0, contactNormal);
                                }
                            haveBasis:
                                frictionDirection.normalize3();
                                tangent0.setCross(contactNormal, frictionDirection);
                                sumPosition.mul4(hkSimdReal::create(invNumContacts));
                                frictionResults = info.m_friction;
                                jac = reinterpret_cast<hkpJacTriple2Bil1Ang *>(schemas);
                                hkJacobianBuilder::buildLinearBegin(bodyA, bodyB, sumPosition, tangent0, in.m_virtualMassFactor, jac->m_linear[0]);
                                {
                                    float rhs = info.m_friction[0].m_internalSolverData;
                                    hkJacobianBuilder::buildLinearEnd(jac->m_linear[0], rhs, in.m_tau);
                                }
                                hkJacobianBuilder::copyJacRegToJac1Reg();
                                hkJacobianBuilder::buildLinearBegin(bodyA, bodyB, sumPosition, frictionDirection, in.m_virtualMassFactor, jac->m_linear[1]);
                                {
                                    float rhs = info.m_friction[1].m_internalSolverData;
                                    hkJacobianBuilder::buildLinearEnd(jac->m_linear[1], rhs, in.m_tau);
                                }
                                frictionSchema = reinterpret_cast<hkpJacobian2dFrictionSchema *>(schemas);
                                invJac01 = hkJacobianBuilder::getInvJac01Optimized(bodyA, bodyB, jac->m_linear, in.m_virtualMassFactor, 1.0f);
                                float maxFriction = friction * in.m_tauDivDamp;
                                frictionSchema->init2dFriction(*jac, maxFriction, invJac01, frictionResults);
                                schemas = reinterpret_cast<hkpJacobianSchema *>(frictionSchema + 1);
                                if (numContacts > 1)
                                {
                                calculateRadius:
                                    if (!(info.m_flags & hkpSimpleContactConstraintInfo::RECOMPUTE_RADIUS))
                                    {
                                        float invRadius = 1.0f / info.m_radius;
                                        hkJacobianBuilder::buildAngularBegin(bodyA, bodyB, contactNormal, in.m_virtualMassFactor, jac->m_angular);
                                        hkJacobianBuilder::buildAngularEnd(jac->m_angular, info.m_friction[2].m_internalSolverData, in.m_tau);
                                        hkJacobianBuilder::mulInvJacDiag(&jac->m_angular, invRadius);
                                        hkpJacobian3dFrictionSchema * angularSchema = reinterpret_cast<hkpJacobian3dFrictionSchema *>(frictionSchema);
                                        angularSchema->init3dFriction(*jac, maxFriction, invJac01, info.m_radius, frictionResults);
                                        schemas = reinterpret_cast<hkpJacobianSchema *>(angularSchema + 1);
                                    }
                                    else
                                    {
                                        info.m_radius = 0.0f;
                                        hkContactPoint const * point = contacts;
                                        for (int i = numContacts - 1; i >= 0; --i)
                                        {
                                            hkVector4 offset;
                                            offset.setSub4(point->getPosition(), sumPosition);
                                            info.m_radius += offset.length3();
                                            ++point;
                                        }
                                        info.m_radius *= invNumContacts;
                                        if (info.m_radius < 1.0e-6f)
                                        {
                                            goto done;
                                        }
                                        info.m_flags &= ~hkpSimpleContactConstraintInfo::RECOMPUTE_RADIUS;
                                        goto calculateRadius;
                                    }
                                }
                            }
                        }
                    }
                done:
                    out.m_jacobianSchemas = schemas;
                }
            }
        }
    }
    hkJacobianBuilder::exitBuilder();
}

/* ---------- private code */

/* ---------- reverse engineering */

// float HK_CONTACT_LINEAR_ERROR_RECOVERY_VELOCITY; // "?HK_CONTACT_LINEAR_ERROR_RECOVERY_VELOCITY@@3MA"
// float HK_CONTACT_EXPONENTIAL_ERROR_RECOVERY_VELOCITY; // "?HK_CONTACT_EXPONENTIAL_ERROR_RECOVERY_VELOCITY@@3MA"

// hkSimpleContactConstraintDataBuildJacobian;
// float calculateRhs(class hkContactPoint const *, class hkpContactPointProperties &, float, float, int &);
// hkSimpleContactConstraintDataAddALittleSurfaceViscosity;
// public: void hkpJacobianSingleContactSchema::initSingleContact(class hkp1Lin2AngJacobian const &, int);
// public: void hkpJacobianPairContactSchema::initPairContact(class hkpJacDouble2Bil const &, float, int);
// public: void hkpJacobian2dFrictionSchema::init2dFriction(class hkpJacDouble2Bil const &, float, float, class hkpSolverResults *);
// public: void hkpJacobian3dFrictionSchema::init3dFriction(class hkpJacTriple2Bil1Ang const &, float, float, float, class hkpSolverResults *);
// void hkJacobianBuilder::exitBuilder(void);
// void hkJacobianBuilder::mulInvJacDiag(class hkp2AngJacobian *, float);
// void hkJacobianBuilder::copyJacRegToJac1Reg(void);
// float hkJacobianBuilder::getInvJac01Optimized(class hkpVelocityAccumulator const *, class hkpVelocityAccumulator const *, class hkp1Lin2AngJacobian *, float, float);
// void hkJacobianBuilder::addLastPosition(class hkVector4const &, class hkVector4const &, class hkVector4&, class hkVector4&);

//hkSimpleContactConstraintDataBuildJacobian
//{
//    mangled_ppc("hkSimpleContactConstraintDataBuildJacobian");
//};

//float calculateRhs(class hkContactPoint const *, class hkpContactPointProperties &, float, float, int &)
//{
//    mangled_ppc("?calculateRhs@@YAMPBVhkContactPoint@@AAVhkpContactPointProperties@@MMAAH@Z");
//};

//hkSimpleContactConstraintDataAddALittleSurfaceViscosity
//{
//    mangled_ppc("hkSimpleContactConstraintDataAddALittleSurfaceViscosity");
//};

//public: void hkpJacobianSingleContactSchema::initSingleContact(class hkp1Lin2AngJacobian const &, int)
//{
//    mangled_ppc("?initSingleContact@hkpJacobianSingleContactSchema@@QAAXABVhkp1Lin2AngJacobian@@H@Z");
//};

//public: void hkpJacobianPairContactSchema::initPairContact(class hkpJacDouble2Bil const &, float, int)
//{
//    mangled_ppc("?initPairContact@hkpJacobianPairContactSchema@@QAAXABVhkpJacDouble2Bil@@MH@Z");
//};

//public: void hkpJacobian2dFrictionSchema::init2dFriction(class hkpJacDouble2Bil const &, float, float, class hkpSolverResults *)
//{
//    mangled_ppc("?init2dFriction@hkpJacobian2dFrictionSchema@@QAAXABVhkpJacDouble2Bil@@MMPAVhkpSolverResults@@@Z");
//};

//public: void hkpJacobian3dFrictionSchema::init3dFriction(class hkpJacTriple2Bil1Ang const &, float, float, float, class hkpSolverResults *)
//{
//    mangled_ppc("?init3dFriction@hkpJacobian3dFrictionSchema@@QAAXABVhkpJacTriple2Bil1Ang@@MMMPAVhkpSolverResults@@@Z");
//};

//void hkJacobianBuilder::exitBuilder(void)
//{
//    mangled_ppc("?exitBuilder@hkJacobianBuilder@@YAXXZ");
//};

//void hkJacobianBuilder::mulInvJacDiag(class hkp2AngJacobian *, float)
//{
//    mangled_ppc("?mulInvJacDiag@hkJacobianBuilder@@YAXPAVhkp2AngJacobian@@M@Z");
//};

//void hkJacobianBuilder::copyJacRegToJac1Reg(void)
//{
//    mangled_ppc("?copyJacRegToJac1Reg@hkJacobianBuilder@@YAXXZ");
//};

//float hkJacobianBuilder::getInvJac01Optimized(class hkpVelocityAccumulator const *, class hkpVelocityAccumulator const *, class hkp1Lin2AngJacobian *, float, float)
//{
//    mangled_ppc("?getInvJac01Optimized@hkJacobianBuilder@@YAMPBVhkpVelocityAccumulator@@0PAVhkp1Lin2AngJacobian@@MM@Z");
//};

//void hkJacobianBuilder::addLastPosition(class hkVector4const &, class hkVector4const &, class hkVector4&, class hkVector4&)
//{
//    mangled_ppc("?addLastPosition@hkJacobianBuilder@@YAXABVhkVector4@@0AAV2@1@Z");
//};

