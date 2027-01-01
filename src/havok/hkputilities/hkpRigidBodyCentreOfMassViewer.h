#pragma once
#ifndef __HKPRIGIDBODYCENTREOFMASSVIEWER_H__
#define __HKPRIGIDBODYCENTREOFMASSVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpContactPointViewer.h"
#include "havok/hkpdynamics/hkpEntity.h"

/* ---------- constants */

/* ---------- definitions */

class hkpRigidBody;

class hkpRigidBodyCentreOfMassViewer : public hkpWorldViewerBase, public hkpEntityListener, public hkpWorldPostSimulationListener
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();
    virtual void init();
    static float m_scale;

protected:
    explicit hkpRigidBodyCentreOfMassViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpRigidBodyCentreOfMassViewer();

    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);
    virtual void entityAddedCallback(hkpEntity * entity);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void postSimulationCallback(hkpWorld * world);
    void addWorld(hkpWorld * world);
    void removeWorld(hkpWorld * world);

    static int m_tag;
    hkArray<hkpRigidBody *> m_bodies;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRIGIDBODYCENTREOFMASSVIEWER_H__

