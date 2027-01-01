#pragma once
#ifndef __HKPHINGELIMITSDRAWER_H__
#define __HKPHINGELIMITSDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"
#include "havok/hkvisualize/hkDisplaySemiCircle.h"

class hkpHingeLimitsDrawer : public hkpConstraintDrawer
{
public:
    void drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag);

protected:
    hkDisplaySemiCircle m_arc;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPHINGELIMITSDRAWER_H__

