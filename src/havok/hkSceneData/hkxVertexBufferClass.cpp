#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxVertexBufferClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxVertexBufferVertexDataClass_Members[] =
{
    { "vectorData", 0, 0, 22, 12, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_vectorData), 0 },
    { "floatData", 0, 0, 22, 11, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_floatData), 0 },
    { "uint32Data", 0, 0, 22, 8, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_uint32Data), 0 },
    { "uint16Data", 0, 0, 22, 6, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_uint16Data), 0 },
    { "uint8Data", 0, 0, 22, 4, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_uint8Data), 0 },
    { "numVerts", 0, 0, 8, 0, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_numVerts), 0 },
    { "vectorStride", 0, 0, 8, 0, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_vectorStride), 0 },
    { "floatStride", 0, 0, 8, 0, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_floatStride), 0 },
    { "uint32Stride", 0, 0, 8, 0, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_uint32Stride), 0 },
    { "uint16Stride", 0, 0, 8, 0, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_uint16Stride), 0 },
    { "uint8Stride", 0, 0, 8, 0, 0, 0, offsetof(hkxVertexBuffer::VertexData, m_uint8Stride), 0 }
};

hkClass const hkxVertexBufferVertexDataClass(
    "hkxVertexBufferVertexData", 0, sizeof(hkxVertexBuffer::VertexData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxVertexBufferVertexDataClass_Members), 11,
    0, 0, 0, 0);

hkClass const & hkxVertexBuffer::VertexData::staticClass()
{
    return hkxVertexBufferVertexDataClass;
}

void finishLoadedObjecthkxVertexBufferVertexData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxVertexBuffer::VertexData(flag);
}

void cleanupLoadedObjecthkxVertexBufferVertexData(void * object)
{
    static_cast<hkxVertexBuffer::VertexData *>(object)->~VertexData();
}

hkTypeInfo const hkxVertexBufferVertexDataTypeInfo("hkxVertexBufferVertexData", finishLoadedObjecthkxVertexBufferVertexData, cleanupLoadedObjecthkxVertexBufferVertexData, 0);

hkInternalClassMember const hkxVertexBuffer::Members[] =
{
    { "data", &hkxVertexBufferVertexDataClass, 0, 25, 0, 0, 0, offsetof(hkxVertexBuffer, m_data), 0 },
    { "desc", &hkxVertexDescriptionClass, 0, 25, 0, 0, 0, offsetof(hkxVertexBuffer, m_desc), 0 }
};

hkClass const hkxVertexBufferClass(
    "hkxVertexBuffer", &hkReferencedObjectClass, sizeof(hkxVertexBuffer), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxVertexBuffer::Members), 2,
    0, 0, 0, 1);

hkClass const & hkxVertexBuffer::staticClass()
{
    return hkxVertexBufferClass;
}

void finishLoadedObjecthkxVertexBuffer(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxVertexBuffer(flag);
}

void cleanupLoadedObjecthkxVertexBuffer(void * object)
{
    static_cast<hkxVertexBuffer *>(object)->~hkxVertexBuffer();
}

void const * getVtablehkxVertexBuffer()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxVertexBuffer)];
    } storage;
    new (storage.bytes) hkxVertexBuffer(flag);
    return storage.vtable;
}

hkTypeInfo const hkxVertexBufferTypeInfo("hkxVertexBuffer", finishLoadedObjecthkxVertexBuffer, cleanupLoadedObjecthkxVertexBuffer, getVtablehkxVertexBuffer());
