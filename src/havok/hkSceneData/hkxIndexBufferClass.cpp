#include "havok/hkSceneData/hkxIndexBufferClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const IndexTypeItems[] =
{
    { hkxIndexBuffer::INDEX_TYPE_INVALID, "INDEX_TYPE_INVALID" },
    { hkxIndexBuffer::INDEX_TYPE_TRI_LIST, "INDEX_TYPE_TRI_LIST" },
    { hkxIndexBuffer::INDEX_TYPE_TRI_STRIP, "INDEX_TYPE_TRI_STRIP" },
    { hkxIndexBuffer::INDEX_TYPE_TRI_FAN, "INDEX_TYPE_TRI_FAN" },
    { hkxIndexBuffer::INDEX_TYPE_MAX_ID, "INDEX_TYPE_MAX_ID" }
};

static hkInternalClassEnum const hkxIndexBufferEnums[] =
{
    { "IndexType", IndexTypeItems, 5, 0, 0 }
};

hkClassEnum const * hkxIndexBufferIndexTypeEnum = reinterpret_cast<hkClassEnum const *>(hkxIndexBufferEnums);

static hkInternalClassMember hkxIndexBufferClass_Members[] =
{
    { "indexType", 0, hkxIndexBufferIndexTypeEnum, 24, 3, 0, 0, offsetof(hkxIndexBuffer, m_indexType), 0 },
    { "indices16", 0, 0, 22, 6, 0, 0, offsetof(hkxIndexBuffer, m_indices16), 0 },
    { "indices32", 0, 0, 22, 8, 0, 0, offsetof(hkxIndexBuffer, m_indices32), 0 },
    { "vertexBaseOffset", 0, 0, 8, 0, 0, 0, offsetof(hkxIndexBuffer, m_vertexBaseOffset), 0 },
    { "length", 0, 0, 8, 0, 0, 0, offsetof(hkxIndexBuffer, m_length), 0 }
};

hkClass const hkxIndexBufferClass(
    "hkxIndexBuffer", &hkReferencedObjectClass, sizeof(hkxIndexBuffer), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkxIndexBufferEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkxIndexBufferClass_Members), 5,
    0, 0, 0, 1);

hkClass const & hkxIndexBuffer::staticClass()
{
    return hkxIndexBufferClass;
}

void finishLoadedObjecthkxIndexBuffer(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxIndexBuffer(flag);
}

void cleanupLoadedObjecthkxIndexBuffer(void * object)
{
    static_cast<hkxIndexBuffer *>(object)->~hkxIndexBuffer();
}

void const * getVtablehkxIndexBuffer()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxIndexBuffer)];
    } storage;
    new (storage.bytes) hkxIndexBuffer(flag);
    return storage.vtable;
}

hkTypeInfo const hkxIndexBufferTypeInfo("hkxIndexBuffer", finishLoadedObjecthkxIndexBuffer, cleanupLoadedObjecthkxIndexBuffer, getVtablehkxIndexBuffer());
