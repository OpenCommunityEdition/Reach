#pragma once
#ifndef __HKPMIDPHASEVIEWER_H__
#define __HKPMIDPHASEVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpWorldViewerBase.h"
#include "havok/hkputilities/hkpContactPointViewer.h"
#include "havok/hkvisualize/hkDisplayAABB.h"

/* ---------- constants */

/* ---------- definitions */

class hkDebugDisplayHandler;
class hkpWorld;

class hkpMidphaseViewer : public hkpWorldViewerBase, protected hkpWorldPostSimulationListener
{
public:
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

    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static void registerViewer();
    virtual int getProcessTag() { return m_tag; }
    static inline char const * getName() { return "Midphase"; }

protected:
    hkpMidphaseViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpMidphaseViewer();
    virtual void postSimulationCallback(hkpWorld * world);
    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);

    static int m_tag;
    hkArray<hkDisplayAABB> m_broadPhaseDisplayGeometries;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMIDPHASEVIEWER_H__
