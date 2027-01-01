#pragma once
#ifndef __HKROOTLEVELCONTAINERCLASS_H__
#define __HKROOTLEVELCONTAINERCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkRefVariant.h"
#include "havok/hkbase/hkStringPtr.h"

/* ---------- constants */

/* ---------- definitions */

class hkRootLevelContainer
{
public:
    class NamedVariant
    {
    public:
        static hkClass const & staticClass();
        static hkInternalClassMember const Members[];

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(NamedVariant) && hkSingleton<hkError>::getInstance().message(
                    hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkRootLevelContainer::NamedVariant)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Serialize/Util/hkRootLevelContainer.h", 46))
            {
                __debugbreak();
            }
            return storage;
        }

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(NamedVariant));
            }
        }

        explicit NamedVariant(hkFinishLoadedObjectFlag flag);
        ~NamedVariant();

        hkStringPtr m_name;
        hkStringPtr m_className;
        hkRefVariant m_variant;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkRootLevelContainer) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkRootLevelContainer)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Serialize/Util/hkRootLevelContainer.h", 21))
        {
            __debugbreak();
        }
        return storage;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkRootLevelContainer));
        }
    }

    explicit hkRootLevelContainer(hkFinishLoadedObjectFlag flag);
    ~hkRootLevelContainer();

    hkArray<NamedVariant> m_namedVariants;
};


/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkRootLevelContainerNamedVariantClass;
extern hkTypeInfo const hkRootLevelContainerNamedVariantTypeInfo;
extern hkClass const hkRootLevelContainerClass;
extern hkTypeInfo const hkRootLevelContainerTypeInfo;

/* ---------- public code */

#endif // __HKROOTLEVELCONTAINERCLASS_H__

