#pragma once
#ifndef __HKPMALLEABLECONSTRAINTDATA_H__
#define __HKPMALLEABLECONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"

class hkpMalleableConstraintData : public hkpConstraintData
{
public:
    explicit hkpMalleableConstraintData(hkpConstraintData * constraintData);

    void setStrength(float strength);
    float getStrength() const;

    hkpConstraintData * getWrappedConstraintData();
    hkpConstraintData const * getWrappedConstraintData() const;

    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void buildJacobian(hkpConstraintQueryIn const & input, hkpConstraintQueryOut & output);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    static hkClass const & staticClass();
    static struct hkInternalClassMember const Members[];

    explicit hkpMalleableConstraintData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpMalleableConstraintData();

    hkpConstraintData * m_constraintData;
    hkpBridgeAtoms m_atoms;
    float m_strength;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMALLEABLECONSTRAINTDATA_H__

