#pragma once
#ifndef __HKPSERIALIZEDDISPLAYMARKERLISTCLASS_H__
#define __HKPSERIALIZEDDISPLAYMARKERLISTCLASS_H__

/* ---------- headers */

#include "havok/hkputilities/hkpSerializedDisplayMarkerClass.h"
#include "havok/hkbase/hkArrayInline.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSerializedDisplayMarkerList : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpSerializedDisplayMarkerList(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_markers(flag)
    {
    }

    virtual ~hkpSerializedDisplayMarkerList()
    {
        for (int i = 0; i < m_markers.getSize(); ++i)
        {
            m_markers[i]->removeReference();
        }
    }

    hkArray<hkpSerializedDisplayMarker *> m_markers;
};

extern hkClass const hkpSerializedDisplayMarkerListClass;
extern hkTypeInfo const hkpSerializedDisplayMarkerListTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSERIALIZEDDISPLAYMARKERLISTCLASS_H__

