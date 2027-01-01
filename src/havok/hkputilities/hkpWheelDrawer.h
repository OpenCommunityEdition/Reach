#pragma once
#ifndef __HKPWHEELDRAWER_H__
#define __HKPWHEELDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"

class hkpWheelDrawer : public hkpConstraintDrawer
{
public:
    void drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWHEELDRAWER_H__

