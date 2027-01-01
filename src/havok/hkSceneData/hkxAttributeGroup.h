#pragma once
#ifndef __HKXATTRIBUTEGROUP_H__
#define __HKXATTRIBUTEGROUP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkSceneData/hkxAttribute.h"

struct hkxAttributeGroup
{
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkxAttributeGroup))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                "n == sizeof(hkxAttributeGroup)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Attributes/hkxAttributeGroup.h", 30))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkxAttributeGroup));
        }
    }

    explicit hkxAttributeGroup(hkFinishLoadedObjectFlag flag)
        : m_name(flag), m_attributes(flag)
    {
    }

    hkStringPtr m_name;
    hkArray<hkxAttribute> m_attributes;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXATTRIBUTEGROUP_H__

