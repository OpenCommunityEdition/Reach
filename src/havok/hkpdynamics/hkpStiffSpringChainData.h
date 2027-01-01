#pragma once
#ifndef __HKPSTIFFSPRINGCHAINDATA_H__
#define __HKPSTIFFSPRINGCHAINDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintChainDataClass.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkArrayUtil.h"

class hkpStiffSpringChainData : public hkpConstraintChainData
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
        float m_springLength;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    explicit hkpStiffSpringChainData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpStiffSpringChainData();
    virtual int getNumConstraintInfos();

    hkpBridgeAtoms m_atoms;
    hkArray<ConstraintInfo> m_infos;
    float m_tau;
    float m_damping;
    float m_cfm;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSTIFFSPRINGCHAINDATA_H__

