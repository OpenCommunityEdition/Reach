#pragma once
#ifndef __HKPSERIALIZEDDISPLAYRBTRANSFORMS_H__
#define __HKPSERIALIZEDDISPLAYRBTRANSFORMS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkTransform.h"

/* ---------- constants */

/* ---------- definitions */

class hkpRigidBody;

class hkpSerializedDisplayRbTransforms : public hkReferencedObject
{
public:
    struct DisplayTransformPair
    {
        static hkClass const & staticClass();

        hkpRigidBody * m_rb;
        hkTransform m_localToDisplay;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpSerializedDisplayRbTransforms(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_transforms(flag)
    {
    }

    virtual ~hkpSerializedDisplayRbTransforms();

    hkArray<DisplayTransformPair> m_transforms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSERIALIZEDDISPLAYRBTRANSFORMS_H__

