/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpdynamics\hkpSimpleCollisionResponse.h"

#include "havok/hkbase/hkTraceStream.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkpdynamics/hkpDynamicsContactMgr.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpconstraintsolver/hkpSimpleConstraintUtil.h"
#include "havok/hkpconstraintsolver/hkpVelocityAccumulator.h"

#define __FILE_HAVOK__ ".\\Constraint\\Response\\hkpSimpleCollisionResponse.cpp"
#define HK_TRACE_ENABLED 0

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkVector4Util::buildOrthonormal(hkVector4 const & normal, hkMatrix3 & basis)
{
    basis.getColumn(0) = normal;
    calculatePerpendicularVector(normal, basis.getColumn(1));
    basis.getColumn(1).normalize3();
    basis.getColumn(2).setCross(normal, basis.getColumn(1));
}

void hkpSimpleCollisionResponse::solveSingleContact(hkContactPoint const & point, float time, hkpSimpleConstraintUtilCollideParams & params,
                                                   hkpMotion * motionA, hkpMotion * motionB, hkpDynamicsContactMgr * manager, SolveSingleOutput & output)
{
    hkpSimpleConstraintInfoInitInput inA;
    inA.m_inertiaAndMassInv = motionA->m_inertiaAndMassInv;
    {
        hkVector4 centerA;
        hkSweptTransformUtil::calcCenterOfMassAt(motionA->m_motionState, time, centerA);
        inA.m_massRelativePos.setSub4(point.getPosition(), centerA);
    }
    motionA->getInertiaInvWorld(inA.m_inertiaInv);
    inA.m_transform = &motionA->getTransform();

    hkpSimpleConstraintInfoInitInput inB;
    inB.m_inertiaAndMassInv = motionB->m_inertiaAndMassInv;
    {
        hkVector4 centerB;
        hkSweptTransformUtil::calcCenterOfMassAt(motionB->m_motionState, time, centerB);
        inB.m_massRelativePos.setSub4(point.getPosition(), centerB);
    }
    motionB->getInertiaInvWorld(inB.m_inertiaInv);
    inB.m_transform = &motionB->getTransform();

    hkpBodyVelocity velA, velB;
    velA.m_linear = motionA->getLinearVelocity();
    velA.m_angular = motionA->getAngularVelocity();
    velB.m_linear = motionB->getLinearVelocity();
    velB.m_angular = motionB->getAngularVelocity();
    hkpBodyVelocity oldVelA, vel;
    hkSweptTransformUtil::getVelocity(motionA->m_motionState, oldVelA.m_linear, oldVelA.m_angular);
    hkSweptTransformUtil::getVelocity(motionB->m_motionState, vel.m_linear, vel.m_angular);

    hkpSimpleConstraintInfo info;
    hkRotation basis;
    hkVector4Util::buildOrthonormal(point.getNormal(), basis);
    manager->toiCollisionResponseBeginCallback(point, inA, velA, inB, velB);
    hkSimpleConstraintUtil_InitInfo(inA, inB, basis, info);
    output.m_impulse = hkSimpleConstraintUtil_Collide(info, params, velA, velB);
    manager->toiCollisionResponseEndCallback(point, output.m_impulse, inA, velA, inB, velB);

    if (HK_TRACE_ENABLED)
    {
        hkVector4 velocity;
        hkSimpleConstraintUtil_getPointVelocity(info, velA, velB, velocity);
        if (HK_TRACE_ENABLED)
            hkTraceStream::getInstance().dontPrintf("Post", "#         Post v:%2.4f  i:%4.4f\n", velocity(0), output.m_impulse);
    }

    {
        hkVector4 pointVelA, pointVelB, velocity;
        hkSimpleConstraintUtil_getPointVelocity(info, oldVelA, velB, pointVelA);
        hkSimpleConstraintUtil_getPointVelocity(info, velA, vel, pointVelB);
        hkSimpleConstraintUtil_getPointVelocity(info, velA, velB, velocity);
        if (velocity(0) < -1.1920929e-7f && !params.m_contactImpulseLimitBreached)
        {
#line 96
            HK_WARN(0xad45d441, "Internal warning. SCR generated invalid velocities");
        }
        output.m_velocityA = pointVelA(0);
        output.m_velocityB = pointVelB(0);
    }

    if (motionA->m_type != hkpMotion::MOTION_FIXED)
    {
        motionA->setLinearVelocity(velA.m_linear);
        motionA->setAngularVelocity(velA.m_angular);
    }
    if (motionB->m_type != hkpMotion::MOTION_FIXED)
    {
        motionB->setLinearVelocity(velB.m_linear);
        motionB->setAngularVelocity(velB.m_angular);
    }
}

void hkpSimpleCollisionResponse::solveSingleContact2(hkpSimpleContactConstraintData * data, hkContactPoint const & point,
                                                    hkpSimpleConstraintUtilCollideParams & params, hkpRigidBody * bodyA, hkpRigidBody * bodyB,
                                                    hkpVelocityAccumulator * accA, hkpVelocityAccumulator * accB, SolveSingleOutput2 & output)
{
    hkpSimpleConstraintInfoInitInput in[2];
    hkpBodyVelocity bodyVel[2];
    {
        hkpVelocityAccumulator * accumulator = accA;
        hkpRigidBody * rigidBody = bodyA;
        for (int i = 0; i < 2; ++i)
        {
            hkpSimpleConstraintInfoInitInput & input = in[i];
            hkpBodyVelocity & velocity = bodyVel[i];
            input.m_inertiaAndMassInv = accumulator->m_invMasses;
            {
                hkVector4 const & center = accumulator->getCenterOfMassInWorld();
                input.m_massRelativePos.setSub4(point.getPosition(), center);
                hkVector4 const & invMasses = accumulator->m_invMasses;
                velocity.m_linear = accumulator->m_linearVel;
                {
                    hkRotation rotation = accumulator->getCoreFromWorldMatrix();
                    velocity.m_angular._setRotatedInverseDir(rotation, accumulator->m_angularVel);
                    rotation.transpose();
                    {
                        hkMatrix3 scaled;
                        hkVector4 invInertiaX, invInertiaY, z;
                        invInertiaX.setBroadcast3clobberW(invMasses, 0);
                        invInertiaY.setBroadcast3clobberW(invMasses, 1);
                        z.setBroadcast3clobberW(invMasses, 2);
                        scaled.getColumn(0).setMul4(invInertiaX, rotation.getColumn(0));
                        scaled.getColumn(1).setMul4(invInertiaY, rotation.getColumn(1));
                        scaled.getColumn(2).setMul4(z, rotation.getColumn(2));
                        input.m_inertiaInv.setMul(scaled, accumulator->getCoreFromWorldMatrix());
                    }
                }
            }
            input.m_transform = &rigidBody->getTransform();
            accumulator = accB;
            rigidBody = bodyB;
        }
    }

    hkpSimpleConstraintInfo info;
    hkRotation basis;
    hkVector4Util::buildOrthonormal(point.getNormal(), basis);
    data->collisionResponseBeginCallback(point, in[0], bodyVel[0], in[1], bodyVel[1]);
    hkSimpleConstraintUtil_InitInfo(in[0], in[1], basis, info);
    output.m_impulse = hkSimpleConstraintUtil_Collide(info, params, bodyVel[0], bodyVel[1]);
    data->collisionResponseEndCallback(point, output.m_impulse, in[0], bodyVel[0], in[1], bodyVel[1]);

    accA->m_linearVel = bodyVel[0].m_linear;
    if (bodyA->getRigidMotion()->m_type != hkpMotion::MOTION_FIXED)
    {
        bodyA->getRigidMotion()->m_linearVelocity = bodyVel[0].m_linear;
        bodyA->getRigidMotion()->m_angularVelocity = bodyVel[0].m_angular;
    }
    accB->m_linearVel = bodyVel[1].m_linear;
    if (bodyB->getRigidMotion()->m_type != hkpMotion::MOTION_FIXED)
    {
        bodyB->getRigidMotion()->m_linearVelocity = bodyVel[1].m_linear;
        bodyB->getRigidMotion()->m_angularVelocity = bodyVel[1].m_angular;
    }
    {
        hkpVelocityAccumulator * accumulator = accA;
        for (int i = 0; i < 2; accumulator = accB, ++i)
        {
            hkpBodyVelocity const & velocity = bodyVel[i];
            accumulator->m_angularVel._setRotatedDir(accumulator->getCoreFromWorldMatrix(), velocity.m_angular);
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkpSimpleCollisionResponse::solveSingleContact(class hkContactPoint const &, float, struct hkpSimpleConstraintUtilCollideParams &, class hkpMotion *, class hkpMotion *, class hkpDynamicsContactMgr *, struct hkpSimpleCollisionResponse::SolveSingleOutput &);
// public: static void hkpSimpleCollisionResponse::solveSingleContact2(class hkpSimpleContactConstraintData *, class hkContactPoint const &, struct hkpSimpleConstraintUtilCollideParams &, class hkpRigidBody *, class hkpRigidBody *, class hkpVelocityAccumulator *, class hkpVelocityAccumulator *, struct hkpSimpleCollisionResponse::SolveSingleOutput2&);
// void hkVector4Util::buildOrthonormal(class hkVector4const &, class hkMatrix3&);
// public: hkpSimpleConstraintInfoInitInput::hkpSimpleConstraintInfoInitInput(void);
// public: hkpSimpleConstraintInfo::hkpSimpleConstraintInfo(void);
// public: hkpSimpleConstraintInfo::BodyInfo::BodyInfo(void);

//public: static void hkpSimpleCollisionResponse::solveSingleContact(class hkContactPoint const &, float, struct hkpSimpleConstraintUtilCollideParams &, class hkpMotion *, class hkpMotion *, class hkpDynamicsContactMgr *, struct hkpSimpleCollisionResponse::SolveSingleOutput &)
//{
//    mangled_ppc("?solveSingleContact@hkpSimpleCollisionResponse@@SAXABVhkContactPoint@@MAAUhkpSimpleConstraintUtilCollideParams@@PAVhkpMotion@@2PAVhkpDynamicsContactMgr@@AAUSolveSingleOutput@1@@Z");
//};

//public: static void hkpSimpleCollisionResponse::solveSingleContact2(class hkpSimpleContactConstraintData *, class hkContactPoint const &, struct hkpSimpleConstraintUtilCollideParams &, class hkpRigidBody *, class hkpRigidBody *, class hkpVelocityAccumulator *, class hkpVelocityAccumulator *, struct hkpSimpleCollisionResponse::SolveSingleOutput2&)
//{
//    mangled_ppc("?solveSingleContact2@hkpSimpleCollisionResponse@@SAXPAVhkpSimpleContactConstraintData@@ABVhkContactPoint@@AAUhkpSimpleConstraintUtilCollideParams@@PAVhkpRigidBody@@3PAVhkpVelocityAccumulator@@4AAUSolveSingleOutput2@1@@Z");
//};

//void hkVector4Util::buildOrthonormal(class hkVector4const &, class hkMatrix3&)
//{
//    mangled_ppc("?buildOrthonormal@hkVector4Util@@YAXABVhkVector4@@AAVhkMatrix3@@@Z");
//};

//public: hkpSimpleConstraintInfoInitInput::hkpSimpleConstraintInfoInitInput(void)
//{
//    mangled_ppc("??0hkpSimpleConstraintInfoInitInput@@QAA@XZ");
//};

//public: hkpSimpleConstraintInfo::hkpSimpleConstraintInfo(void)
//{
//    mangled_ppc("??0hkpSimpleConstraintInfo@@QAA@XZ");
//};

//public: hkpSimpleConstraintInfo::BodyInfo::BodyInfo(void)
//{
//    mangled_ppc("??0BodyInfo@hkpSimpleConstraintInfo@@QAA@XZ");
//};

