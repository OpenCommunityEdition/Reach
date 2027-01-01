#pragma once
#ifndef __HKXMATERIALSHADERSET_H__
#define __HKXMATERIALSHADERSET_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkRefPtr.h"

class hkxMaterialShader;

class hkxMaterialShaderSet : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxMaterialShaderSet * object = static_cast<hkxMaterialShaderSet *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxMaterialShaderSet(hkFinishLoadedObjectFlag flag);
    hkxMaterialShaderSet();

    hkArray<hkRefPtr<hkxMaterialShader> > m_shaders;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMATERIALSHADERSET_H__

