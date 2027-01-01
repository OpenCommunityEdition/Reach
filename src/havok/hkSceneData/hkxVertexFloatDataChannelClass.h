#pragma once
#ifndef __HKXVERTEXFLOATDATACHANNELCLASS_H__
#define __HKXVERTEXFLOATDATACHANNELCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkClassEnum.h"

class hkxVertexFloatDataChannel : public hkReferencedObject
{
public:
    enum VertexFloatDimensions
    {
        FLOAT,
        DISTANCE,
        ANGLE
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxVertexFloatDataChannel * object = static_cast<hkxVertexFloatDataChannel *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxVertexFloatDataChannel(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_perVertexFloats(flag)
    {
    }

    hkArray<float> m_perVertexFloats;
    hkEnum<VertexFloatDimensions, unsigned char> m_dimensions;
};

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkxVertexFloatDataChannelClass;
extern hkTypeInfo const hkxVertexFloatDataChannelTypeInfo;
extern hkClassEnum const * hkxVertexFloatDataChannelVertexFloatDimensionsEnum;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXVERTEXFLOATDATACHANNELCLASS_H__

