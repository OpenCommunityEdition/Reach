#pragma once
#ifndef __HKPTOICONTACTPOINTVIEWER_H__
#define __HKPTOICONTACTPOINTVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpWorldViewerBase.h"
#include "havok/hkpdynamics/hkpContactListener.h"

class hkpToiContactPointViewer : public hkpWorldViewerBase, public hkpContactListener
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();
    virtual void init();
    virtual void contactPointCallback(hkpContactPointEvent const & event);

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
    explicit hkpToiContactPointViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpToiContactPointViewer();
    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);

    static int s_tag;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTOICONTACTPOINTVIEWER_H__

