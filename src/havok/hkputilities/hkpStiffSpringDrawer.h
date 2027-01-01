#pragma once
#ifndef __HKPSTIFFSPRINGDRAWER_H__
#define __HKPSTIFFSPRINGDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"

class hkpStiffSpringDrawer : public hkpConstraintDrawer
{
public:
    void drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag);
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSTIFFSPRINGDRAWER_H__

