#pragma once
#ifndef __HKPRAGDOLLDRAWER_H__
#define __HKPRAGDOLLDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"
#include "havok/hkvisualize/hkDisplayCone.h"
#include "havok/hkvisualize/hkDisplayPlane.h"

class hkpRagdollDrawer : public hkpConstraintDrawer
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

#endif // __HKPRAGDOLLDRAWER_H__

