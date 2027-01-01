#pragma once
#ifndef __HKPRAGDOLLLIMITSDRAWER_H__
#define __HKPRAGDOLLLIMITSDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"
#include "havok/hkvisualize/hkDisplayCone.h"
#include "havok/hkvisualize/hkDisplayPlane.h"

class hkpRagdollLimitsDrawer : public hkpConstraintDrawer
{
public:
    void drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag);

protected:
    hkDisplayCone m_twistCone;
    hkDisplayCone m_planeCone1;
    hkDisplayCone m_planeCone2;
    hkDisplayPlane m_plane;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRAGDOLLLIMITSDRAWER_H__

