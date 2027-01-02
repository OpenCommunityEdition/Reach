#pragma once
#ifndef __HKPPOWEREDCHAINDATA_H__
#define __HKPPOWEREDCHAINDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintChainDataClass.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkQuaternion.h"

class hkpPoweredChainData : public hkpConstraintChainData
{
public:
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual hkpSolverResults * getSolverResults(void * runtime);
    virtual void buildJacobian(hkpConstraintQueryIn const & input, hkpConstraintQueryOut & output);
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    struct ConstraintInfo
    {
        static hkClass const & staticClass();

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkQuaternion m_aTc;
        hkQuaternion m_bTc;
        hkpConstraintMotor * m_motors[3];
        hkBool m_switchBodies;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int size);

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * object)
    {
        hkReferencedObject * referenced = static_cast<hkReferencedObject *>(object);
        hkMemoryRouter::getInstance().heap().blockFree(object, referenced->m_memSizeAndFlags);
    }

    hkpPoweredChainData();
    void addConstraintInfoInBodySpace(
        hkVector4 const & pivotInA,
        hkVector4 const & pivotInB,
        hkQuaternion const & aTc,
        class hkpConstraintMotor * xMotor,
        class hkpConstraintMotor * yMotor,
        class hkpConstraintMotor * zMotor);
    static void enableMotor(class hkpConstraintChainInstance * instance, int constraintIndex, int motorIndex);
    static void disableMotor(class hkpConstraintChainInstance * instance, int constraintIndex, int motorIndex);
    hkUint8 * getConstraintFlags(void * runtime);
    float * getMotorRuntimeQuaternions(void * runtime);

    explicit hkpPoweredChainData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpPoweredChainData();
    virtual int getNumConstraintInfos();

    hkpBridgeAtoms m_atoms;
    hkArray<ConstraintInfo> m_infos;
    float m_tau;
    float m_damping;
    float m_cfmLinAdd;
    float m_cfmLinMul;
    float m_cfmAngAdd;
    float m_cfmAngMul;
    float m_maxErrorDistance;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPOWEREDCHAINDATA_H__

