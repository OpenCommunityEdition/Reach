#pragma once
#ifndef __HKXSPARSELYANIMATEDENUM_H__
#define __HKXSPARSELYANIMATEDENUM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkSceneData/hkxSparselyAnimatedIntClass.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkStringPtr.h"

#include "havok/hkbase/hkResult.h"

class hkxEnum : public hkReferencedObject
{
public:
    struct Item
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(Item))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(Item)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Attributes/hkxSparselyAnimatedEnum.h", 40))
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
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Item));
            }
        }

        explicit Item(hkFinishLoadedObjectFlag flag)
            : m_name(flag)
        {
        }

        int m_value;
        hkStringPtr m_name;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxEnum * object = static_cast<hkxEnum *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxEnum(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_items(flag)
    {
    }

    hkResult getNameOfValue(int value, char const ** name) const;
    hkResult getValueOfName(char const * name, int * value) const;

    hkArray<Item> m_items;
};

class hkxSparselyAnimatedEnum : public hkxSparselyAnimatedInt
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxSparselyAnimatedEnum * object = static_cast<hkxSparselyAnimatedEnum *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxSparselyAnimatedEnum(hkFinishLoadedObjectFlag flag)
        : hkxSparselyAnimatedInt(flag), m_enum(flag)
    {
    }

    hkRefPtr<hkxEnum> m_enum;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXSPARSELYANIMATEDENUM_H__

