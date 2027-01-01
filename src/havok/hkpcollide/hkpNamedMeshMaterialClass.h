#pragma once
#ifndef __HKPNAMEDMESHMATERIALCLASS_H__
#define __HKPNAMEDMESHMATERIALCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpMeshMaterialClass.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkStringPtr.h"

extern hkClass const hkpNamedMeshMaterialClass;
extern hkTypeInfo const hkpNamedMeshMaterialTypeInfo;

class hkpNamedMeshMaterial : public hkpMeshMaterial
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpNamedMeshMaterial))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpNamedMeshMaterial)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Shape/Compound/Collection/Mesh/hkpNamedMeshMaterial.h", 27))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    static void operator delete(void * p)
    {
        if (p)
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpNamedMeshMaterial));
    }

    hkpNamedMeshMaterial();
    explicit hkpNamedMeshMaterial(hkFinishLoadedObjectFlag flag)
        : m_name(flag)
    {
    }

    hkStringPtr m_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPNAMEDMESHMATERIALCLASS_H__

