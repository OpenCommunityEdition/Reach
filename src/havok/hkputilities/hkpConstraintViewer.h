#pragma once
#ifndef __HKPCONSTRAINTVIEWER_H__
#define __HKPCONSTRAINTVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpContactPointViewer.h"

class hkpConstraintInstance;
class hkpEntity;
class hkDebugDisplayHandler;

class hkpConstraintViewer : public hkpWorldViewerBase, public hkpWorldPostSimulationListener
{
public:
    static void * operator new(unsigned int size);
    static void operator delete(void * p);
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();

    static float m_scale;

protected:
    explicit hkpConstraintViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpConstraintViewer();
    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);
    virtual void postSimulationCallback(hkpWorld * world);
    void draw(hkpConstraintInstance * constraint, hkpEntity const * entity, hkDebugDisplayHandler * displayHandler);

    hkArray<hkpConstraintInstance *> m_selectedConstraints;

    static int m_tag;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void * hkpConstraintViewer::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return object;
}

inline void hkpConstraintViewer::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

#endif // __HKPCONSTRAINTVIEWER_H__
