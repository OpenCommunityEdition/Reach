#pragma once
#ifndef __HKPRIGIDBODYINERTIAVIEWER_H__
#define __HKPRIGIDBODYINERTIAVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpContactPointViewer.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkvisualize/hkDisplayBox.h"

/* ---------- constants */

/* ---------- definitions */

class hkpRigidBody;

class hkpRigidBodyInertiaViewer : public hkpWorldViewerBase, public hkpEntityListener, public hkpWorldPostSimulationListener
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();
    virtual void init();

protected:
    explicit hkpRigidBodyInertiaViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpRigidBodyInertiaViewer();

    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);
    virtual void entityAddedCallback(hkpEntity * entity);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void postSimulationCallback(hkpWorld * world);
    void addWorld(hkpWorld * world);
    void removeWorld(hkpWorld * world);

    static int m_tag;
    hkArray<hkpRigidBody *> m_bodies;
    hkArray<hkDisplayBox> m_boxes;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRIGIDBODYINERTIAVIEWER_H__

