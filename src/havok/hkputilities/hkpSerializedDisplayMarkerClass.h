#pragma once
#ifndef __HKPSERIALIZEDDISPLAYMARKERCLASS_H__
#define __HKPSERIALIZEDDISPLAYMARKERCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkTransform.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSerializedDisplayMarker : public hkReferencedObject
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

    explicit hkpSerializedDisplayMarker(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    hkTransform m_transform;
};

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpSerializedDisplayMarkerClass;
extern hkTypeInfo const hkpSerializedDisplayMarkerTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSERIALIZEDDISPLAYMARKERCLASS_H__

