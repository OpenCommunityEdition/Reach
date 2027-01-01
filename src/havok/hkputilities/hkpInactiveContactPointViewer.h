#pragma once
#ifndef __HKPINACTIVECONTACTPOINTVIEWER_H__
#define __HKPINACTIVECONTACTPOINTVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpContactPointViewer.h"

/* ---------- constants */

/* ---------- definitions */

class hkpInactiveContactPointViewer : public hkpContactPointViewer
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();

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
    explicit hkpInactiveContactPointViewer(hkArray<hkProcessContext *> const & contexts);
    virtual hkArray<hkpSimulationIsland *> const & getIslands(hkpWorld * world) const;

    static int s_tag;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPINACTIVECONTACTPOINTVIEWER_H__

