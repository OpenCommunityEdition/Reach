#pragma once
#ifndef __HKXATTRIBUTE_H__
#define __HKXATTRIBUTE_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkRefVariant.h"

struct hkxAttribute
{
public:
    enum Hint
    {
        HINT_NONE,
        HINT_IGNORE,
        HINT_TRANSFORM,
        HINT_SCALE = 4,
        HINT_TRANSFORM_AND_SCALE = HINT_TRANSFORM | HINT_SCALE,
        HINT_FLIP = 8
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkxAttribute))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                "n == sizeof(hkxAttribute)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Attributes/hkxAttribute.h", 20))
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
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkxAttribute));
        }
    }

    hkxAttribute();
    explicit hkxAttribute(hkFinishLoadedObjectFlag flag);
    void setValue(hkReferencedObject * object, hkClass const * klass);

    hkStringPtr m_name;
    hkRefVariant m_value;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXATTRIBUTE_H__

