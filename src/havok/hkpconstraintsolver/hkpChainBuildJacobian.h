#pragma once
#ifndef __HKPCHAINBUILDJACOBIAN_H__
#define __HKPCHAINBUILDJACOBIAN_H__

/* ---------- headers */

#include "havok/hkpconstraintsolver/hkpJacobianChainSchemas.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMath.h"

/* ---------- constants */

/* ---------- definitions */

typedef float hkReal;

namespace hkMath
{
    float max2(float a, float b);
}

template<typename T>
class hkPadSpu
{
public:
    T val() const;
    void operator=(T value);

private:
    T m_value;
};

class hkpJacobianSchema
{
public:
    enum SchemaType
    {
        SCHEMA_TYPE_STIFF_SPRING_CHAIN = 29,
        SCHEMA_TYPE_BALL_SOCKET_CHAIN = 30
    };

    static void setType(hkpJacobianSchema * schema, hkEnum<SchemaType, signed char> type);
};

class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
};

class hkpVelocityAccumulator;

class hkpVelocityAccumulatorOffset
{
public:
    hkpVelocityAccumulator const & getAccumulator(hkpVelocityAccumulator const * base);
    int m_offset;
};

class hkp1Lin2AngJacobian
{
public:
    float getDiag(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b) const;
    float getNonDiagSameObjects(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const & other) const;
    float getNonDiagDifferentObjects_With2ndBodyFromFirstObject(hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const & other) const;

    hkVector4 m_linear0;
    hkVector4 m_angular0;
    hkVector4 m_angular1;
};

struct hkpConstraintChainMatrixTriple
{
    hkMatrix3 m_lower;
    hkMatrix3 m_diagonalInv;
    hkMatrix3 m_upper;
};

struct hkpConstraintChainTriple
{
    hkReal m_lower;
    hkReal m_diagonal;
    hkReal m_upper;
};

/* ---------- prototypes */

class hkpConstraintQueryIn;

void buildConstraintMatrixLuDecompositionForBallAndSocketChain(
    int numConstraints, hkReal cfm, hkp1Lin2AngJacobian * jacobians, hkpVelocityAccumulatorOffset * va,
    hkpVelocityAccumulator const * accumulators, hkpConstraintChainMatrixTriple * triples, int bufferSize);

extern "C" void hkBallSocketChainBuildJacobian(
    int numConstraints, hkReal tau, hkReal damping, hkReal cfm, hkpVelocityAccumulatorOffset * offsets,
    hkpVelocityAccumulator const * accumulators, hkp1Lin2AngJacobian * jacobiansEnd,
    hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

void buildConstraintMatrixLuDecompositionForStiffSpringChain(
    int numConstraints, hkReal cfm, hkp1Lin2AngJacobian * jacobians, hkpVelocityAccumulatorOffset * va,
    hkpVelocityAccumulator const * accumulators, hkpConstraintChainTriple * triples, int bufferSize);

extern "C" void hkStiffSpringChainBuildJacobian(
    int numConstraints, hkReal tau, hkReal damping, hkReal cfm, hkpVelocityAccumulatorOffset * offsets,
    hkpVelocityAccumulator const * accumulators, hkp1Lin2AngJacobian * jacobiansEnd,
    hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCHAINBUILDJACOBIAN_H__

