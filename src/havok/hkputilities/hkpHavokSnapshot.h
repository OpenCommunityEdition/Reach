#pragma once
#ifndef __HKPHAVOKSNAPSHOT_H__
#define __HKPHAVOKSNAPSHOT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkserialize/hkStructureLayout.h"

class hkpWorld;
class hkStreamWriter;

class hkpHavokSnapshot
{
public:
    static hkBool save(hkpWorld const * world, hkStreamWriter * writer, hkBool binary, hkStructureLayout::LayoutRules const * layout, bool saveContactPoints = false);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPHAVOKSNAPSHOT_H__

