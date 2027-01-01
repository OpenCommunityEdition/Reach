#pragma once
#ifndef __HKPSIMPLECOLLISIONRESPONSE_H__
#define __HKPSIMPLECOLLISIONRESPONSE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkContactPoint;
struct hkpSimpleConstraintUtilCollideParams;
class hkpMotion;
class hkpRigidBody;
class hkpVelocityAccumulator;
class hkpDynamicsContactMgr;
class hkpSimpleContactConstraintData;

class hkpSimpleCollisionResponse
{
public:
    struct SolveSingleOutput
    {
        float m_impulse;
        float m_velocityA;
        float m_velocityB;
    };

    struct SolveSingleOutput2
    {
        float m_impulse;
    };

    static void solveSingleContact(hkContactPoint const & point, float time, hkpSimpleConstraintUtilCollideParams & params,
                                   hkpMotion * motionA, hkpMotion * motionB, hkpDynamicsContactMgr * manager, SolveSingleOutput & output);
    static void solveSingleContact2(hkpSimpleContactConstraintData * data, hkContactPoint const & point,
                                    hkpSimpleConstraintUtilCollideParams & params, hkpRigidBody * bodyA, hkpRigidBody * bodyB,
                                    hkpVelocityAccumulator * accA, hkpVelocityAccumulator * accB, SolveSingleOutput2 & output);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMPLECOLLISIONRESPONSE_H__

