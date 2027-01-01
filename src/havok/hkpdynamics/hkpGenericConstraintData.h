#pragma once
#ifndef __HKPGENERICCONSTRAINTDATA_H__
#define __HKPGENERICCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpdynamics/hkpGenericConstraintScheme.h"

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

    explicit hkpGenericConstraintData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpGenericConstraintData();

    hkpGenericConstraintDataScheme * getScheme();

    hkpBridgeAtoms m_atoms;
    hkpGenericConstraintDataScheme m_scheme;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGENERICCONSTRAINTDATA_H__

