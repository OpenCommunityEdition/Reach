#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxVertexFloatDataChannelClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const VertexFloatDimensionsItems[] =
{
    { hkxVertexFloatDataChannel::FLOAT, "FLOAT" },
    { hkxVertexFloatDataChannel::DISTANCE, "DISTANCE" },
    { hkxVertexFloatDataChannel::ANGLE, "ANGLE" }
};

static hkInternalClassEnum const hkxVertexFloatDataChannelEnums[] =
{
    { "VertexFloatDimensions", VertexFloatDimensionsItems, 3, 0, 0 }
};

hkClassEnum const * hkxVertexFloatDataChannelVertexFloatDimensionsEnum = reinterpret_cast<hkClassEnum const *>(hkxVertexFloatDataChannelEnums);

static hkInternalClassMember hkxVertexFloatDataChannelClass_Members[] =
{
    { "perVertexFloats", 0, 0, 22, 11, 0, 0, offsetof(hkxVertexFloatDataChannel, m_perVertexFloats), 0 },
    { "dimensions", 0, hkxVertexFloatDataChannelVertexFloatDimensionsEnum, 24, 4, 0, 0, offsetof(hkxVertexFloatDataChannel, m_dimensions), 0 }
};

hkClass const hkxVertexFloatDataChannelClass(
    "hkxVertexFloatDataChannel", &hkReferencedObjectClass, sizeof(hkxVertexFloatDataChannel), 0, 0, reinterpret_cast<hkClassEnum const *>(hkxVertexFloatDataChannelEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkxVertexFloatDataChannelClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkxVertexFloatDataChannel::staticClass()
{
    return hkxVertexFloatDataChannelClass;
}

void finishLoadedObjecthkxVertexFloatDataChannel(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxVertexFloatDataChannel(flag);
}

void cleanupLoadedObjecthkxVertexFloatDataChannel(void * object)
{
    static_cast<hkxVertexFloatDataChannel *>(object)->~hkxVertexFloatDataChannel();
}

void const * getVtablehkxVertexFloatDataChannel()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxVertexFloatDataChannel)];
    } storage;
    new (storage.bytes) hkxVertexFloatDataChannel(flag);
    return storage.vtable;
}

hkTypeInfo const hkxVertexFloatDataChannelTypeInfo("hkxVertexFloatDataChannel", finishLoadedObjecthkxVertexFloatDataChannel, cleanupLoadedObjecthkxVertexFloatDataChannel, getVtablehkxVertexFloatDataChannel());
