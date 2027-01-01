#pragma once
#ifndef __HKPVEHICLEVIEWER_H__
#define __HKPVEHICLEVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpContactPointViewer.h"

/* ---------- constants */

/* ---------- definitions */

class hkpAction;
class hkpVehicleInstance;

#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"

class hkpVehicleViewer : public hkpWorldViewerBase, public hkpActionListener, public hkpWorldPostSimulationListener
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();
    virtual void init();

    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    explicit hkpVehicleViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpVehicleViewer();
    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);
    virtual void actionAddedCallback(hkpAction * action);
    virtual void actionRemovedCallback(hkpAction * action);
    virtual void postSimulationCallback(hkpWorld * world);

    static int m_tag;
    hkArray<hkpVehicleInstance *> m_vehicles;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEVIEWER_H__

