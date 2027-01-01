#pragma once
#ifndef __HKPPULLEYDRAWER_H__
#define __HKPPULLEYDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"

class hkpPulleyDrawer : public hkpConstraintDrawer
{
public:
    void drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPULLEYDRAWER_H__

