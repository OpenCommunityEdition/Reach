#pragma once
#ifndef __HKPCONTACTPOINTVIEWER_H__
#define __HKPCONTACTPOINTVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpWorldViewerBase.h"

/* ---------- constants */

/* ---------- definitions */

class hkpEntity;
class hkpSimulationIsland;

class hkpWorldPostSimulationListener
{
public:
    hkpWorldPostSimulationListener();
    virtual ~hkpWorldPostSimulationListener();
    virtual void postSimulationCallback(hkpWorld * world) = 0;
    virtual void inactiveEntityMovedCallback(hkpEntity * entity);
};

class hkpContactPointViewer : public hkpWorldViewerBase, public hkpWorldPostSimulationListener
{
public:
    virtual void init();
    virtual void postSimulationCallback(hkpWorld * world);

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    hkpContactPointViewer(hkArray<hkProcessContext *> const & contexts, int color);
    virtual ~hkpContactPointViewer();
    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);
    virtual hkArray<hkpSimulationIsland *> const & getIslands(hkpWorld * world) const = 0;
    void drawAllContactPointsInIsland(hkpSimulationIsland const * island);

    float m_impulseScale;
    int m_color;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONTACTPOINTVIEWER_H__

