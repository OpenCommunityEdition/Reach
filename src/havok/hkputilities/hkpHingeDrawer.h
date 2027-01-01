#pragma once
#ifndef __HKPHINGEDRAWER_H__
#define __HKPHINGEDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"

class hkpHingeDrawer : public hkpConstraintDrawer
{
public:
    void drawConstraint(hkpConstraintInstance const * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPHINGEDRAWER_H__

