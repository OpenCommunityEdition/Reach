#pragma once
#ifndef __HKPBUILDJACOBIANFROMATOMSINTERNAL_H__
#define __HKPBUILDJACOBIANFROMATOMSINTERNAL_H__

#ifdef HK_BUILD_JACOBIAN_FROM_ATOMS_INTERNAL

#include "havok/hkpconstraintsolver/hkpMotorBuildJacobian.h"

class hkpJacobianShiftSolverResultsPointerSchema
{
public:
    void initShiftSolverResultsPointer(unsigned char numSolverResults);

    unsigned int m_type;
    unsigned char m_numSolverResults;
};

class hkpJacobian1dAngularLimitsSchema
{
public:
    void init1dAngularLimits(hkp2AngJacobian const & jac, float minRhs, float maxRhs, float tauFactor);

    hkp2AngJacobian m_jacobian;
    float m_minRhs;
    float m_maxRhs;
    float m_tauFactor;
};

class hkpJacobian1dAngularMotorSchema
{
public:
    hkp1dMotorSolverInfo & init1dAngularMotor(hkp2AngJacobian const & jac);

    hkp2AngJacobian m_jacobian;
    hkp1dMotorSolverInfo m_motorInfo;
};

class hkp2Lin2AngJacobian
{
public:
    void setRHS(float value);
    void setInvJacDiag(float value);
    float getDiag(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, float leverageOnBodyB) const;

    hkVector4 m_linear0;
    hkVector4 m_linear1;
    hkVector4 m_angular0;
    hkVector4 m_angular1;
};

class hkpJacobian1dPulleySchema
{
public:
    void init1dPulleySchema(hkp2Lin2AngJacobian const & jac);

    hkp2Lin2AngJacobian m_jacobian;
};

struct hkpPulleyConstraintInfo
{
    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkVector4 m_fixedPivotA;
    hkVector4 m_fixedPivotB;
    hkPadSpu<float> m_ropeLength;
    hkPadSpu<float> m_leverageOnBodyB;
};

namespace hkJacobianBuilder
{
    struct build2LinearAndRhsInfo
    {
        hkpVelocityAccumulator const * m_accA;
        hkpVelocityAccumulator const * m_accB;
        hkVector4 m_pivotA;
        hkVector4 m_pivotB;
        hkVector4 m_directionA;
        hkVector4 m_directionB;
        hkVector4 m_fixedPivotA;
        hkVector4 m_fixedPivotB;
        float m_ropeLength;
        float m_leverageOnBodyB;
        float m_rhsFactor;
        float m_virtualMassFactor;
    };

    void build2LinearAndRhs(build2LinearAndRhsInfo const & info, hkp2Lin2AngJacobian & jac);
    void buildLinearEnd(hkp1Lin2AngJacobian & jac, float rhs, float rhsFactor);
}

namespace hkVector4Util
{
    void reserveRegisters(unsigned int regs);
    void releaseRegisters(unsigned int regs);
}

template<typename T>
inline T hkAddByteOffsetCpuPtr(T ptr, long offset)
{
    return reinterpret_cast<T>(reinterpret_cast<char *>(ptr) + offset);
}

void hkInternalConstraintUtils_inlineCalcRelativeAngle(
    hkVector4 const & twistAxisAinWorld,
    hkVector4 const & twistAxisBinWorld,
    hkVector4 const & planeAxisAinWorld,
    hkVector4 const & planeAxisBinWorld,
    hkVector4 & axisOut,
    hkPadSpu<float> & angleOut,
    hkPadSpu<float> & tauMaxOut);

extern "C" float hkMath_atan2fApproximation(float y, float x);

struct hkpSimpleContactConstraintDataInfo;
struct hkpSimpleContactConstraintAtom;
extern "C" void hkSimpleContactConstraintDataAddALittleSurfaceViscosity(hkpSimpleContactConstraintDataInfo * info);
extern "C" void hkSimpleContactConstraintDataBuildJacobian(
    hkpSimpleContactConstraintAtom const * atom,
    hkpConstraintQueryIn const & in,
    hkBool hasSurfaceVelocity,
    hkpConstraintQueryOut & out);

extern "C" void hkSolverBuildJacobianFromAtomsNotContact(
    hkpConstraintAtom const * atoms,
    int sizeOfAllAtoms,
    hkpConstraintQueryIn const & in,
    hkpConstraintQueryOut & out);

#endif // HK_BUILD_JACOBIAN_FROM_ATOMS_INTERNAL

#endif // __HKPBUILDJACOBIANFROMATOMSINTERNAL_H__
