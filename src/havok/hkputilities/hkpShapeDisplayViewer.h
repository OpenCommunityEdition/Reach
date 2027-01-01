#pragma once
#ifndef __HKPSHAPEDISPLAYVIEWER_H__
#define __HKPSHAPEDISPLAYVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpContactPointViewer.h"

class hkpShapeDisplayViewer : public hkpWorldViewerBase, public hkpEntityListener, public hkpWorldPostSimulationListener
{
public:
    static void registerViewer();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPEDISPLAYVIEWER_H__

