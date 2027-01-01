#pragma once
#ifndef __HKPBALLSOCKETDRAWER_H__
#define __HKPBALLSOCKETDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpConstraintDrawer.h"

class hkpBallSocketDrawer : public hkpConstraintDrawer
{
public:
    void drawConstraint(hkpConstraintInstance const * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBALLSOCKETDRAWER_H__

