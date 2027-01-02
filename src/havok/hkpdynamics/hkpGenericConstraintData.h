#pragma once
#ifndef __HKPGENERICCONSTRAINTDATA_H__
#define __HKPGENERICCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpdynamics/hkpGenericConstraintScheme.h"
#include "havok/hkbase/hkRotation.h"

class hkpGenericConstraintDataParameters
{
public:
    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkRotation m_linearBasis;
    hkRotation m_angularBasisA;
    hkRotation m_angularBasisB;
    hkTransform const * m_transformA;
    hkTransform const * m_transformB;
    int m_currentResult;
};

class hkpConstraintModifier
{
public:
    virtual ~hkpConstraintModifier();
    virtual void modifyConstraint(hkpGenericConstraintDataParameters & parameters, int userData) = 0;
};

class hkpGenericConstraintData : public hkpConstraintData
{
public:
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void buildJacobian(hkpConstraintQueryIn const & input, hkpConstraintQueryOut & output);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    static hkClass const & staticClass();
    static struct hkInternalClassMember const Members[];

    hkpGenericConstraintData();
    explicit hkpGenericConstraintData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpGenericConstraintData();

    hkpGenericConstraintDataScheme * getScheme();
    hkVector4 * getParameters(int index);
    void setParameters(int index, int numParameters, hkVector4 const * parameters);

protected:
    void constrainAllLinearW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void constrainLinearW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void constrainToAngularW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void constrainAllAngularW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void setLinearLimitW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void setAngularLimitW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void setConeLimitW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void setTwistLimitW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme const & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void setAngularMotorW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void setLinearMotorW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void setAngularFrictionW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void setLinearFrictionW(int *& commands, hkVector4 *& data, hkpGenericConstraintDataScheme & scheme, hkpGenericConstraintDataParameters & parameters, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out) const;
    void hatchScheme(hkpGenericConstraintDataScheme * scheme, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

public:
    hkpBridgeAtoms m_atoms;
    hkpGenericConstraintDataScheme m_scheme;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGENERICCONSTRAINTDATA_H__


