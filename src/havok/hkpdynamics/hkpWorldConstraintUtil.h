#pragma once
#ifndef __HKPWORLDCONSTRAINTUTIL_H__
#define __HKPWORLDCONSTRAINTUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkpConstraintAtom;
struct hkConstraintInternal;

class hkpWorldConstraintUtil
{
public:
    static hkpConstraintAtom * getTerminalAtom(hkConstraintInternal const * ci);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDCONSTRAINTUTIL_H__

