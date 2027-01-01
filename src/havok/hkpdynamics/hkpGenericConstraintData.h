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
    static hkClass const & staticClass();
    static struct hkInternalClassMember const Members[];

    explicit hkpGenericConstraintData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpGenericConstraintData();

    hkpBridgeAtoms m_atoms;
    hkpGenericConstraintDataScheme m_scheme;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGENERICCONSTRAINTDATA_H__

