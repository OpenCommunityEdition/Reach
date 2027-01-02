#pragma once
#ifndef __HKPCONSTRAINTATOMUTIL_H__
#define __HKPCONSTRAINTATOMUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSimpleContactConstraintAtomUtil
{
public:
    static hkpSimpleContactConstraintAtom * allocateAtom(int capacity, int numUserDatasForBodyA, int numUserDatasForBodyB, int maxNumContactPoints);
    static void deallocateAtom(hkpSimpleContactConstraintAtom * atom);
    static void copyContents(hkpSimpleContactConstraintAtom * dst, hkpSimpleContactConstraintAtom const * src);
    static hkpSimpleContactConstraintAtom * expandOne(hkpSimpleContactConstraintAtom * atom, hkPadSpu<hkBool> & atomReallocated);
    static hkpSimpleContactConstraintAtom * optimizeCapacity(hkpSimpleContactConstraintAtom * atom, int freeSlots, hkPadSpu<hkBool> & atomReallocated);
    static void removeAtAndCopy(hkpSimpleContactConstraintAtom * atom, int index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTATOMUTIL_H__

