#pragma once
#ifndef __HKXENVIRONMENT_H__
#define __HKXENVIRONMENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkStringPtr.h"

class hkxEnvironment : public hkReferencedObject
{
public:
    struct Variable
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkxEnvironment::Variable))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(hkxEnvironment::Variable)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Environment/hkxEnvironment.h", 63))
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
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Variable));
            }
        }

        explicit Variable(hkFinishLoadedObjectFlag flag)
            : m_name(flag), m_value(flag)
        {
        }

        hkStringPtr m_name;
        hkStringPtr m_value;
    };

    static hkInternalClassMember const Members[];

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxEnvironment * object = static_cast<hkxEnvironment *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxEnvironment(hkFinishLoadedObjectFlag flag);
    virtual ~hkxEnvironment();

    hkArray<Variable> m_variables;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXENVIRONMENT_H__

