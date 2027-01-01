#pragma once
#ifndef __HKPPOINTTOPATHCONSTRAINTDATA_H__
#define __HKPPOINTTOPATHCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkClass.h"

class hkpParametricCurve;

class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
    hkpPointToPathConstraintData();
    hkpParametricCurve * getPath() const;
    void setPath(hkpParametricCurve * path);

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

    virtual ~hkpPointToPathConstraintData();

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

