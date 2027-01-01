#pragma once
#ifndef __HKPPHANTOMDISPLAYVIEWER_H__
#define __HKPPHANTOMDISPLAYVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpContactPointViewer.h"

class hkpPhantomDisplayViewer : public hkpWorldViewerBase, public hkpPhantomListener, public hkpWorldPostSimulationListener
{
public:
    static void registerViewer();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHANTOMDISPLAYVIEWER_H__

