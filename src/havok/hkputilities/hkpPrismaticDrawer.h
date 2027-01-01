#pragma once
#ifndef __HKPPRISMATICDRAWER_H__
#define __HKPPRISMATICDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"

class hkpPrismaticDrawer : public hkpConstraintDrawer
{
public:
    void drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPRISMATICDRAWER_H__

