#pragma once
#ifndef __HKPBALLANDSOCKETCONSTRAINTDATA_H__
#define __HKPBALLANDSOCKETCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    hkpBallAndSocketConstraintData();
    void setInWorldSpace(hkTransform const & transformA, hkTransform const & transformB, hkVector4 const & pivot);
    void setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB);

    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    struct Atoms
    {
        Atoms();
        hkpConstraintAtom const * getAtoms() const;
        int getSizeOfAllAtoms() const;

        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpBallAndSocketConstraintData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpBallAndSocketConstraintData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/BallAndSocket/hkpBallAndSocketConstraintData.h", 86))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_pivots(flag), m_ballSocket(flag)
        {
        }

        hkpSetLocalTranslationsConstraintAtom m_pivots;
        hkpBallSocketConstraintAtom m_ballSocket;
    };

    static hkClass const & staticClass();

    explicit hkpBallAndSocketConstraintData(hkFinishLoadedObjectFlag flag)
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

#endif // __HKPBALLANDSOCKETCONSTRAINTDATA_H__

