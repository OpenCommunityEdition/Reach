#pragma once
#ifndef __HKPSHAPEINFOCLASS_H__
#define __HKPSHAPEINFOCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkTransform.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShape;

class hkpShapeInfo : public hkReferencedObject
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

    explicit hkpShapeInfo(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_shape(flag), m_childShapeNames(flag), m_childTransforms(flag)
    {
    }

    virtual ~hkpShapeInfo() {}

    hkRefPtr<hkpShape const> m_shape;
    hkBool m_isHierarchicalCompound;
    hkBool m_hkdShapesCollected;
    hkArray<hkStringPtr> m_childShapeNames;
    hkArray<hkTransform> m_childTransforms;
    hkTransform m_transform;
};

template<>
struct hkIsPodType<hkTransform> : public hkTraitBool<true>
{
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpShapeClass;
extern hkClass const hkpShapeInfoClass;
extern hkTypeInfo const hkpShapeInfoTypeInfo;

/* ---------- public code */

#endif // __HKPSHAPEINFOCLASS_H__

