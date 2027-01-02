#pragma once
#ifndef __HKDISPLAYSERIALIZEOSTREAM_H__
#define __HKDISPLAYSERIALIZEOSTREAM_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkGeometryClass.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkOArchive.h"

class hkVector4;
class hkTransform;
class hkDisplayGeometry;

class hkDisplaySerializeOStream : public hkOArchive
{
public:
    explicit hkDisplaySerializeOStream(hkArray<char> & buffer);
    explicit hkDisplaySerializeOStream(hkStreamWriter * stream);
    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }


    static void operator delete(void * pointer);
    static unsigned int computeBytesRequired(hkGeometry const & geometry);
    void writeTriangle(hkGeometry::Triangle const & triangle);
    void writeGeometry(hkGeometry const & geometry);
    static unsigned int computeBytesRequired(hkDisplayGeometry * geometry);
    void writeDisplayGeometry(hkDisplayGeometry * geometry);
    void writeQuadVector4(hkVector4 const & vector);
    void writeTransform(hkTransform const & transform);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYSERIALIZEOSTREAM_H__

