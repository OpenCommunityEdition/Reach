#pragma once
#ifndef __HKDISPLAYSERIALIZEISTREAM_H__
#define __HKDISPLAYSERIALIZEISTREAM_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"

#include "havok/hkbase/hkIArchive.h"

/* ---------- constants */

/* ---------- definitions */

class hkVector4;

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    explicit hkDisplaySerializeIStream(hkStreamReader * stream);
    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }


    void readQuadVector4(hkVector4 & value);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYSERIALIZEISTREAM_H__

