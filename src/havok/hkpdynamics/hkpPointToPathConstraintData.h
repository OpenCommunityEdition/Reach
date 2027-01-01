#pragma once
#ifndef __HKPPOINTTOPATHCONSTRAINTDATA_H__
#define __HKPPOINTTOPATHCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"

class hkpParametricCurve;

class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void buildJacobian(hkpConstraintQueryIn const & input, hkpConstraintQueryOut & output);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    enum OrientationConstraintType
    {
        CONSTRAIN_ORIENTATION_INVALID,
        CONSTRAIN_ORIENTATION_NONE,
        CONSTRAIN_ORIENTATION_ALLOW_SPIN,
        CONSTRAIN_ORIENTATION_TO_PATH,
        CONSTRAIN_ORIENTATION_MAX_ID
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpPointToPathConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
    }

    hkpPointToPathConstraintData();
    virtual ~hkpPointToPathConstraintData();

    struct Runtime
    {
        class hkpSolverResults * getSolverResults() { return m_solverResults; }
        class hkpSolverResults m_solverResults[7];
        float m_parametricPosition;
    };

    static inline Runtime * getRuntime(void * runtime) { return static_cast<Runtime *>(runtime); }

    void setPath(hkpParametricCurve * path);
    hkpParametricCurve * getPath() const { return m_path; }
    void calcPivot(hkTransform const & transform, hkVector4 & pivotOut) const;
    void setInWorldSpace(hkTransform const & bodyATransform, hkTransform const & bodyBTransform, hkVector4 const & pivotW, hkpParametricCurve * path, hkTransform const & os_T_Rks);
    void setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkpParametricCurve * path);
    hkTransform const & getConstraintToLocalTransform(int i) const
    {
        if (!((i >= 0) && (i <= 2)) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT,
                0x6deb57fe,
                "(i >=0) && ( i <= 2)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/PointToPath/hkpPointToPathConstraintData.inl",
                31))
        {
            __debugbreak();
        }
        return m_transform_OS_KS[i];
    }

    hkpBridgeAtoms m_atoms;
    hkpParametricCurve * m_path;
    float m_maxFrictionForce;
    hkEnum<OrientationConstraintType, signed char> m_angularConstrainedDOF;
    hkTransform m_transform_OS_KS[2];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPOINTTOPATHCONSTRAINTDATA_H__

