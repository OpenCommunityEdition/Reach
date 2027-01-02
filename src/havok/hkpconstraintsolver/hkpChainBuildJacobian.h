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

#include "havok/hkbase/hkPadSpuInline.h"

class hkpJacobianSchema
{
public:
    static void verifySchemaInfoArrays();
    enum SchemaType
    {
        SCHEMA_TYPE_END = 0,
        SCHEMA_TYPE_HEADER = 1,
        SCHEMA_TYPE_GOTO = 2,
        SCHEMA_TYPE_SHIFT_SOLVER_RESULTS = 3,
        SCHEMA_TYPE_1D_LINEAR_BILATERAL = 5,
        SCHEMA_TYPE_1D_LINEAR_BILATERAL_WITH_IMPULSE_LIMIT = 6,
        SCHEMA_TYPE_1D_LINEAR_BILATERAL_USER_TAU = 7,
        SCHEMA_TYPE_1D_LINEAR_LIMITS = 8,
        SCHEMA_TYPE_1D_LINEAR_FRICTION = 9,
        SCHEMA_TYPE_1D_LINEAR_MOTOR = 10,
        SCHEMA_TYPE_1D_PULLEY = 11,
        SCHEMA_TYPE_1D_ANGULAR = 12,
        SCHEMA_TYPE_1D_ANGULAR_LIMITS = 13,
        SCHEMA_TYPE_1D_ANGULAR_FRICTION = 14,
        SCHEMA_TYPE_1D_ANGULAR_MOTOR = 15,
        SCHEMA_TYPE_SINGLE_CONTACT = 16,
        SCHEMA_TYPE_SINGLE_CONTACT_WITH_ACCESSOR_CHECK = 17,
        SCHEMA_TYPE_SINGLE_CONTACT_WITH_ACCESSOR = 17,
        SCHEMA_TYPE_SINGLE_CONTACT_WITH_LIMIT = 18,
        SCHEMA_TYPE_SINGLE_CONTACT_WITH_LIMIT_AND_ACCESSOR = 19,
        SCHEMA_TYPE_PAIR_CONTACT = 20,
        SCHEMA_TYPE_PAIR_CONTACT_WITH_ACCESSOR = 21,
        SCHEMA_TYPE_2D_FRICTION = 22,
        SCHEMA_TYPE_3D_FRICTION = 23,
        SCHEMA_TYPE_2D_ROLLING_FRICTION = 24,
        SCHEMA_TYPE_SET_MASS = 25,
        SCHEMA_TYPE_ADD_VELOCITY = 26,
        SCHEMA_TYPE_SET_CENTER_OF_MASS = 27,
        SCHEMA_TYPE_STIFF_SPRING_CHAIN = 29,
        SCHEMA_TYPE_BALL_SOCKET_CHAIN = 30
    };

    static hkEnum<SchemaType, signed char> getType(hkpJacobianSchema const * schema);
    static int getSize(hkpJacobianSchema const * schema);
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
    hkpVelocityAccumulatorOffset() {}
    hkpVelocityAccumulatorOffset(hkpVelocityAccumulator const * base, hkpVelocityAccumulator const * accumulator)
        : m_offset(hkGetByteOffset(base, accumulator)) {}

    hkpVelocityAccumulator const & getAccumulator(hkpVelocityAccumulator const * base);
    hkpVelocityAccumulator & getAccumulator(hkpVelocityAccumulator * base);
    int m_offset;
};

class hkp1Lin2AngJacobian
{
public:
    float getDiag(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b) const;
    float getNonDiagSameObjects(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const & other) const;
    float getNonDiagDifferentObjects_With2ndBodyFromFirstObject(hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const & other) const;

    float getNonDiagOptimized(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const & other) const;
    float getUserValue() const;
    float getInvJacDiag() const;
    void setInvJacDiag(float value);
    float getNonDiagDifferentObjects(hkpVelocityAccumulator const & a, hkp1Lin2AngJacobian const & other) const;
    void setUserValue(float value);
    float & getRHS();
    float const & getRHS() const;
    class hkp2AngJacobian & as2AngJacobian_internal();
    void setRHS(float value);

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

