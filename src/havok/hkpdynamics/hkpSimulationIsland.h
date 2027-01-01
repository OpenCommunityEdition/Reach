#pragma once
#ifndef __HKPSIMULATIONISLAND_H__
#define __HKPSIMULATIONISLAND_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"

class hkpEntity;
class hkpSimulationIsland
{
public:
    hkArray<hkpEntity *> const & getEntities() const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMULATIONISLAND_H__

