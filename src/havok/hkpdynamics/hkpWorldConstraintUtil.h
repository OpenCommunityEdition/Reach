#pragma once
#ifndef __HKPWORLDCONSTRAINTUTIL_H__
#define __HKPWORLDCONSTRAINTUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpWorld;
class hkpConstraintInstance;
class hkpConstraintOwner;
class hkpEntity;
struct hkpConstraintAtom;
struct hkpModifierConstraintAtom;

#include "havok/hkpdynamics/hkpConstraintAtom.h"

struct hkpConstraintAtom;
struct hkConstraintInternal;

class hkpWorldConstraintUtil
{
public:
    static void addConstraint(hkpWorld * world, hkpConstraintInstance * constraint);
    static void removeConstraint(hkpConstraintInstance * constraint);
    static hkpConstraintInstance * getConstraint(hkpEntity const * entityA, hkpEntity const * entityB);
    static void addModifier(hkpConstraintInstance * instance, hkpConstraintOwner & constraintOwner, hkpModifierConstraintAtom * newModifier);
    static void removeAndDeleteModifier(hkpConstraintInstance * instance, hkpConstraintOwner & constraintOwner, hkpConstraintAtom::AtomType type);
    static hkpModifierConstraintAtom * findModifier(hkpConstraintInstance * instance, hkpConstraintAtom::AtomType type);
    static hkpModifierConstraintAtom * findLastModifier(hkpConstraintInstance * instance);
    static void updateFatherOfMovedAtom(hkpConstraintInstance * instance, hkpConstraintAtom const * oldAtom, hkpConstraintAtom const * updatedAtom, int updatedSizeOfAtom);
    static hkpConstraintAtom * getTerminalAtom(hkConstraintInternal const * ci);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDCONSTRAINTUTIL_H__

