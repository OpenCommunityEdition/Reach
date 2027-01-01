#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxMeshSectionClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxMeshSectionClass_Members[] =
{
    { "vertexBuffer", &hkxVertexBufferClass, 0, 20, 25, 0, 0, offsetof(hkxMeshSection, m_vertexBuffer), 0 },
    { "indexBuffers", &hkxIndexBufferClass, 0, 22, 20, 0, 0, offsetof(hkxMeshSection, m_indexBuffers), 0 },
    { "material", &hkxMaterialClass, 0, 20, 25, 0, 0, offsetof(hkxMeshSection, m_material), 0 },
    { "userChannels", &hkReferencedObjectClass, 0, 22, 20, 0, 0, offsetof(hkxMeshSection, m_userChannels), 0 }
};

hkClass const hkxMeshSectionClass(
    "hkxMeshSection", &hkReferencedObjectClass, sizeof(hkxMeshSection), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxMeshSectionClass_Members), 4,
    0, 0, 0, 1);

hkClass const & hkxMeshSection::staticClass()
{
    return hkxMeshSectionClass;
}

void finishLoadedObjecthkxMeshSection(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxMeshSection(flag);
}

void cleanupLoadedObjecthkxMeshSection(void * object)
{
    static_cast<hkxMeshSection *>(object)->~hkxMeshSection();
}

void const * getVtablehkxMeshSection()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxMeshSection)];
    } storage;
    new (storage.bytes) hkxMeshSection(flag);
    return storage.vtable;
}

hkTypeInfo const hkxMeshSectionTypeInfo("hkxMeshSection", finishLoadedObjecthkxMeshSection, cleanupLoadedObjecthkxMeshSection, getVtablehkxMeshSection());
