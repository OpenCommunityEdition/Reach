#define HK_DISABLE_MATH_CONSTRUCTORS

/* ---------- headers */

#include "havok/hkpconstraintsolver/hkpPoweredChainSolverUtil.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpconstraintsolver/hkpVelocityAccumulator.h"
#include <string.h>

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Constraint\\Chain\\hkpPoweredChainSolverUtil.cpp"

/* ---------- globals */

extern __vector4 const hkQuadReal1111;

/* ---------- public code */

extern "C" void hkPoweredChainBuildJacobian(
    hkpPoweredChainBuildJacobianParams const & params,
    hkpConstraintQueryIn const & in,
    hkpConstraintQueryOut & out)
{
    int numLinks = params.m_numConstraints;
    hkpJacobianPoweredChainSchema * chainSchema = reinterpret_cast<hkpJacobianPoweredChainSchema *>(out.m_jacobianSchemas.val());
    chainSchema->initPoweredChainSchema(
        numLinks,
        params.m_accumulatorOffsets,
        params.m_tau,
        params.m_damping,
        params.m_motorInfos,
        params.m_solverInfo);
    chainSchema->m_cfm = params.m_cfmFactor;
    chainSchema->m_solverResults = params.m_solverInfo;

    hkp1Lin2AngJacobian * lin0 = hkpJacobianPoweredChainSchema::getLinearJacobians(out.m_jacobianSchemas.val());
    hkp2AngJacobian * angPtr = hkpJacobianPoweredChainSchema::getAngularJacobians(out.m_jacobianSchemas.val(), numLinks);
    hkpConstraintChainMatrix6Triple * triples = chainSchema->getMatrixBuffer();
#line 65
    HK_ASSERT2(0xad67bdc6, hkUlong(triples) == hkUlong(params.m_jacobiansEnd), "Jacobian buffer not properly aligned with matrix buffer.");

    int bufSize = numLinks * int(sizeof(hkpConstraintChainMatrix6Triple));
    hkpVelocityAccumulatorOffset * va = chainSchema->getAccumulatorOffsetsBase();
    hkPoweredChain_BuildConstraintMatrixAndLuDecomposition(
        params.m_numConstraints, params.m_cfm, params.m_motorInfos, lin0, angPtr, va, params.m_accumulators, triples, bufSize);

    void * tmpBufPtr = hkAddByteOffset(triples, bufSize);
    hkVector8 * tempBuffer = chainSchema->getTempBuffer();
#line 73
    HK_ASSERT2(0xad6755bd, hkUlong(tmpBufPtr) == hkUlong(tempBuffer), "Temp buffer corruption.");
    tmpBufPtr = hkAddByteOffset(tmpBufPtr, (numLinks + 1) * int(sizeof(hkVector8)));
    hkVector8 * velocityBuffer = chainSchema->getVelocityBuffer();
#line 76
    HK_ASSERT2(0xad6755bd, hkUlong(tmpBufPtr) == hkUlong(velocityBuffer), "Temp buffer corruption.");
    tmpBufPtr = hkAddByteOffset(tmpBufPtr, numLinks * int(sizeof(hkVector8)));
#line 78
    HK_ASSERT2(0xad6755bd, hkUlong(tmpBufPtr) == hkUlong(va), "Accumulators offsets buffer corruption.");
    tmpBufPtr = hkAddByteOffset(tmpBufPtr, (numLinks + 1) * int(sizeof(hkpVelocityAccumulatorOffset)));
#line 81
    HK_ASSERT2(0xad678d8a, hkUlong(tmpBufPtr) == hkUlong(chainSchema->getChildConstraintStatusBase() ), "Child constraint status buffer corruption.");
    tmpBufPtr = hkAddByteOffset(tmpBufPtr, numLinks * int(sizeof(hkp3dAngularMotorSolverInfo)));
#line 83
    HK_ASSERT2(0xad678d8a, hkUlong(tmpBufPtr) == hkUlong(chainSchema->getEnd() ), "Buffer end corruption.");

    tmpBufPtr = reinterpret_cast<void *>((hkUlong(tmpBufPtr) + 15) & ~15);
    out.m_jacobianSchemas = hkAddByteOffset(out.m_jacobianSchemas.val(), chainSchema->m_size);
#line 87
    HK_ASSERT2(0xad78d8d9, hkUlong(tmpBufPtr) == hkUlong(out.m_jacobianSchemas.val()), "Schema size invalid.");
}

extern "C" void hkPoweredChain_BuildConstraintMatrixAndLuDecomposition(
    int numConstraints,
    hkpPoweredChainCfmAndScale const & cfm,
    hkp3dAngularMotorSolverInfo * motorInfos,
    hkp1Lin2AngJacobian * linJacobians,
    hkp2AngJacobian * angJacobians,
    hkpVelocityAccumulatorOffset * accumulatorOffsets,
    hkpVelocityAccumulator const * accumulators,
    hkpConstraintChainMatrix6Triple * triples,
    int bufferSize)
{
#line 164
    HK_ASSERT2(0xad56774d, sizeof(hkpConstraintChainMatrix6Triple) * numConstraints == unsigned(bufferSize), "Buffer size incorrect.");

    hkMatrix6 * mtxPrev;
    hkMatrix6 zero;
    zero.setZero();
    mtxPrev = &zero;

    int i;
    for (i = 0; i < numConstraints; ++i)
    {
        hkPoweredChain_ComputeConstraintMatrix_DiagonalAtRow(
            i, cfm, linJacobians, angJacobians, accumulatorOffsets, accumulators, &triples[i].m_originalDiag);
        if (i < numConstraints - 1)
        {
            hkPoweredChain_ComputeConstraintMatrix_NextOffDiagonalAtRow(
                i, linJacobians, angJacobians, accumulatorOffsets, accumulators, &triples[i].m_originalUpper);
        }
        else
        {
            triples[i].m_originalUpper.setZero();
        }
    }

    for (i = 0; i < numConstraints; ++i)
    {
        hkBool hasNextRow = (0 != (numConstraints - 1 - i));
        hkp3dAngularMotorSolverInfo * motorInfo = &motorInfos[i];
        hkPoweredChain_ComputeConstraintMatrixLuDecomposition_ForOneRow(
            hasNextRow, &triples[i], motorInfo, &zero, &mtxPrev);
    }
}

extern "C" void hkPoweredChain_UpdateLuDecomposition(
    int startRow,
    int numConstraints,
    hkp3dAngularMotorSolverInfo * motorInfos,
    hkpConstraintChainMatrix6Triple * triples)
{
    int row = hkMath::max2(0, startRow - 1);
    hkMatrix6 * workMat;
    hkMatrix6 mtxUpper;

    if (row != 0)
    {
        hkBool hasNext = (0 != (numConstraints - 1 - row - 1));
        hkMatrix6 origUpper;
        mtxUpper = triples[row - 1].m_originalUpper;
        workMat = &triples[row - 1].m_upper;
    }
    else
    {
        mtxUpper.setZero();
        workMat = &mtxUpper;
    }

    for (int i = row; i < numConstraints; ++i)
    {
        hkBool hasNextRow = (0 != (numConstraints - 1 - i));
        hkp3dAngularMotorSolverInfo * motorInfo = &motorInfos[i];
        hkPoweredChain_ComputeConstraintMatrixLuDecomposition_ForOneRow(
            hasNextRow, &triples[i], motorInfo, &mtxUpper, &workMat);
    }
}

extern "C" void hkPoweredChain_ComputeConstraintMatrixLuDecomposition_ForOneRow(
    hkBool isLastRow,
    hkpConstraintChainMatrix6Triple * row,
    hkp3dAngularMotorSolverInfo * motorInfo,
    hkMatrix6 * prevUpper,
    hkMatrix6 ** prevDiagUpperPtr)
{
    hkMatrix6 mtxDiag(row->m_originalDiag);
    hkMatrix6 mtxUpper(row->m_originalUpper);

    hkPoweredChain_DisableMotorInMatrixRow_ThisConstraint(motorInfo, isLastRow, &mtxDiag, &mtxUpper);
    hkPoweredChain_DisableMotorInMatrixRow_NextConstraint(motorInfo, prevUpper);

    hkMatrix6SetTranspose(row->m_lower, *prevUpper);

    hkMatrix6 mtxTemp;
    hkMatrix6SetMul(mtxTemp, row->m_lower, **prevDiagUpperPtr);

    row->m_diagInv = mtxDiag;
    hkMatrix6Sub(row->m_diagInv, mtxTemp);

    for (int i = 0; i < 3; ++i)
    {
        float & d0 = row->m_diagInv.m_m[0][0](i, i);
        float & d1 = row->m_diagInv.m_m[1][1](i, i);
        d0 = hkMath::max2(d0, 1.1920929e-07f);
        d1 = hkMath::max2(d1, 1.1920929e-07f);
    }

    hkMatrix6 mtxWork;
    mtxWork = row->m_diagInv;
    hkMatrix6SetInvert(row->m_diagInv, mtxWork);

    hkMatrix6SetMul(row->m_upper, row->m_diagInv, mtxUpper);
    *prevUpper = row->m_originalUpper;
    *prevDiagUpperPtr = &row->m_upper;
}

extern "C" void hkPoweredChain_DisableMotorInMatrixRow_ThisConstraint(
    hkp3dAngularMotorSolverInfo * motorInfo,
    hkBool hasNextRow,
    hkMatrix6 * diag,
    hkMatrix6 * upper)
{
    hkp3dAngularMotorSolverInfo * info = motorInfo;
    if (info->m_states != 0)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (motorInfo->getState(i) != 0)
            {
                diag->m_m[1][0].getColumn(0)(i) = 0.0f;
                diag->m_m[1][0].getColumn(1)(i) = 0.0f;
                diag->m_m[1][0].getColumn(2)(i) = 0.0f;
                diag->m_m[1][1].getColumn(0)(i) = 0.0f;
                diag->m_m[1][1].getColumn(1)(i) = 0.0f;
                diag->m_m[1][1].getColumn(2)(i) = 0.0f;
                diag->m_m[1][1].getColumn(i)(i) = 1.0f;

                if (hasNextRow)
                {
                    upper->m_m[1][0].getColumn(0)(i) = 0.0f;
                    upper->m_m[1][0].getColumn(1)(i) = 0.0f;
                    upper->m_m[1][0].getColumn(2)(i) = 0.0f;
                    upper->m_m[1][1].getColumn(0)(i) = 0.0f;
                    upper->m_m[1][1].getColumn(1)(i) = 0.0f;
                    upper->m_m[1][1].getColumn(2)(i) = 0.0f;
                }
            }
        }
    }
}

extern "C" void hkPoweredChain_DisableMotorInMatrixRow_NextConstraint(
    hkp3dAngularMotorSolverInfo * motorInfo,
    hkMatrix6 * lower)
{
    hkp3dAngularMotorSolverInfo * info = motorInfo;
    if (info->m_states != 0)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (motorInfo->getState(i) != 0)
            {
                lower->m_m[0][1].getColumn(i).setZero4();
                lower->m_m[1][1].getColumn(i).setZero4();
            }
        }
    }
}

extern "C" void hkPoweredChain_CalculateVelocities(
    hkpPoweredChainSolveParams const & params,
    hkVector8 * velocityBuffer)
{
    hkp1Lin2AngJacobian * linJac = params.m_linJacobians;
    hkp2AngJacobian * ang = params.m_angJacobians;

    for (int i = 0; i < params.m_numConstraints; linJac += 3, ang += 3, ++i)
    {
        hkVector8 * curV = &velocityBuffer[i];
        hkpVelocityAccumulator & accA = params.m_accumulatorOffsets[i].getAccumulator(params.m_accumulators);
        hkpVelocityAccumulator & accB = params.m_accumulatorOffsets[i + 1].getAccumulator(params.m_accumulators);
        hkSolver::loadVelocityAccumulators(accA, accB);

        hkp3dAngularMotorSolverInfo * childInfo = &params.m_motorInfos[i];
        for (int j = 0; j < 3; ++j)
        {
            curV->m_lin(j) = hkSolver::getLinearDv0UserTau(
                linJac[j], accA, accB, *params.m_solverInfo, params.m_tau, params.m_damping);
            curV->m_ang(j) = hkSolver::getAngularDv0UserTau(
                ang[j], accA, accB, *params.m_solverInfo, childInfo->m_axes[j].m_tau, childInfo->m_axes[j].m_damping);
        }
        curV->m_lin(3) = 0.0f;
        curV->m_ang(3) = 0.0f;
        hkSolver::popVelocityAccumulators();
    }
}

extern "C" void hkPoweredChain_OverwriteVelocityWithExplicitImpulse(
    int constraintIdx,
    int axisIdx,
    hkp3dAngularMotorSolverInfo * motorInfos,
    hkVector8 * velocityBuffer)
{
    hkp3dAngularMotorSolverInfo * rowInfo = &motorInfos[constraintIdx];
    hkVector8 * vel = &velocityBuffer[constraintIdx];
    int curState = rowInfo->getState(axisIdx);
    vel->m_ang(axisIdx) = (curState == 1) ? rowInfo->m_axes[axisIdx].m_maxForce : rowInfo->m_axes[axisIdx].m_minForce;
}

extern "C" void hkPoweredChain_RestoreVelocityValue(
    int constraintIdx,
    int axisIdx,
    hkpPoweredChainSolveParams const & params,
    hkVector8 * velocityBuffer)
{
    int motorRow = constraintIdx;
    hkVector8 * rowVel = &velocityBuffer[motorRow];
    hkpVelocityAccumulator & accA = params.m_accumulatorOffsets[motorRow].getAccumulator(params.m_accumulators);
    hkpVelocityAccumulator & accB = params.m_accumulatorOffsets[motorRow + 1].getAccumulator(params.m_accumulators);
    hkSolver::loadVelocityAccumulators(accA, accB);

    hkp3dAngularMotorSolverInfo * mi = &params.m_motorInfos[motorRow];
    int ai = axisIdx;
    rowVel->m_ang(ai) = hkSolver::getAngularDv0UserTau(
        params.m_angJacobians[motorRow * 3 + ai], accA, accB, *params.m_solverInfo,
        mi->m_axes[ai].m_tau, mi->m_axes[ai].m_damping);
    hkSolver::popVelocityAccumulators();
}

extern "C" void hkPoweredChain_SolveConstraintMatrix_ComputeVectorG(
    hkpPoweredChainSolveParams const & params,
    hkVector8 * g)
{
    hkVector8 * res = g + 1;
    (res - 1)->setZero8();

    hkp1Lin2AngJacobian * lin = params.m_linJacobians;
    hkp2AngJacobian * angJac = params.m_angJacobians;

    for (int i = 0; i < params.m_numConstraints; lin += 3, angJac += 3, ++i)
    {
        hkVector8 * vecVel = &params.m_tempBuffer[i];
        hkVector8 t;
        hkMatrix6SetMulV(t, params.m_triples[i].m_lower, res[i - 1]);
        t.setSub8(*vecVel, t);
        hkMatrix6SetMulV(res[i], params.m_triples[i].m_diagInv, t);
    }
}

extern "C" void hkPoweredChain_ScanAndDisableMotors(
    hkpPoweredChainSolveParams const & params,
    int * outConstraintIdx,
    int * outAxisIdx,
    float * outVelocity,
    int numMotors)
{
    hkVector8 * g = params.m_velocityBuffer + 1;
    float lim = 0.0f;
    int bestMotor = -1;
    int axis = -1;

    hkVector8 curX;
    curX.setZero8();

    for (int i = params.m_numConstraints - 1; i >= 0; --i)
    {
        hkVector8 tmp;
        hkMatrix6SetMulV(tmp, params.m_triples[i].m_upper, curX);
        curX.setSub8(g[i], tmp);

        for (int j = 0; j < 3; ++j)
        {
            if (params.m_motorInfos[i].getState(j) == 0)
            {
                float val = curX.m_ang(j);
                float err = hkMath::max2(
                    val - params.m_motorInfos[i].m_axes[j].m_maxForce * 1.05f,
                    -val + params.m_motorInfos[i].m_axes[j].m_minForce * 1.05f);
                if (err > lim)
                {
                    lim = err;
                    bestMotor = i;
                    axis = j;
                    *outVelocity = val;
                }
            }
        }
    }

    if (bestMotor >= 0)
    {
        float maxForce = params.m_motorInfos[bestMotor].m_axes[axis].m_maxForce;
        int curState = (*outVelocity > maxForce) ? 1 : 3;
        params.m_motorInfos[bestMotor].setState(axis, curState);
        *outConstraintIdx = bestMotor;
        *outAxisIdx = axis;
    }
}

extern "C" void hkPoweredChain_ScanAndEnableMotors(
    hkpPoweredChainSolveParams const & params,
    int * outConstraintIdx,
    int * outAxisIdx,
    float * outVelocity,
    int numMotors)
{
    hkVector8 * sumLinB = params.m_velocityBuffer + 1;
    float resBuf = 0.0f;
    int invVal = -1;
    int mCur = -1;

    hkVector8 linDiff;
    hkVector8 linTerm;
    hkVector8 ang;
    linDiff.setZero8();
    linTerm.setZero8();
    ang.setZero8();

    {
        hkVector8 linProd;
        hkMatrix6SetMulV(linProd, params.m_triples[params.m_numConstraints - 1].m_upper, ang);
        ang.setSub8(sumLinB[params.m_numConstraints - 1], linProd);
    }

    for (int valid = params.m_numConstraints - 1; valid >= 0; --valid)
    {
        int val = valid - 1;
        linDiff = linTerm;
        linTerm = ang;

        hkpConstraintChainMatrix6Triple * invMass = &params.m_triples[static_cast<short>(val)];
        hkVector8 outV;
        if (val >= 0)
        {
            hkMatrix6SetMulV(outV, invMass->m_upper, ang);
            ang.setSub8(sumLinB[val], outV);
        }
        else
        {
            ang.setZero8();
        }

        hkMatrix6 negDiff;
        if (val >= 0)
        {
            hkMatrix6SetTranspose(negDiff, invMass->m_originalUpper);
        }
        else
        {
            negDiff.setIdentity();
        }

        hkVector8 massB;
        hkVector8 bodyIdx;
        hkMatrix6SetMulV(massB, negDiff, ang);
        hkMatrix6SetMulV(bodyIdx, invMass[1].m_originalDiag, linTerm);
        massB.add8(bodyIdx);
        hkMatrix6SetMulV(bodyIdx, invMass[1].m_originalUpper, linDiff);
        massB.add8(bodyIdx);

        for (int j = 0; j < 3; ++j)
        {
            int state = params.m_motorInfos[valid].getState(j);
            if (state == 3 || state == 1)
            {
                int cur = valid;
                hkpVelocityAccumulator & vecA = params.m_accumulatorOffsets[cur].getAccumulator(params.m_accumulators);
                hkpVelocityAccumulator & rowB = params.m_accumulatorOffsets[cur + 1].getAccumulator(params.m_accumulators);
                hkSolver::loadVelocityAccumulators(vecA, rowB);

                hkp3dAngularMotorSolverInfo * curStatus = &params.m_motorInfos[cur];
                float dotVal = hkSolver::getAngularDv0UserTau(
                    params.m_angJacobians[cur * 3 + j], vecA, rowB, *params.m_solverInfo,
                    curStatus->m_axes[j].m_tau, curStatus->m_axes[j].m_damping);
                hkSolver::popVelocityAccumulators();

                float curV = massB.m_ang(j);
                if ((state == 3 && curV <= dotVal) || (state == 1 && curV >= dotVal))
                {
                    float err = hkMath::fabs(curV - dotVal);
                    if (err > resBuf)
                    {
                        resBuf = err;
                        invVal = cur;
                        mCur = j;
                    }
                }
            }
        }
    }

    if (invVal >= 0)
    {
        params.m_motorInfos[invVal].setState(mCur, 0);
        *outConstraintIdx = invVal;
        *outAxisIdx = mCur;
    }
}

extern "C" void hkPoweredChain_VerifyVelocities(
    hkpPoweredChainSolveParams const & params,
    hkVector8 * velocityBuffer)
{
    for (int i = 0; i < params.m_numConstraints; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (params.m_motorInfos[i].getState(j) == 3 || params.m_motorInfos[i].getState(j) == 1)
            {
                hkPoweredChain_RestoreVelocityValue(i, j, params, velocityBuffer);
            }
        }
    }

    hkVector8 * resBuf = params.m_velocityBuffer + 1;

    hkVector8 linDiff;
    hkVector8 linTerm;
    hkVector8 ang;
    linDiff.setZero8();
    linTerm.setZero8();
    ang.setZero8();

    {
        hkVector8 linProd;
        hkMatrix6SetMulV(linProd, params.m_triples[params.m_numConstraints - 1].m_upper, ang);
        ang.setSub8(resBuf[params.m_numConstraints - 1], linProd);
    }

    for (int valid = params.m_numConstraints - 1; valid >= 0; --valid)
    {
        int val = valid - 1;
        linDiff = linTerm;
        linTerm = ang;

        hkVector8 outV;
        if (val >= 0)
        {
            hkMatrix6SetMulV(outV, params.m_triples[val].m_upper, ang);
            ang.setSub8(resBuf[val], outV);
        }
        else
        {
            ang.setZero8();
        }

        hkMatrix6 negDiff;
        if (val >= 0)
        {
            hkMatrix6SetTranspose(negDiff, params.m_triples[val].m_originalUpper);
        }
        else
        {
            negDiff.setIdentity();
        }

        hkVector8 massB;
        hkVector8 bodyIdx;
        hkMatrix6SetMulV(massB, negDiff, ang);
        hkMatrix6SetMulV(bodyIdx, params.m_triples[val + 1].m_originalDiag, linTerm);
        massB.add8(bodyIdx);
        hkMatrix6SetMulV(bodyIdx, params.m_triples[val + 1].m_originalUpper, linDiff);
        massB.add8(bodyIdx);

        for (int j = 0; j < 3; ++j)
        {
            int state = params.m_motorInfos[valid].getState(j);
            if (state == 3 || state == 1)
            {
                int cur = valid;
                hkpVelocityAccumulator & vecA = params.m_accumulatorOffsets[cur].getAccumulator(params.m_accumulators);
                hkpVelocityAccumulator & rowB = params.m_accumulatorOffsets[cur + 1].getAccumulator(params.m_accumulators);
                hkSolver::loadVelocityAccumulators(vecA, rowB);

                hkp3dAngularMotorSolverInfo * curStatus = &params.m_motorInfos[cur];
                float dotVal = hkSolver::getAngularDv0UserTau(
                    params.m_angJacobians[cur * 3 + j], vecA, rowB, *params.m_solverInfo,
                    curStatus->m_axes[j].m_tau, curStatus->m_axes[j].m_damping);
                hkSolver::popVelocityAccumulators();

                float curV = massB.m_ang(j);
                hkBool err = false;
                err = hkMath::equal(curV, dotVal, 0.01f)
                    || (curV < dotVal && state == 1)
                    || (curV > dotVal && state == 3);
            }
        }
    }
}

extern "C" void hkPoweredChain_ComputeConstraintMatrix_NextOffDiagonalAtRow(
    int row,
    hkp1Lin2AngJacobian * linJacobians,
    hkp2AngJacobian * angJacobians,
    hkpVelocityAccumulatorOffset * accumulatorOffsets,
    hkpVelocityAccumulator const * accumulators,
    hkMatrix6 * out)
{
    int const numAxes = 3;
    int jacobianIndex = row * numAxes;

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            hkpVelocityAccumulator const & acc = accumulatorOffsets[row + 1].getAccumulator(accumulators);
            out->m_m[0][0](i, j) = linJacobians[jacobianIndex + i].getNonDiagDifferentObjects_With2ndBodyFromFirstObject(
                acc, linJacobians[jacobianIndex + 3 + j]);
            out->m_m[1][1](i, j) = angJacobians[jacobianIndex + i].getNonDiagDifferentObjects_With2ndBodyFromFirstObject(
                acc, angJacobians[jacobianIndex + 3 + j]);
            out->m_m[0][1](i, j) = linJacobians[jacobianIndex + i].as2AngJacobian_internal().getNonDiagDifferentObjects_With2ndBodyFromFirstObject(
                acc, angJacobians[jacobianIndex + 3 + j]);
            out->m_m[1][0](i, j) = angJacobians[jacobianIndex + i].getNonDiagDifferentObjects_With2ndBodyFromFirstObject(
                acc, linJacobians[jacobianIndex + 3 + j].as2AngJacobian_internal());
        }
    }
}

extern "C" void hkPoweredChain_ComputeConstraintMatrix_DiagonalAtRow(
    int row,
    hkpPoweredChainCfmAndScale const & cfm,
    hkp1Lin2AngJacobian * linJacobians,
    hkp2AngJacobian * angJacobians,
    hkpVelocityAccumulatorOffset * accumulatorOffsets,
    hkpVelocityAccumulator const * accumulators,
    hkMatrix6 * out)
{
    int const ang = 3;
    int linTerm = row * ang;

    int linDiff;
    int invVal;
    hkpVelocityAccumulator const * xOut;
    hkpVelocityAccumulator const * resBuf;
    int mPtr;
    for (linDiff = 0; linDiff < 3; ++linDiff)
    {
        for (invVal = linDiff; invVal < 3; ++invVal)
        {
            xOut = &accumulatorOffsets[row].getAccumulator(accumulators);
            resBuf = &accumulatorOffsets[row + 1].getAccumulator(accumulators);

            float & invMass = out->m_m[0][0](linDiff, invVal);
            invMass = linJacobians[linTerm + linDiff].getNonDiagSameObjects(*xOut, *resBuf, linJacobians[linTerm + invVal]);
            out->m_m[0][0](invVal, linDiff) = invMass;

            float & val = out->m_m[1][1](linDiff, invVal);
            val = angJacobians[linTerm + linDiff].getNonDiagSameObjects(*xOut, *resBuf, angJacobians[linTerm + invVal]);
            out->m_m[1][1](invVal, linDiff) = val;
        }

        out->m_m[0][0](linDiff, linDiff) *= cfm.m_linScale;
        out->m_m[1][1](linDiff, linDiff) *= cfm.m_angScale;

        out->m_m[0][0](linDiff, linDiff) += cfm.m_linCfm;
        out->m_m[1][1](linDiff, linDiff) += cfm.m_angCfm;
    }

    for (linDiff = 0; linDiff < 3; ++linDiff)
    {
        for (mPtr = 0; mPtr < 3; ++mPtr)
        {
            out->m_m[1][0](linDiff, mPtr) = angJacobians[linTerm + linDiff].getNonDiagSameObjects(
                accumulatorOffsets[row].getAccumulator(accumulators),
                accumulatorOffsets[row + 1].getAccumulator(accumulators),
                linJacobians[linTerm + mPtr].as2AngJacobian_internal());
        }
    }

    out->m_m[0][1]._setTranspose(out->m_m[1][0]);
}

/* ---------- member functions */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/ConstraintSolver/Jacobian/hkpJacobianPoweredChainSchema.h"
hkp1Lin2AngJacobian * hkpJacobianPoweredChainSchema::getLinearJacobians(hkpJacobianSchema * schema)
{
#line 51
    HK_ASSERT2(0xad7bc98e, 0 == (hkUlong(reinterpret_cast<hkpJacobianPoweredChainSchema*>(schema)+1) & 0xf), "Powered schema base block size not a multiple of 16.");
    return reinterpret_cast<hkp1Lin2AngJacobian *>(reinterpret_cast<hkpJacobianPoweredChainSchema *>(schema) + 1);
}
#undef __FILE_HAVOK__

hkp2AngJacobian * hkpJacobianPoweredChainSchema::getAngularJacobians(hkpJacobianSchema * schema, int numConstraints)
{
    return reinterpret_cast<hkp2AngJacobian *>(getLinearJacobians(schema) + numConstraints * 3);
}

hkpConstraintChainMatrix6Triple * hkpJacobianPoweredChainSchema::getMatrixBuffer()
{
    return reinterpret_cast<hkpConstraintChainMatrix6Triple *>(
        hkAddByteOffset(
            getAngularJacobians(reinterpret_cast<hkpJacobianSchema *>(this), m_numConstraints),
            m_numConstraints * 3 * int(sizeof(hkp2AngJacobian))));
}

hkVector8 * hkpJacobianPoweredChainSchema::getTempBuffer()
{
    return reinterpret_cast<hkVector8 *>(
        hkAddByteOffset(
            getMatrixBuffer(),
            m_numConstraints * int(sizeof(hkpConstraintChainMatrix6Triple))));
}

hkVector8 * hkpJacobianPoweredChainSchema::getVelocityBuffer()
{
    return getTempBuffer() + 1 + m_numConstraints;
}

hkpVelocityAccumulatorOffset * hkpJacobianPoweredChainSchema::getAccumulatorOffsetsBase()
{
    return reinterpret_cast<hkpVelocityAccumulatorOffset *>(getVelocityBuffer() + m_numConstraints);
}

hkp3dAngularMotorSolverInfo * hkpJacobianPoweredChainSchema::getChildConstraintStatusBase()
{
    return reinterpret_cast<hkp3dAngularMotorSolverInfo *>(getAccumulatorOffsetsBase() + m_numConstraints + 1);
}

void * hkpJacobianPoweredChainSchema::getEnd()
{
    return getChildConstraintStatusBase() + m_numConstraints;
}

void hkpJacobianPoweredChainSchema::initPoweredChainSchema(
    int numConstraints,
    hkpVelocityAccumulatorOffset * offsets,
    float tau,
    float damping,
    hkp3dAngularMotorSolverInfo * childInfos,
    unsigned char * solverResults)
{
    hkpJacobianSchema::setType(
        reinterpret_cast<hkpJacobianSchema *>(this),
        static_cast<hkpJacobianSchema::SchemaType>(31));
    m_numConstraints = static_cast<hkUint16>(numConstraints);
    m_tau = tau;
    m_damping = damping;
    m_solverResults = solverResults;

    int size = static_cast<int>(reinterpret_cast<char *>(getEnd()) - reinterpret_cast<char *>(this));
    m_size = (size + 15) & ~15;

    hkpVelocityAccumulatorOffset * dst = getAccumulatorOffsetsBase();
    int numBodies = numConstraints + 1;
    for (int i = 0; i < numBodies; ++i)
    {
        dst->m_offset = offsets->m_offset;
        ++dst;
        ++offsets;
    }

    hkp3dAngularMotorSolverInfo * statusDst = getChildConstraintStatusBase();
    for (int i = 0; i < numConstraints; ++i)
    {
        *statusDst = *childInfos;
        ++statusDst;
        ++childInfos;
    }
}

hkMatrix6::hkMatrix6()
{
}

void hkMatrix6::setZero()
{
    m_m[0][0].setZero();
    m_m[0][1].setZero();
    m_m[1][0].setZero();
    m_m[1][1].setZero();
}

hkpVelocityAccumulator const & hkpVelocityAccumulatorOffset::getAccumulator(hkpVelocityAccumulator const * base)
{
    return *hkAddByteOffsetConst(base, m_offset);
}

hkp2AngJacobian & hkp1Lin2AngJacobian::as2AngJacobian_internal()
{
    return *reinterpret_cast<hkp2AngJacobian *>(&m_angular0);
}

float hkp2AngJacobian::getNonDiagDifferentObjects_With2ndBodyFromFirstObject(
    hkpVelocityAccumulator const & b, hkp2AngJacobian const & other) const
{
    hkp2AngJacobian const * jac = this;
    float result;
    hkVector4 v;
    v.setMul4(jac->m_angular1, other.m_angular0);
    v.mul4(b.m_invMasses);
    result = v.horizontalAdd3();
    return result;
}

hkSimdReal hkVector4::horizontalAdd3() const
{
    hkSimdReal result;
    result.getQuad() = __vmsum3fp(*reinterpret_cast<__vector4 const *>(m_quad), hkQuadReal1111);
    return result;
}

float hkp1Lin2AngJacobian::getNonDiagDifferentObjects_With2ndBodyFromFirstObject(
    hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const & other) const
{
    hkp1Lin2AngJacobian const * jac = this;
    float sum;
    hkVector4 lin;
    lin.setMul4(jac->m_linear0, other.m_linear0);
    hkVector4 ang;
    ang.setMul4(jac->m_angular1, other.m_angular0);

    hkVector4 massB;
    massB.setBroadcast(b.m_invMasses, 3);
    hkVector4 linOut;
    linOut.setMul4(massB, lin);
    ang.mul4(b.m_invMasses);
    ang.sub4(linOut);
    sum = ang.horizontalAdd3();
    return sum;
}

float hkp2AngJacobian::getNonDiagSameObjects(
    hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp2AngJacobian const & other) const
{
    return getNonDiagOptimized(a, b, other);
}

float hkp2AngJacobian::getNonDiagOptimized(
    hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp2AngJacobian const & other) const
{
    hkp2AngJacobian const * self = this;
    float sum;
    hkVector4 tempA;
    tempA.setMul4(self->m_angular0, other.m_angular0);
    hkVector4 tmp0;
    tmp0.setMul4(self->m_angular1, other.m_angular1);
    tempA.mul4(a.m_invMasses);
    tmp0.mul4(b.m_invMasses);
    tempA.add4(tmp0);
    sum = tempA.horizontalAdd3();
    return sum;
}

float hkp1Lin2AngJacobian::getNonDiagSameObjects(
    hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const & other) const
{
    return getNonDiagOptimized(a, b, other);
}

float hkp1Lin2AngJacobian::getNonDiagOptimized(
    hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const & other) const
{
    hkp1Lin2AngJacobian const * row0 = this;
    float mCur;
    hkVector4 invVal;
    invVal.setMul4(row0->m_linear0, other.m_linear0);
    hkVector4 ang;
    ang.setMul4(row0->m_angular0, other.m_angular0);
    hkVector4 linProd;
    linProd.setMul4(row0->m_angular1, other.m_angular1);

    hkVector4 sumLinB;
    sumLinB.setBroadcast3clobberW(a.m_invMasses, 3);
    hkVector4 resBuf;
    resBuf.setBroadcast3clobberW(b.m_invMasses, 3);

    hkVector4 valid;
    valid.setMul4(sumLinB, invVal);
    hkVector4 linDiff;
    linDiff.setMul4(resBuf, invVal);

    ang.mul4(a.m_invMasses);
    linProd.mul4(b.m_invMasses);

    valid.add4(linDiff);
    ang.add4(linProd);
    ang.add4(valid);
    mCur = ang.horizontalAdd3();
    return mCur;
}

void hkMatrix6::operator=(hkMatrix6 const & other)
{
    m_m[0][0] = other.m_m[0][0];
    m_m[0][1] = other.m_m[0][1];
    m_m[1][0] = other.m_m[1][0];
    m_m[1][1] = other.m_m[1][1];
}

#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/ConstraintSolver/Solve/hkpSolverInfo.h"
int hkp3dAngularMotorSolverInfo::getState(int idx) const
{
#line 198
    HK_ASSERT2(0xad67d8d8, idx >= 0 && idx <= 2, "Idx must be in {1,2,3}.");
    return (m_states >> (idx * 2)) & 3;
}

hkpVelocityAccumulator & hkpVelocityAccumulatorOffset::getAccumulator(hkpVelocityAccumulator * base)
{
    return *hkAddByteOffset(base, m_offset);
}

namespace hkVector4Util
{
    void reserveRegisters(unsigned int mask)
    {
    }

    void releaseRegisters(unsigned int mask)
    {
    }
}

namespace hkSolver
{
    void loadVelocityAccumulators(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b)
    {
        hkVector4Util::reserveRegisters(0xffff0000);
    }

    void popVelocityAccumulators()
    {
        hkVector4Util::releaseRegisters(0xffff0000);
    }

    hkSimdReal getLinearDv0UserTau(
        hkp1Lin2AngJacobian const & jac,
        hkpVelocityAccumulator const & accA,
        hkpVelocityAccumulator const & accB,
        hkpSolverInfo const & info,
        float tau,
        float damping)
    {
        return getLinearDv0UserTauWithCustomRhs(jac, accA, accB, info, tau, damping, jac.getRHS());
    }

    hkSimdReal getLinearDv0UserTauWithCustomRhs(
        hkp1Lin2AngJacobian const & jac,
        hkpVelocityAccumulator const & accA,
        hkpVelocityAccumulator const & accB,
        hkpSolverInfo const & info,
        float tau,
        float damping,
        float rhs)
    {
        hkVector4 lowerMat;
        lowerMat.setSub4(accA.m_linearVel, accA.getSumLinearVel());
        hkVector4 xOut;
        xOut.setSub4(accA.m_angularVel, accA.getSumAngularVel());
        hkVector4 resBuf;
        resBuf.setSub4(accB.m_linearVel, accB.getSumLinearVel());
        hkVector4 mtxLower;
        hkVector4 invVal;
        invVal.setSub4(accB.m_angularVel, accB.getSumAngularVel());

        hkVector4 mat0;
        mat0.setSub4(lowerMat, resBuf);
        mtxLower.setMul4(xOut, jac.m_angular0);
        hkVector4 mCur;
        mCur.setMul4(invVal, jac.m_angular1);
        mat0.mul4(jac.m_linear0);
        mtxLower.add4(mCur);
        hkVector4 totalDamped;
        totalDamped.setAdd4(mtxLower, mat0);

        hkVector4 mTmp;
        reinterpret_cast<__vector4 &>(mTmp) = reinterpret_cast<__vector4 const &>(accA.getSumLinearVel());
        hkVector4 rowState;
        reinterpret_cast<__vector4 &>(rowState) = reinterpret_cast<__vector4 const &>(accA.getSumAngularVel());
        hkVector4 ptr1;
        reinterpret_cast<__vector4 &>(ptr1) = reinterpret_cast<__vector4 const &>(accB.getSumLinearVel());
        hkVector4 mPtr;
        reinterpret_cast<__vector4 &>(mPtr) = reinterpret_cast<__vector4 const &>(accB.getSumAngularVel());

        hkVector4 negDiff;
        negDiff.setSub4(mTmp, ptr1);
        hkVector4 tmpBuf;
        tmpBuf.setMul4(rowState, jac.m_angular0);
        hkVector4 outV;
        outV.setMul4(mPtr, jac.m_angular1);
        negDiff.mul4(jac.m_linear0);
        tmpBuf.add4(outV);
        hkVector4 curBias;
        curBias.setAdd4(tmpBuf, negDiff);

        curBias.mul4(info.m_invIntegrateVelocityFactor(0) * tau);
        totalDamped.mul4(damping);
        hkVector4 linDiff;
        linDiff.setAdd4(curBias, totalDamped);

        float invDamp = linDiff.horizontalAdd3();
        float linTerm = rhs * tau - invDamp;
        return hkSimdReal(linTerm);
    }

    hkSimdReal getAngularDv0UserTau(
        hkp2AngJacobian const & jac,
        hkpVelocityAccumulator const & accA,
        hkpVelocityAccumulator const & accB,
        hkpSolverInfo const & info,
        float tau,
        float damping)
    {
        return getAngularDv0UserTauWithCustomRhs(jac, accA, accB, info, tau, damping, jac.getAngularRhs());
    }

    hkSimdReal getAngularDv0UserTauWithCustomRhs(
        hkp2AngJacobian const & jac,
        hkpVelocityAccumulator const & accA,
        hkpVelocityAccumulator const & accB,
        hkpSolverInfo const & info,
        float tau,
        float damping,
        float rhs)
    {
        hkVector4 invMass;
        invMass.setSub4(accA.m_angularVel, accA.getSumAngularVel());
        hkVector4 sumLinB;
        sumLinB.setSub4(accB.m_angularVel, accB.getSumAngularVel());

        hkVector4 linProd;
        linProd.setMul4(invMass, jac.m_angular0);
        hkVector4 tmpBuf;
        tmpBuf.setMul4(sumLinB, jac.m_angular1);
        hkVector4 linDiff;
        linDiff.setAdd4(linProd, tmpBuf);

        hkVector4 bodyA;
        reinterpret_cast<__vector4 &>(bodyA) = reinterpret_cast<__vector4 const &>(accA.getSumAngularVel());
        hkVector4 angTermA;
        reinterpret_cast<__vector4 &>(angTermA) = reinterpret_cast<__vector4 const &>(accB.getSumAngularVel());

        hkVector4 curVel;
        curVel.setMul4(bodyA, jac.m_angular0);
        hkVector4 vecTemp;
        vecTemp.setMul4(angTermA, jac.m_angular1);
        hkVector4 mCur;
        mCur.setAdd4(curVel, vecTemp);

        mCur.mul4(info.m_invIntegrateVelocityFactor(0) * tau);
        linDiff.mul4(damping);
        hkVector4 dampScale;
        dampScale.setAdd4(mCur, linDiff);

        float invVal = dampScale.horizontalAdd3();
        float linTmp = rhs * tau - invVal;
        return hkSimdReal(linTmp);
    }
}

float const & hkp1Lin2AngJacobian::getRHS() const
{
    return m_linear0(3);
}

float hkp2AngJacobian::getAngularRhs() const
{
    return m_angular1(3);
}

void hkVector8::setZero8()
{
    m_lin.setZero4();
    m_ang.setZero4();
}

void hkVector8::setSub8(hkVector8 const & a, hkVector8 const & b)
{
    m_lin.setSub4(a.m_lin, b.m_lin);
    m_ang.setSub4(a.m_ang, b.m_ang);
}

void hkp3dAngularMotorSolverInfo::setState(int idx, int state)
{
#line 204
    HK_ASSERT2(0xad67d8d8, idx >= 0 && idx <= 2, "Idx must be in {1,2,3}.");
    int shiftedState = (state & 3) << (idx * 2);
    int mask = 3 << (idx * 2);
    m_states &= hkUint8(~mask);
    m_states |= hkUint8(shiftedState);
}
#undef __FILE_HAVOK__

void hkVector8::add8(hkVector8 const & other)
{
    m_lin.add4(other.m_lin);
    m_ang.add4(other.m_ang);
}

void hkMatrix6::setIdentity()
{
    m_m[0][0].setIdentity();
    m_m[0][1].setZero();
    m_m[1][0].setZero();
    m_m[1][1].setIdentity();
}

hkVector8 & hkVector8::operator=(hkVector8 const & other)
{
    m_lin = other.m_lin;
    m_ang = other.m_ang;
    return *this;
}
