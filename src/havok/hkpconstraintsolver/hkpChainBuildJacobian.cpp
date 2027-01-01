/* ---------- headers */

#include "havok\hkpconstraintsolver\hkpChainBuildJacobian.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Constraint\\Chain\\hkpChainBuildJacobian.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkMatrix3::_setMul(hkMatrix3 const & a, hkMatrix3 const & b)
{
    hkMatrix3_setMulMat3Mat3(this, &a, &b);
}

void hkMatrix3::_sub(hkMatrix3 const & other)
{
    getColumn(0).sub4(other.getColumn(0));
    getColumn(1).sub4(other.getColumn(1));
    getColumn(2).sub4(other.getColumn(2));
}

void * hkpJacobianBallSocketChainSchema::getEnd()
{
    return hkAddByteOffset(getAccumulatorOffsetsBase(), (m_numConstraints + 1) * sizeof(hkpVelocityAccumulatorOffset));
}

void hkpJacobianBallSocketChainSchema::initBallSocketChainSchema(int numConstraints, hkpVelocityAccumulatorOffset * offsets, float tau, float damping)
{
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_BALL_SOCKET_CHAIN);
    m_numConstraints = hkUint16(numConstraints);
    m_tau = tau;
    m_damping = damping;
    int size = hkUlong(getEnd()) - hkUlong(this);
    m_size = (size + 15) & ~15;
    hkpVelocityAccumulatorOffset * dst = getAccumulatorOffsetsBase();
    int numBodies = numConstraints + 1;
    for (int i = 0; i < numBodies; ++i)
    {
        *dst++ = *offsets++;
    }
}

void buildConstraintMatrixLuDecompositionForBallAndSocketChain(
    int numConstraints, hkReal cfm, hkp1Lin2AngJacobian * jacobians, hkpVelocityAccumulatorOffset * va,
    hkpVelocityAccumulator const * accumulators, hkpConstraintChainMatrixTriple * triples, int bufferSize)
{
#line 30
    HK_ASSERT2(0xad56774d, 3 * sizeof(hkMatrix3) * numConstraints == unsigned(bufferSize), "Buffer size incorrect.");

    hkMatrix3 mtxPrevOffdiag;
    mtxPrevOffdiag.setZero();
    hkMatrix3 prevUpper;
    prevUpper.setZero();
    for (int row = 0; row < numConstraints; ++row)
    {
        int numAxes = 3;
        int jacobianIndex = row * numAxes;
        hkMatrix3 mtxDiag;
        for (int i = 0; i < 3; ++i)
        {
            for (int j = i; j < 3; ++j)
            {
                mtxDiag(j, i) = mtxDiag(i, j) = jacobians[jacobianIndex + i].getNonDiagSameObjects(
                    va[row].getAccumulator(accumulators), va[row + 1].getAccumulator(accumulators), jacobians[jacobianIndex + j]);
            }
            mtxDiag(i, i) += cfm;
        }

        hkMatrix3 mtxNextOffdiag;
        mtxNextOffdiag.setZero();
        if (row < numConstraints - 1)
        {
            for (int i = 0; i < 3; ++i)
            {
                for (int j = 0; j < 3; ++j)
                {
                    mtxNextOffdiag(i, j) = jacobians[jacobianIndex + i].getNonDiagDifferentObjects_With2ndBodyFromFirstObject(
                        va[row + 1].getAccumulator(accumulators), jacobians[jacobianIndex + numAxes + j]);
                }
            }
        }
        else
        {
            mtxNextOffdiag.getColumn(0).setZero4();
            mtxNextOffdiag.getColumn(1).setZero4();
            mtxNextOffdiag.getColumn(2).setZero4();
        }

        triples[row].m_lower._setTranspose(mtxPrevOffdiag);
        hkMatrix3 tmp;
        tmp._setMul(triples[row].m_lower, prevUpper);
        triples[row].m_diagonalInv = mtxDiag;
        triples[row].m_diagonalInv._sub(tmp);
        for (int i = 0; i < 3; ++i)
        {
            hkReal & diagonal = triples[row].m_diagonalInv(i, i);
            diagonal = hkMath::max2(diagonal, 1.1920929e-7f);
        }
        hkMatrix3_invertSymmetric(&triples[row].m_diagonalInv);
        triples[row].m_upper._setMul(triples[row].m_diagonalInv, mtxNextOffdiag);
        mtxPrevOffdiag = mtxNextOffdiag;
        prevUpper = triples[row].m_upper;
    }
}

extern "C" void hkBallSocketChainBuildJacobian(
    int numConstraints, hkReal tau, hkReal damping, hkReal cfm, hkpVelocityAccumulatorOffset * offsets,
    hkpVelocityAccumulator const * accumulators, hkp1Lin2AngJacobian * jacobiansEnd,
    hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkpJacobianBallSocketChainSchema * chainSchema = reinterpret_cast<hkpJacobianBallSocketChainSchema *>(out.m_jacobianSchemas.val());
    chainSchema->initBallSocketChainSchema(numConstraints, offsets, tau, damping);
    hkpVelocityAccumulatorOffset * va;
    hkpConstraintChainMatrixTriple * triples;
    int bufferSize;
    {
        hkp1Lin2AngJacobian * jacobianBase = hkpJacobianBallSocketChainSchema::getJacobians(out.m_jacobianSchemas.val());
        va = chainSchema->getAccumulatorOffsetsBase();
        triples = chainSchema->getMatrixBuffer();
#line 119
        HK_ASSERT2(0xad6755bd, hkUlong(jacobiansEnd) == hkUlong(triples), "Matrix buffer corruption.");

        bufferSize = 3 * sizeof(hkMatrix3) * numConstraints;
        buildConstraintMatrixLuDecompositionForBallAndSocketChain(numConstraints, cfm, jacobianBase, va, accumulators, triples, bufferSize);
    }
    void * tmpBufPtr = hkAddByteOffset(triples, bufferSize);
    hkVector4 * tempBuffer = chainSchema->getTempBuffer();
#line 126
    HK_ASSERT2(0xad6755bd, hkUlong(tmpBufPtr) == hkUlong(tempBuffer), "Temp buffer corruption.");
    tmpBufPtr = hkAddByteOffset(tmpBufPtr, (numConstraints + 1) * sizeof(hkVector4));
    HK_ASSERT2(0xad6755bd, hkUlong(tmpBufPtr) == hkUlong(chainSchema->getAccumulatorOffsetsBase()), "Accumulator offsets buffer corruption.");
    tmpBufPtr = hkAddByteOffset(tmpBufPtr, (numConstraints + 1) * sizeof(hkpVelocityAccumulatorOffset));
    HK_ASSERT2(0xad674daa, hkUlong(tmpBufPtr) == hkUlong(chainSchema->getEnd()), "Buffer end corruption.");
    tmpBufPtr = reinterpret_cast<void *>((hkUlong(tmpBufPtr) + 15) & ~15);
    out.m_jacobianSchemas = hkAddByteOffset(out.m_jacobianSchemas.val(), chainSchema->m_size);

    HK_ASSERT2(0xad56bdcc, hkUlong(tmpBufPtr) == hkUlong(out.m_jacobianSchemas.val()), "Invalid schema size.");
}

void * hkpJacobianStiffSpringChainSchema::getEnd()
{
    return getAccumulatorOffsetsBase() + 1 + m_numConstraints;
}

void hkpJacobianStiffSpringChainSchema::initStiffSpringChainSchema(int numConstraints, hkpVelocityAccumulatorOffset * offsets, float tau, float damping)
{
    hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_STIFF_SPRING_CHAIN);
    m_numConstraints = hkUint16(numConstraints);
    m_tau = tau;
    m_damping = damping;
    int size = hkUlong(getEnd()) - hkUlong(this);
    m_size = (size + 15) & ~15;
    hkpVelocityAccumulatorOffset * dst = getAccumulatorOffsetsBase();
    int numBodies = numConstraints + 1;
    for (int i = 0; i < numBodies; ++i)
    {
        *dst++ = *offsets++;
    }
}

void buildConstraintMatrixLuDecompositionForStiffSpringChain(
    int numConstraints, hkReal cfm, hkp1Lin2AngJacobian * jacobians, hkpVelocityAccumulatorOffset * va,
    hkpVelocityAccumulator const * accumulators, hkpConstraintChainTriple * triples, int bufferSize)
{
#line 143
    HK_ASSERT2(0xad56774d, 3 * sizeof(hkReal) * numConstraints == unsigned(bufferSize), "Buffer size incorrect.");

    hkReal mtxPrevOffdiag = 0.0f;
    hkReal prevUpper = 0.0f;
    for (int row = 0; row < numConstraints; ++row)
    {
        hkReal mtxDiag = jacobians[row].getDiag(va[row].getAccumulator(accumulators), va[row + 1].getAccumulator(accumulators)) + cfm;
        hkReal mtxNextOffdiag = 0.0f;
        if (row < numConstraints - 1)
        {
            mtxNextOffdiag = jacobians[row].getNonDiagDifferentObjects_With2ndBodyFromFirstObject(
                va[row + 1].getAccumulator(accumulators), jacobians[row + 1]);
        }
        triples[row].m_lower = mtxPrevOffdiag;
        triples[row].m_diagonal = mtxDiag - mtxPrevOffdiag * prevUpper;
        hkReal & diagonal = triples[row].m_diagonal;
        diagonal = hkMath::max2(diagonal, 1.1920929e-7f);
#line 170
        HK_ASSERT2(0xad56443d, row != numConstraints - 1 || mtxNextOffdiag == 0.0f, "internal error.");
        triples[row].m_upper = mtxNextOffdiag / triples[row].m_diagonal;
        mtxPrevOffdiag = mtxNextOffdiag;
        prevUpper = triples[row].m_upper;
    }
}

extern "C" void hkStiffSpringChainBuildJacobian(
    int numConstraints, hkReal tau, hkReal damping, hkReal cfm, hkpVelocityAccumulatorOffset * offsets,
    hkpVelocityAccumulator const * accumulators, hkp1Lin2AngJacobian * jacobiansEnd,
    hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkpJacobianStiffSpringChainSchema * chainSchema = reinterpret_cast<hkpJacobianStiffSpringChainSchema *>(out.m_jacobianSchemas.val());
    chainSchema->initStiffSpringChainSchema(numConstraints, offsets, tau, damping);
    hkpVelocityAccumulatorOffset * va;
    hkpConstraintChainTriple * triples;
    int bufferSize;
    {
        hkp1Lin2AngJacobian * jacobianBase = hkpJacobianStiffSpringChainSchema::getJacobians(out.m_jacobianSchemas.val());
        va = chainSchema->getAccumulatorOffsetsBase();
        triples = chainSchema->getMatrixBuffer();
#line 195
        HK_ASSERT2(0xad6755bd, hkUlong(jacobiansEnd) == hkUlong(triples), "Matrix buffer corruption.");

        bufferSize = 3 * sizeof(hkReal) * numConstraints;
        buildConstraintMatrixLuDecompositionForStiffSpringChain(numConstraints, cfm, jacobianBase, va, accumulators, triples, bufferSize);
    }
    void * tmpBufPtr = hkAddByteOffset(triples, bufferSize);
#line 201
    HK_ASSERT2(0xad6755bd, hkUlong(tmpBufPtr) == hkUlong(chainSchema->getTempBuffer()), "Temp buffer corruption.");
    tmpBufPtr = hkAddByteOffset(tmpBufPtr, (numConstraints + 1) * sizeof(hkReal));
    HK_ASSERT2(0xad678d7a, hkUlong(tmpBufPtr) == hkUlong(va), "Accumulator offsets buffer corruption.");
    tmpBufPtr = hkAddByteOffset(tmpBufPtr, (numConstraints + 1) * sizeof(hkpVelocityAccumulatorOffset));
    HK_ASSERT2(0xad678d8a, hkUlong(tmpBufPtr) == hkUlong(chainSchema->getEnd() ), "Buffer end corruption.");
    tmpBufPtr = reinterpret_cast<void *>((hkUlong(tmpBufPtr) + 15) & ~15);
    out.m_jacobianSchemas = hkAddByteOffset(out.m_jacobianSchemas.val(), chainSchema->m_size);

    HK_ASSERT2(0xad78d8d9, hkUlong(tmpBufPtr) == hkUlong(out.m_jacobianSchemas.val()), "Schema size invalid.");
}

/* ---------- private code */

/* ---------- reverse engineering */

// hkBallSocketChainBuildJacobian;
// void buildConstraintMatrixLuDecompositionForBallAndSocketChain(int, float, class hkp1Lin2AngJacobian *, class hkpVelocityAccumulatorOffset *, class hkpVelocityAccumulator const *, struct hkpConstraintChainMatrixTriple *, int);
// hkStiffSpringChainBuildJacobian;
// void buildConstraintMatrixLuDecompositionForStiffSpringChain(int, float, class hkp1Lin2AngJacobian *, class hkpVelocityAccumulatorOffset *, class hkpVelocityAccumulator const *, struct hkpConstraintChainTriple *, int);
// public: void * hkpJacobianBallSocketChainSchema::getEnd(void);
// public: void hkpJacobianBallSocketChainSchema::initBallSocketChainSchema(int, class hkpVelocityAccumulatorOffset *, float, float);
// public: void hkMatrix3::_setMul(class hkMatrix3const &, class hkMatrix3const &);
// public: void hkMatrix3::_sub(class hkMatrix3const &);
// public: void * hkpJacobianStiffSpringChainSchema::getEnd(void);
// public: void hkpJacobianStiffSpringChainSchema::initStiffSpringChainSchema(int, class hkpVelocityAccumulatorOffset *, float, float);
// class hkpVelocityAccumulatorOffset * hkAddByteOffset<class hkpVelocityAccumulatorOffset>(class hkpVelocityAccumulatorOffset *, long);
// struct hkpConstraintChainTriple * hkAddByteOffset<struct hkpConstraintChainTriple>(struct hkpConstraintChainTriple *, long);

//hkBallSocketChainBuildJacobian
//{
//    mangled_ppc("hkBallSocketChainBuildJacobian");
//};

//void buildConstraintMatrixLuDecompositionForBallAndSocketChain(int, float, class hkp1Lin2AngJacobian *, class hkpVelocityAccumulatorOffset *, class hkpVelocityAccumulator const *, struct hkpConstraintChainMatrixTriple *, int)
//{
//    mangled_ppc("?buildConstraintMatrixLuDecompositionForBallAndSocketChain@@YAXHMPAVhkp1Lin2AngJacobian@@PAVhkpVelocityAccumulatorOffset@@PBVhkpVelocityAccumulator@@PAUhkpConstraintChainMatrixTriple@@H@Z");
//};

//hkStiffSpringChainBuildJacobian
//{
//    mangled_ppc("hkStiffSpringChainBuildJacobian");
//};

//void buildConstraintMatrixLuDecompositionForStiffSpringChain(int, float, class hkp1Lin2AngJacobian *, class hkpVelocityAccumulatorOffset *, class hkpVelocityAccumulator const *, struct hkpConstraintChainTriple *, int)
//{
//    mangled_ppc("?buildConstraintMatrixLuDecompositionForStiffSpringChain@@YAXHMPAVhkp1Lin2AngJacobian@@PAVhkpVelocityAccumulatorOffset@@PBVhkpVelocityAccumulator@@PAUhkpConstraintChainTriple@@H@Z");
//};

//public: void * hkpJacobianBallSocketChainSchema::getEnd(void)
//{
//    mangled_ppc("?getEnd@hkpJacobianBallSocketChainSchema@@QAAPAXXZ");
//};

//public: void hkpJacobianBallSocketChainSchema::initBallSocketChainSchema(int, class hkpVelocityAccumulatorOffset *, float, float)
//{
//    mangled_ppc("?initBallSocketChainSchema@hkpJacobianBallSocketChainSchema@@QAAXHPAVhkpVelocityAccumulatorOffset@@MM@Z");
//};

//public: void hkMatrix3::_setMul(class hkMatrix3const &, class hkMatrix3const &)
//{
//    mangled_ppc("?_setMul@hkMatrix3@@QAAXABV1@0@Z");
//};

//public: void hkMatrix3::_sub(class hkMatrix3const &)
//{
//    mangled_ppc("?_sub@hkMatrix3@@QAAXABV1@@Z");
//};

//public: void * hkpJacobianStiffSpringChainSchema::getEnd(void)
//{
//    mangled_ppc("?getEnd@hkpJacobianStiffSpringChainSchema@@QAAPAXXZ");
//};

//public: void hkpJacobianStiffSpringChainSchema::initStiffSpringChainSchema(int, class hkpVelocityAccumulatorOffset *, float, float)
//{
//    mangled_ppc("?initStiffSpringChainSchema@hkpJacobianStiffSpringChainSchema@@QAAXHPAVhkpVelocityAccumulatorOffset@@MM@Z");
//};

//class hkpVelocityAccumulatorOffset * hkAddByteOffset<class hkpVelocityAccumulatorOffset>(class hkpVelocityAccumulatorOffset *, long)
//{
//    mangled_ppc("??$hkAddByteOffset@VhkpVelocityAccumulatorOffset@@@@YAPAVhkpVelocityAccumulatorOffset@@PAV0@J@Z");
//};

//struct hkpConstraintChainTriple * hkAddByteOffset<struct hkpConstraintChainTriple>(struct hkpConstraintChainTriple *, long)
//{
//    mangled_ppc("??$hkAddByteOffset@UhkpConstraintChainTriple@@@@YAPAUhkpConstraintChainTriple@@PAU0@J@Z");
//};

