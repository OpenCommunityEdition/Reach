#pragma once
#ifndef __HKPPHANTOMDISPLAYVIEWER_H__
#define __HKPPHANTOMDISPLAYVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpContactPointViewer.h"

#include "havok/hkpdynamics/hkpPhantom.h"

class hkpUserShapePhantomTypeIdentifier : public hkReferencedObject, public hkSingleton<hkpUserShapePhantomTypeIdentifier>
{
public:
    void registerShapePhantomType(hkpPhantomType type);
    hkArray<hkpPhantomType> m_shapePhantomTypes;
};

class hkpPhantomDisplayViewer : public hkpWorldViewerBase, public hkpPhantomListener, public hkpWorldPostSimulationListener
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();
    virtual void init();

protected:
    explicit hkpPhantomDisplayViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpPhantomDisplayViewer();
    virtual void worldRemovedCallback(hkpWorld * world);
    virtual void worldAddedCallback(hkpWorld * world);
    void removeWorld(hkpWorld * world);
    void addWorld(hkpWorld * world);
    virtual void phantomAddedCallback(hkpPhantom * phantom);
    virtual void phantomRemovedCallback(hkpPhantom * phantom);
    virtual void postSimulationCallback(hkpWorld * world);

private:
    hkArray<hkpWorldObject *> m_shapePhantoms;
    static int m_tag;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHANTOMDISPLAYVIEWER_H__

