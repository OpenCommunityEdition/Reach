#pragma once
#ifndef __HKPSIMULATIONISLANDVIEWER_H__
#define __HKPSIMULATIONISLANDVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpContactPointViewer.h"
#include "havok/hkvisualize/hkDisplayAABB.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSimulationIslandViewer : public hkpWorldViewerBase, public hkpWorldPostSimulationListener
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();

protected:
    explicit hkpSimulationIslandViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpSimulationIslandViewer();
    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);
    virtual void postSimulationCallback(hkpWorld * world);

    static int m_tag;
    hkBool m_showActive;
    hkBool m_showInactive;
    hkArray<hkDisplayAABB> m_inactiveBoxes;
    hkArray<hkDisplayAABB> m_activeBoxes;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMULATIONISLANDVIEWER_H__

