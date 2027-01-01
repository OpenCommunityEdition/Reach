#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxMeshClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxMeshUserChannelInfoClass_Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxMesh::UserChannelInfo, m_name), 0 },
    { "className", 0, 0, 33, 0, 0, 0, offsetof(hkxMesh::UserChannelInfo, m_className), 0 }
};

hkClass const hkxMeshUserChannelInfoClass(
    "hkxMeshUserChannelInfo", &hkxAttributeHolderClass, sizeof(hkxMesh::UserChannelInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxMeshUserChannelInfoClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkxMesh::UserChannelInfo::staticClass()
{
    return hkxMeshUserChannelInfoClass;
}

void finishLoadedObjecthkxMeshUserChannelInfo(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxMesh::UserChannelInfo(flag);
}

void cleanupLoadedObjecthkxMeshUserChannelInfo(void * object)
{
    static_cast<hkxMesh::UserChannelInfo *>(object)->~UserChannelInfo();
}

void const * getVtablehkxMeshUserChannelInfo()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxMesh::UserChannelInfo)];
    } storage;
    new (storage.bytes) hkxMesh::UserChannelInfo(flag);
    return storage.vtable;
}

hkTypeInfo const hkxMeshUserChannelInfoTypeInfo("hkxMeshUserChannelInfo", finishLoadedObjecthkxMeshUserChannelInfo, cleanupLoadedObjecthkxMeshUserChannelInfo, getVtablehkxMeshUserChannelInfo());

static hkInternalClassMember const hkxMeshClass_Members[] =
{
    { "sections", &hkxMeshSectionClass, 0, 22, 20, 0, 0, offsetof(hkxMesh, m_sections), 0 },
    { "userChannelInfos", &hkxMeshUserChannelInfoClass, 0, 22, 20, 0, 0, offsetof(hkxMesh, m_userChannelInfos), 0 }
};

hkClass const hkxMeshClass(
    "hkxMesh", &hkReferencedObjectClass, sizeof(hkxMesh), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxMeshClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkxMesh::staticClass()
{
    return hkxMeshClass;
}

void finishLoadedObjecthkxMesh(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxMesh(flag);
}

void cleanupLoadedObjecthkxMesh(void * object)
{
    static_cast<hkxMesh *>(object)->~hkxMesh();
}

void const * getVtablehkxMesh()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxMesh)];
    } storage;
    new (storage.bytes) hkxMesh(flag);
    return storage.vtable;
}

hkTypeInfo const hkxMeshTypeInfo("hkxMesh", finishLoadedObjecthkxMesh, cleanupLoadedObjecthkxMesh, getVtablehkxMesh());
