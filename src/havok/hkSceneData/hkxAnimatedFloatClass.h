#pragma once
#ifndef __HKXANIMATEDFLOATCLASS_H__
#define __HKXANIMATEDFLOATCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkSceneData/hkxAttributeClass.h"

class hkxAnimatedFloat : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxAnimatedFloat * object = static_cast<hkxAnimatedFloat *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxAnimatedFloat(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_floats(flag)
    {
    }

    hkArray<float> m_floats;
    hkEnum<hkxAttribute::Hint, unsigned char> m_hint;
};

extern hkClass const hkxAnimatedFloatClass;
extern hkTypeInfo const hkxAnimatedFloatTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXANIMATEDFLOATCLASS_H__

