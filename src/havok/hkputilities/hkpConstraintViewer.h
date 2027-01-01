#pragma once
#ifndef __HKPCONSTRAINTVIEWER_H__
#define __HKPCONSTRAINTVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpContactPointViewer.h"

class hkpConstraintViewer : public hkpWorldViewerBase
{
public:
    static void registerViewer();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTVIEWER_H__

