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
    struct Runtime
    {
        hkBool m_broken;
        float m_linearVelocityA[3];
        float m_linearVelocityB[3];
        float m_angularVelocityA[3];
        float m_angularVelocityB[3];
    };

    explicit hkpBreakableConstraintData(hkpConstraintData * child);
    hkpConstraintData const * getWrappedConstraintData() const;
    hkpConstraintData * getWrappedConstraintData() { return m_constraintData; }

    void setBroken(hkpConstraintInstance * instance, hkBool broken, float impulse);
    void buildNopJacobian(hkpConstraintQueryIn const & input, hkpConstraintQueryOut & output);
    Runtime * getRuntime(void * runtime);

    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void buildJacobian(hkpConstraintQueryIn const & input, hkpConstraintQueryOut & output);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(hkpConstraintQueryIn const & input);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    static hkClass const & staticClass();

    explicit hkpBreakableConstraintData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpBreakableConstraintData();

    hkpBridgeAtoms m_atoms;
    hkpConstraintData * m_constraintData;
    unsigned short m_childRuntimeSize;
    unsigned short m_childNumSolverResults;
    float m_solverResultLimit;
    hkBool m_removeWhenBroken;
    hkBool m_revertBackVelocityOnBreak;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBREAKABLECONSTRAINTDATA_H__

