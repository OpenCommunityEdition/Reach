#pragma once
#ifndef __HKPBREAKABLECONSTRAINTDATA_H__
#define __HKPBREAKABLECONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"

class hkpBreakableConstraintData : public hkpConstraintData
{
public:
    static hkClass const & staticClass();

    explicit hkpBreakableConstraintData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpBreakableConstraintData();

    hkpBridgeAtoms m_atoms;
    hkpConstraintData * m_constraintData;
    unsigned short m_childRuntimeSize;
    unsigned short m_childNumSolverResults;
    float m_solverResultLimit;
    bool m_removeWhenBroken;
    bool m_revertBackVelocityOnBreak;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBREAKABLECONSTRAINTDATA_H__

