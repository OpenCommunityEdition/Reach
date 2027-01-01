#pragma once
#ifndef __HKXINDEXBUFFER_H__
#define __HKXINDEXBUFFER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayUtil.h"

#ifndef HK_USHORT_IS_POD
template<>
struct hkIsPodType<unsigned short> : public hkTraitBool<true>
{
};
#endif

#ifndef HK_UINT_IS_POD
template<>
struct hkIsPodType<unsigned int> : public hkTraitBool<true>
{
};
#endif

class hkxIndexBuffer : public hkReferencedObject
{
public:
    enum IndexType
    {
        INDEX_TYPE_INVALID,
        INDEX_TYPE_TRI_LIST,
        INDEX_TYPE_TRI_STRIP,
        INDEX_TYPE_TRI_FAN,
        INDEX_TYPE_MAX_ID
    };

    int getNumTriangles() const;
    bool getTriangleIndices(unsigned int triangle, unsigned int & a, unsigned int & b, unsigned int & c);

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxIndexBuffer * buffer = static_cast<hkxIndexBuffer *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, buffer->m_memSizeAndFlags);
    }

    explicit hkxIndexBuffer(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_indices16(flag), m_indices32(flag)
    {
    }

    hkEnum<IndexType, signed char> m_indexType;
    hkArray<unsigned short> m_indices16;
    hkArray<unsigned int> m_indices32;
    unsigned int m_vertexBaseOffset;
    unsigned int m_length;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXINDEXBUFFER_H__

