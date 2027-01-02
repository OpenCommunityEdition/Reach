#pragma once
#ifndef __HKPCONSTRAINTCONSTRUCTIONKIT_H__
#define __HKPCONSTRAINTCONSTRUCTIONKIT_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"

/* ---------- constants */

/* ---------- definitions */

class hkpGenericConstraintData;
class hkpGenericConstraintDataScheme;
class hkpConstraintModifier;
class hkpConstraintMotor;
class hkpRigidBody;
class hkVector4;
class hkMatrix3;

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    void add(int schemaSize, int numSolverResults, int numSolverElemTemps);
    void clear();
    void addHeader();
    void add(hkpConstraintInfo const & other);
    void sub(hkpConstraintInfo const & other);
    void merge(hkpConstraintInfo const & other);
};

class hkpConstraintConstructionKit
{
public:
    void begin(hkpGenericConstraintData * constraint);
    int setLinearDofA(hkVector4 const & direction, int axis);
    int setLinearDofB(hkVector4 const & direction, int axis);
    int setLinearDofWorld(hkVector4 const & direction, int axis);
    void constrainLinearDof(int axis);
    void constrainAllLinearDof();
    void constrainToAngularDof(int axis);
    void constrainAllAngularDof();
    int setAngularBasisA(hkMatrix3 const & basis);
    void setAngularBasisABodyFrame();
    int setPivotA(hkVector4 const & pivot);
    int setAngularBasisB(hkMatrix3 const & basis);
    void setAngularBasisBBodyFrame();
    int setPivotB(hkVector4 const & pivot);
    int setPivotsHelper(hkpRigidBody * bodyA, hkpRigidBody * bodyB, hkVector4 const & pivot);
    int setLinearLimit(int axis, float minimum, float maximum);
    int setAngularLimit(int axis, float minimum, float maximum);
    int setConeLimit(int axis, float angle);
    int setTwistLimit(int axis, int twistAxis, float minimum, float maximum);
    int setAngularFriction(int axis, float maxForce);
    int setLinearFriction(int axis, float maxForce);
    int setStrength(float strength);
    int setAngularMotor(int axis, hkpConstraintMotor * motor);
    int setLinearMotor(int axis, hkpConstraintMotor * motor);
    void restoreStrength();
    void addConstraintModifierCallback(hkpConstraintModifier * modifier, int userData);
    void end();
    static void computeConstraintInfo(hkArray<int> const & commands, hkpConstraintInfo & info);

private:
    hkpGenericConstraintData * m_constraint;
    hkpGenericConstraintDataScheme * m_scheme;
    int m_stiffnessReference;
    int m_dampingReference;
    hkBool m_linearDofSpecifiedA[3];
    hkBool m_linearDofSpecifiedB[3];
    hkBool m_angularBasisSpecifiedA;
    hkBool m_angularBasisSpecifiedB;
    hkBool m_pivotSpecifiedA;
    hkBool m_pivotSpecifiedB;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTCONSTRUCTIONKIT_H__

