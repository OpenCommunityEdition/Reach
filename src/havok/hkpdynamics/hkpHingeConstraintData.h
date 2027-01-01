#pragma once
#ifndef __HKPHINGECONSTRAINTDATA_H__
#define __HKPHINGECONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"

class hkpHingeConstraintData : public hkpConstraintData
{
public:
    hkpHingeConstraintData();
    void setInWorldSpace(hkTransform const & transformA, hkTransform const & transformB, hkVector4 const & pivot, hkVector4 const & axis);
    void setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & axisA, hkVector4 const & axisB);

    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    struct Atoms
    {
        Atoms();
        hkpConstraintAtom const * getAtoms() const;
        int getSizeOfAllAtoms() const;

        enum Axis
        {
            AXIS_AXLE
        };

        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpHingeConstraintData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpHingeConstraintData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/Hinge/hkpHingeConstraintData.h", 86))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_transforms(flag),
              m_2dAng(flag),
              m_ballSocket(flag)
        {
        }

        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkp2dAngConstraintAtom m_2dAng;
        hkpBallSocketConstraintAtom m_ballSocket;
    };

    static hkClass const & staticClass();

    explicit hkpHingeConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
    }


    virtual void setMaxLinearImpulse(float impulse);
    virtual float getMaxLinearImpulse() const;
    virtual void setBodyToNotify(int body);
    virtual unsigned char getNotifiedBodyIndex() const;

    Atoms m_atoms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPHINGECONSTRAINTDATA_H__

