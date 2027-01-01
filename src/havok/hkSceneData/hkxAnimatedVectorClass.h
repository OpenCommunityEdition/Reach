#pragma once
#ifndef __HKXANIMATEDVECTORCLASS_H__
#define __HKXANIMATEDVECTORCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkSceneData/hkxAttributeClass.h"
#include "havok/hkbase/hkVector4.h"

class hkxAnimatedVector : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxAnimatedVector * object = static_cast<hkxAnimatedVector *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxAnimatedVector(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_vectors(flag)
    {
    }

    hkArray<hkVector4> m_vectors;
    hkEnum<hkxAttribute::Hint, unsigned char> m_hint;
};

extern hkClass const hkxAnimatedVectorClass;
extern hkTypeInfo const hkxAnimatedVectorTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXANIMATEDVECTORCLASS_H__

