#pragma once
#ifndef __HKPBALLSOCKETCHAINDATA_H__
#define __HKPBALLSOCKETCHAINDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintChainDataClass.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkArrayUtil.h"

class hkpBallSocketChainData : public hkpConstraintChainData
{
public:
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void buildJacobian(hkpConstraintQueryIn const & input, hkpConstraintQueryOut & output);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    struct ConstraintInfo
    {
        static hkClass const & staticClass();

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    explicit hkpBallSocketChainData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpBallSocketChainData();
    virtual int getNumConstraintInfos();

    hkpBridgeAtoms m_atoms;
    hkArray<ConstraintInfo> m_infos;
    float m_tau;
    float m_damping;
    float m_cfm;
    float m_maxErrorDistance;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBALLSOCKETCHAINDATA_H__

