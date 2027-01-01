#pragma once
#ifndef __HKXANIMATEDQUATERNIONCLASS_H__
#define __HKXANIMATEDQUATERNIONCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkQuaternion.h"

template<>
struct hkIsPodType<hkQuaternion> : public hkTraitBool<true>
{
};

class hkxAnimatedQuaternion : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxAnimatedQuaternion * object = static_cast<hkxAnimatedQuaternion *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxAnimatedQuaternion(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_quaternions(flag)
    {
    }

    hkArray<hkQuaternion> m_quaternions;
};

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkxAnimatedQuaternionClass;
extern hkTypeInfo const hkxAnimatedQuaternionTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXANIMATEDQUATERNIONCLASS_H__

