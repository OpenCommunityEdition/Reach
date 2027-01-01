#pragma once
#ifndef __HKXANIMATEDMATRIXCLASS_H__
#define __HKXANIMATEDMATRIXCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkSceneData/hkxAttributeClass.h"
#include "havok/hkbase/hkMatrix4.h"

class hkxAnimatedMatrix : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxAnimatedMatrix * object = static_cast<hkxAnimatedMatrix *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxAnimatedMatrix(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_matrices(flag)
    {
    }

    hkArray<hkMatrix4> m_matrices;
    hkEnum<hkxAttribute::Hint, unsigned char> m_hint;
};

extern hkClass const hkxAnimatedMatrixClass;
extern hkTypeInfo const hkxAnimatedMatrixTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXANIMATEDMATRIXCLASS_H__

