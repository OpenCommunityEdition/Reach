#pragma once
#ifndef __HKPPOWEREDCHAINSOLVERUTIL_H__
#define __HKPPOWEREDCHAINSOLVERUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMatrix6.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkpconstraintsolver/hkpChainBuildJacobian.h"
#include "havok/hkpconstraintsolver/hkpJacobianChainSchemas.h"
#include "havok/hkpconstraintsolver/hkpSolver.h"
#include "havok/hkpconstraintsolver/hkpSolverInfo.h"

/* ---------- constants */

/* ---------- definitions */

struct hkp3dAngularMotorSolverInfo
{
    struct AxisInfo
    {
        float m_maxForce;
        float m_minForce;
        float m_invJacDiag;
        float m_tau;
        float m_damping;
    };

    int getState(int idx) const;
    void setState(int idx, int state);

    hkUint8 m_states;
    AxisInfo m_axes[3];
};

struct hkpConstraintChainMatrix6Triple
{
    hkMatrix6 m_lower;
    hkMatrix6 m_diagInv;
    hkMatrix6 m_upper;
    hkMatrix6 m_originalDiag;
    hkMatrix6 m_originalUpper;
};

struct hkpPoweredChainCfmAndScale
{
    float m_linCfm;
    float m_linScale;
    float m_angCfm;
    float m_angScale;
};

struct hkpPoweredChainBuildJacobianParams
{
    int m_numConstraints;
    float m_tau;
    float m_damping;
    hkpPoweredChainCfmAndScale m_cfm;
    hkpVelocityAccumulatorOffset * m_accumulatorOffsets;
    hkpVelocityAccumulator const * m_accumulators;
    hkp3dAngularMotorSolverInfo * m_motorInfos;
    float m_cfmFactor;
    unsigned char * m_solverInfo;
    void * m_jacobiansEnd;
};

struct hkpPoweredChainSolveParams
{
    hkpSolverInfo const * m_solverInfo;
    hkPadSpu<int> m_numConstraints;
    hkPadSpu<float> m_tau;
    hkPadSpu<float> m_damping;
    hkPadSpu<hkp1Lin2AngJacobian *> m_linJacobians;
    hkPadSpu<hkp2AngJacobian *> m_angJacobians;
    hkPadSpu<hkpVelocityAccumulatorOffset *> m_accumulatorOffsets;
    hkPadSpu<hkpVelocityAccumulator *> m_accumulators;
    hkPadSpu<hkpConstraintChainMatrix6Triple *> m_triples;
    hkPadSpu<hkp3dAngularMotorSolverInfo *> m_motorInfos;
    hkPadSpu<hkVector8 *> m_velocityBuffer;
    hkPadSpu<hkVector8 *> m_tempBuffer;
};

/* ---------- prototypes */

extern "C" void hkPoweredChainBuildJacobian(
    hkpPoweredChainBuildJacobianParams const & params,
    hkpConstraintQueryIn const & in,
    hkpConstraintQueryOut & out);

extern "C" void hkPoweredChain_BuildConstraintMatrixAndLuDecomposition(
    int numConstraints,
    hkpPoweredChainCfmAndScale const & cfm,
    hkp3dAngularMotorSolverInfo * motorInfos,
    hkp1Lin2AngJacobian * linJacobians,
    hkp2AngJacobian * angJacobians,
    hkpVelocityAccumulatorOffset * accumulatorOffsets,
    hkpVelocityAccumulator const * accumulators,
    hkpConstraintChainMatrix6Triple * triples,
    int bufferSize);

extern "C" void hkPoweredChain_UpdateLuDecomposition(
    int startRow,
    int numConstraints,
    hkp3dAngularMotorSolverInfo * motorInfos,
    hkpConstraintChainMatrix6Triple * triples);

extern "C" void hkPoweredChain_ComputeConstraintMatrixLuDecomposition_ForOneRow(
    hkBool isLastRow,
    hkpConstraintChainMatrix6Triple * row,
    hkp3dAngularMotorSolverInfo * motorInfo,
    hkMatrix6 * prevUpper,
    hkMatrix6 ** prevDiagUpperPtr);

extern "C" void hkPoweredChain_DisableMotorInMatrixRow_ThisConstraint(
    hkp3dAngularMotorSolverInfo * motorInfo,
    hkBool hasNextRow,
    hkMatrix6 * diag,
    hkMatrix6 * upper);

extern "C" void hkPoweredChain_DisableMotorInMatrixRow_NextConstraint(
    hkp3dAngularMotorSolverInfo * motorInfo,
    hkMatrix6 * lower);

extern "C" void hkPoweredChain_CalculateVelocities(
    hkpPoweredChainSolveParams const & params,
    hkVector8 * velocityBuffer);

extern "C" void hkPoweredChain_OverwriteVelocityWithExplicitImpulse(
    int constraintIdx,
    int axisIdx,
    hkp3dAngularMotorSolverInfo * motorInfos,
    hkVector8 * velocityBuffer);

extern "C" void hkPoweredChain_RestoreVelocityValue(
    int constraintIdx,
    int axisIdx,
    hkpPoweredChainSolveParams const & params,
    hkVector8 * velocityBuffer);

extern "C" void hkPoweredChain_SolveConstraintMatrix_ComputeVectorG(
    hkpPoweredChainSolveParams const & params,
    hkVector8 * g);

extern "C" void hkPoweredChain_ScanAndDisableMotors(
    hkpPoweredChainSolveParams const & params,
    int * outConstraintIdx,
    int * outAxisIdx,
    float * outVelocity,
    int numMotors);

extern "C" void hkPoweredChain_ScanAndEnableMotors(
    hkpPoweredChainSolveParams const & params,
    int * outConstraintIdx,
    int * outAxisIdx,
    float * outVelocity,
    int numMotors);

extern "C" void hkPoweredChain_VerifyVelocities(
    hkpPoweredChainSolveParams const & params,
    hkVector8 * velocityBuffer);

extern "C" void hkPoweredChain_ComputeConstraintMatrix_NextOffDiagonalAtRow(
    int row,
    hkp1Lin2AngJacobian * linJacobians,
    hkp2AngJacobian * angJacobians,
    hkpVelocityAccumulatorOffset * accumulatorOffsets,
    hkpVelocityAccumulator const * accumulators,
    hkMatrix6 * out);

extern "C" void hkPoweredChain_ComputeConstraintMatrix_DiagonalAtRow(
    int row,
    hkpPoweredChainCfmAndScale const & cfm,
    hkp1Lin2AngJacobian * linJacobians,
    hkp2AngJacobian * angJacobians,
    hkpVelocityAccumulatorOffset * accumulatorOffsets,
    hkpVelocityAccumulator const * accumulators,
    hkMatrix6 * out);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPOWEREDCHAINSOLVERUTIL_H__


