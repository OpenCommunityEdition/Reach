/* ---------- headers */

#include "havok/hkbase/hkString.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpdynamics/hkpParametricCurve.h"
#include "havok/hkpdynamics/hkpBallAndSocketConstraintData.h"
#include "havok/hkpdynamics/hkpHingeConstraintData.h"
#include "havok/hkpdynamics/hkpLimitedHingeConstraintData.h"
#include "havok/hkpdynamics/hkpPointToPathConstraintData.h"
#include "havok/hkpdynamics/hkpPrismaticConstraintData.h"
#include "havok/hkpdynamics/hkpRagdollConstraintData.h"
#include "havok/hkpdynamics/hkpStiffSpringConstraintData.h"
#include "havok/hkpdynamics/hkpWheelConstraintData.h"
#include "havok/hkpdynamics/hkpPointToPlaneConstraintData.h"
#include "havok/hkpdynamics/hkpPulleyConstraintData.h"
#include "havok/hkpdynamics/hkpHingeLimitsData.h"
#include "havok/hkpdynamics/hkpRagdollLimitsData.h"
#include "havok/hkpdynamics/hkpBreakableConstraintData.h"
#include "havok/hkpdynamics/hkpMalleableConstraintData.h"

#include "havok\hkpdynamics\hkpConstraintDataCloningUtil.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Constraint\\Util\\hkpConstraintDataCloningUtil.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpConstraintData * hkpConstraintDataCloningUtil::cloneIfCanHaveMotors(hkpConstraintData const * constraintData)
{
    int type = constraintData->getType();
    switch (type)
    {
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
    {
        hkpLimitedHingeConstraintData const * oldData = static_cast<hkpLimitedHingeConstraintData const *>(constraintData);
        hkpLimitedHingeConstraintData * newData = new hkpLimitedHingeConstraintData();
        newData->m_atoms = oldData->m_atoms;
        newData->m_userData = oldData->m_userData;
        hkpConstraintMotor * & motor = newData->m_atoms.m_angMotor.m_motor;
        if (motor)
            motor = motor->clone();
        return newData;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
    {
        hkpPrismaticConstraintData const * oldData = static_cast<hkpPrismaticConstraintData const *>(constraintData);
        hkpPrismaticConstraintData * newData = new hkpPrismaticConstraintData();
        newData->m_atoms = oldData->m_atoms;
        newData->m_userData = oldData->m_userData;
        hkpConstraintMotor * & motor = newData->m_atoms.m_motor.m_motor;
        if (motor)
            motor = motor->clone();
        return newData;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
    {
        hkpRagdollConstraintData const * oldData = static_cast<hkpRagdollConstraintData const *>(constraintData);
        hkpRagdollConstraintData * newData = new hkpRagdollConstraintData();
        newData->m_atoms = oldData->m_atoms;
        newData->m_userData = oldData->m_userData;
        hkpConstraintMotor ** motors = newData->m_atoms.m_ragdollMotors.m_motors;
        for (int i = 0; i < 3; ++i)
        {
            if (motors[i])
                motors[i] = motors[i]->clone();
        }
        return newData;
    }
    default:
        return HK_NULL;
    }
}

template<typename T>
T * copyConstraintAtoms(hkpConstraintData const * data)
{
    T * clonedData = new T();
    int size = static_cast<T const *>(data)->m_atoms.getSizeOfAllAtoms();
    hkpConstraintAtom const * atoms = static_cast<T const *>(data)->m_atoms.getAtoms();
    hkpConstraintAtom const * dstAtoms = clonedData->m_atoms.getAtoms();
    hkpConstraintAtom * newAtoms = const_cast<hkpConstraintAtom *>(dstAtoms);
    hkString::memCpy(newAtoms, atoms, size);
    return clonedData;
}

hkpConstraintData * hkpConstraintDataCloningUtil::deepClone(hkpConstraintData const * data)
{
#line 141
    HK_ASSERT2(0x38dbcef2, data, "Constraint data is null");
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
        return copyConstraintAtoms<hkpBallAndSocketConstraintData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        return copyConstraintAtoms<hkpHingeConstraintData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
        return copyConstraintAtoms<hkpLimitedHingeConstraintData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PATH:
    {
        hkpPointToPathConstraintData * result = copyConstraintAtoms<hkpPointToPathConstraintData>(data);
        hkpParametricCurve * path = static_cast<hkpPointToPathConstraintData const *>(data)->getPath();
        hkpParametricCurve * clonedPath = path->clone();
        result->setPath(path);
        clonedPath->removeReference();
        return result;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
        return copyConstraintAtoms<hkpPrismaticConstraintData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        return copyConstraintAtoms<hkpRagdollConstraintData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING:
        return copyConstraintAtoms<hkpStiffSpringConstraintData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
        return copyConstraintAtoms<hkpWheelConstraintData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PLANE:
        return copyConstraintAtoms<hkpPointToPlaneConstraintData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
        return copyConstraintAtoms<hkpPulleyConstraintData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE_LIMITS:
        return copyConstraintAtoms<hkpHingeLimitsData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL_LIMITS:
        return copyConstraintAtoms<hkpRagdollLimitsData>(data);
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
    {
        hkpBreakableConstraintData const * original = static_cast<hkpBreakableConstraintData const *>(data);
        hkpConstraintData * newChild = deepClone(original->getWrappedConstraintData());
#line 212
        HK_ASSERT2(0xad76ba32, newChild, "Wrapped constraintData of a hkpBreakableConstraintData is not clonable.");
        if (!newChild)
            return HK_NULL;

        hkpBreakableConstraintData * result = new hkpBreakableConstraintData(newChild);
        newChild->removeReference();
        result->m_solverResultLimit = original->m_solverResultLimit;
        result->m_removeWhenBroken = original->m_removeWhenBroken;
        result->m_revertBackVelocityOnBreak = original->m_revertBackVelocityOnBreak;
        result->m_userData = original->m_userData;
        return result;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
    {
        hkpMalleableConstraintData const * original = static_cast<hkpMalleableConstraintData const *>(data);
        hkpConstraintData * newChild = deepClone(original->getWrappedConstraintData());
#line 232
        HK_ASSERT2(0xad76ba32, newChild, "Wrapped constraintData of a hkpMalleableConstraintData is not clonable.");
        if (!newChild)
            return HK_NULL;

        hkpMalleableConstraintData * result = new hkpMalleableConstraintData(newChild);
        newChild->removeReference();
        result->m_strength = original->m_strength;
        result->m_userData = original->m_userData;
        return result;
    }
    default:
#line 255
        HK_ASSERT2(0xad8754dd, false, "Cloning of chain/generic/simplecontact costraints not supported.");
        return HK_NULL;
    }
}

hkpConstraintData const * hkpBreakableConstraintData::getWrappedConstraintData() const
{
    return m_constraintData;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static class hkpConstraintData * hkpConstraintDataCloningUtil::cloneIfCanHaveMotors(class hkpConstraintData const *);
// public: static class hkpConstraintData * hkpConstraintDataCloningUtil::deepClone(class hkpConstraintData const *);
