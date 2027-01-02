#pragma once
#ifndef __HKPSIMPLECONTACTCONSTRAINTINFO_H__
#define __HKPSIMPLECONTACTCONSTRAINTINFO_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkError.h"

struct hkpSimpleContactConstraintDataInfo
{
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpSimpleContactConstraintDataInfo))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpSimpleContactConstraintDataInfo)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Contact/hkpSimpleContactConstraintInfo.h", 27))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    hkpSimpleContactConstraintDataInfo();
    explicit hkpSimpleContactConstraintDataInfo(hkFinishLoadedObjectFlag flag)
    {
    }

    void init();

    __declspec(align(16))
    unsigned short m_flags;
    unsigned short m_index;
    unsigned int m_data[7];
};


#ifdef HK_LIBRARY_BUILD

#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"

class hkpContactPointProperties;
class hkpContactPointPropertiesStream
{
public:
    hkpContactPointProperties * asProperties();
};

// Solver view of the contact atom's 32-byte data block.
struct hkpSimpleContactConstraintInfo
{
    enum { RECOMPUTE_RADIUS = 4 };
    unsigned short m_flags;
    unsigned short m_index;
    float m_radius;
    hkpSolverResults m_friction[3];
};

class hkpJacobianHeaderSchema
{
public:
    void initHeader(hkpConstraintInstance * instance, int bodyA, int bodyB, hkpSolverResults * results, int stride);
    hkpVelocityAccumulator const * getBodyA(hkpVelocityAccumulator const * base) const;
    hkpVelocityAccumulator const * getBodyB(hkpVelocityAccumulator const * base) const;

    unsigned int m_typeAndStride;
    unsigned short m_bodyA;
    unsigned short m_bodyB;
    hkpSolverResults * m_results;
    hkpConstraintInstance * m_constraintInstance;
};

class hkpJacDouble2Bil
{
public:
    hkp1Lin2AngJacobian m_linear[2];
};

class hkpJacTriple2Bil1Ang : public hkpJacDouble2Bil
{
public:
    hkp2AngJacobian m_angular;
};

class hkpJacobianSingleContactSchema
{
public:
    void initSingleContact(hkp1Lin2AngJacobian const & jac, int flags);
    hkp1Lin2AngJacobian m_jacobian;
};

class hkpJacobianPairContactSchema
{
public:
    void initPairContact(hkpJacDouble2Bil const & jac, float invJac01, int flags);
    hkpJacDouble2Bil m_jacobian;
    float m_invJac01;
};

class hkpJacobian2dFrictionSchema
{
public:
    void init2dFriction(hkpJacDouble2Bil const & jac, float friction, float invJac01, hkpSolverResults * results);
    hkpJacDouble2Bil m_jacobian;
    float m_invJac01;
    float m_friction;
    hkpSolverResults * m_results;
};

class hkpJacobian3dFrictionSchema
{
public:
    void init3dFriction(hkpJacTriple2Bil1Ang const & jac, float friction, float invJac01, float radius, hkpSolverResults * results);
    hkpJacTriple2Bil1Ang m_jacobian;
    float m_invJac01;
    float m_friction;
    float m_radius;
    hkpSolverResults * m_results;
};

#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMPLECONTACTCONSTRAINTINFO_H__

