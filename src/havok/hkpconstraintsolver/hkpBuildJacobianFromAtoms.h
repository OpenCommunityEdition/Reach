#pragma once
#ifndef __HKPBUILDJACOBIANFROMATOMS_H__
#define __HKPBUILDJACOBIANFROMATOMS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkpConstraintAtom;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

/* ---------- prototypes */

extern "C" void hkSolverBuildJacobianFromAtoms(
    hkpConstraintAtom const * atoms,
    int sizeOfAllAtoms,
    hkpConstraintQueryIn const & in,
    hkpConstraintQueryOut & out);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBUILDJACOBIANFROMATOMS_H__

