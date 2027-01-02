#pragma once
#ifndef __HKPJACOBIANCHAINSCHEMAS_H__
#define __HKPJACOBIANCHAINSCHEMAS_H__

/* ---------- headers */

#include "havok/hkbase/hkError.h"

/* ---------- constants */

/* ---------- definitions */

typedef unsigned long hkUlong;

class hkpVelocityAccumulatorOffset;
class hkVector4;
struct hkpConstraintChainTriple;
struct hkpConstraintChainMatrixTriple;
class hkpJacobianSchema;
class hkp1Lin2AngJacobian;
class hkp2AngJacobian;

class hkpJacobianStiffSpringChainSchema
{
public:
    void * getEnd();
    void initStiffSpringChainSchema(int numConstraints, hkpVelocityAccumulatorOffset * offsets, float tau, float damping);
    hkpVelocityAccumulatorOffset * getAccumulatorOffsetsBase();
    hkpConstraintChainTriple * getMatrixBuffer();
    float * getTempBuffer();
    static hkp1Lin2AngJacobian * getJacobians(hkpJacobianSchema * schema);

    hkUint16 m_numConstraints;
    hkUint16 m_typeAndFlags;
    int m_size;
    float m_tau;
    float m_damping;
};

class hkpJacobianBallSocketChainSchema
{
public:
    void * getEnd();
    void initBallSocketChainSchema(int numConstraints, hkpVelocityAccumulatorOffset * offsets, float tau, float damping);
    hkpVelocityAccumulatorOffset * getAccumulatorOffsetsBase();
    hkpConstraintChainMatrixTriple * getMatrixBuffer();
    hkVector4 * getTempBuffer();
    static hkp1Lin2AngJacobian * getJacobians(hkpJacobianSchema * schema);

    hkUint16 m_numConstraints;
    hkUint16 m_typeAndFlags;
    int m_size;
    float m_tau;
    float m_damping;
};

class hkpJacobianPoweredChainSchema
{
public:
    static hkp1Lin2AngJacobian * getLinearJacobians(hkpJacobianSchema * schema);
    static hkp2AngJacobian * getAngularJacobians(hkpJacobianSchema * schema, int numConstraints);
    struct hkpConstraintChainMatrix6Triple * getMatrixBuffer();
    class hkVector8 * getTempBuffer();
    class hkVector8 * getVelocityBuffer();
    class hkpVelocityAccumulatorOffset * getAccumulatorOffsetsBase();
    struct hkp3dAngularMotorSolverInfo * getChildConstraintStatusBase();
    void * getEnd();
    void initPoweredChainSchema(int numConstraints, hkpVelocityAccumulatorOffset * offsets, float tau, float damping, struct hkp3dAngularMotorSolverInfo * childInfos, unsigned char * solverResults);

    hkUint16 m_typeAndFlags;
    hkUint16 m_reserved0;
    hkUint16 m_numConstraints;
    hkUint16 m_reserved1;
    unsigned char * m_solverResults;
    int m_reserved2;
    int m_size;
    float m_cfm;
    float m_tau;
    float m_damping;
};

/* ---------- prototypes */

extern "C" hkp1Lin2AngJacobian * hkJacobianStiffSpringChainSchema_getJacobians(hkpJacobianSchema * schema);
extern "C" hkp1Lin2AngJacobian * hkJacobianBallSocketChainSchema_getJacobians(hkpJacobianSchema * schema);
extern "C" hkp1Lin2AngJacobian * hkJacobianPoweredChainSchema_getLinearJacobians(hkpJacobianSchema * schema);
extern "C" hkp2AngJacobian * hkJacobianPoweredChainSchema_getAngularJacobians(hkpJacobianSchema * schema, int numConstraints);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPJACOBIANCHAINSCHEMAS_H__

