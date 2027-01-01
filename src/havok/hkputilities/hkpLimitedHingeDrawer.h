#pragma once
#ifndef __HKPLIMITEDHINGEDRAWER_H__
#define __HKPLIMITEDHINGEDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"
#include "havok/hkvisualize/hkDisplaySemiCircle.h"

class hkpLimitedHingeDrawer : public hkpConstraintDrawer
{
public:
    void drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag);

protected:
    hkDisplaySemiCircle m_arc;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPLIMITEDHINGEDRAWER_H__

