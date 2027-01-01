#pragma once
#ifndef __HKPBROADPHASEVIEWER_H__
#define __HKPBROADPHASEVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpContactPointViewer.h"

class hkpBroadphaseViewer : public hkpWorldViewerBase
{
public:
    static void registerViewer();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBROADPHASEVIEWER_H__

