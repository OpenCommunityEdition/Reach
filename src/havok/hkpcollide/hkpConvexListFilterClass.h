#pragma once
#ifndef __HKPCONVEXLISTFILTERCLASS_H__
#define __HKPCONVEXLISTFILTERCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpCdBody;
struct hkpCollisionInput;

class hkpConvexListFilter : public hkReferencedObject
{
public:
    enum ConvexListCollisionType
    {
        TREAT_CONVEX_LIST_AS_NORMAL,
        TREAT_CONVEX_LIST_AS_LIST,
        TREAT_CONVEX_LIST_AS_CONVEX
    };

protected:
    hkpConvexListFilter() {}
public:
    explicit hkpConvexListFilter(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void * operator new(unsigned int nbytes)
    {
        extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkpConvexListFilter * obj = static_cast<hkpConvexListFilter *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
        obj->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return obj;
    }
    static void operator delete(void * object)
    {
        hkReferencedObject * referenced = static_cast<hkReferencedObject *>(object);
        hkMemoryRouter::getInstance().heap().blockFree(object, referenced->m_memSizeAndFlags);
    }

    virtual ConvexListCollisionType getConvexListCollisionType(hkpCdBody const & a, hkpCdBody const & b,
        hkpCollisionInput const & input) const = 0;
};

extern hkClass const hkpConvexListFilterClass;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXLISTFILTERCLASS_H__

