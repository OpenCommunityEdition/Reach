#pragma once
#ifndef __HKPMIDPHASEVIEWER_H__
#define __HKPMIDPHASEVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpContactPointViewer.h"

class hkpMidphaseViewer : public hkpWorldViewerBase
{
public:
    static void registerViewer();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMIDPHASEVIEWER_H__

