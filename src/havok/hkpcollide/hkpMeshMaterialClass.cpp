#include "havok/hkpcollide/hkpMeshMaterialClass.h"
#include <stddef.h>

static hkInternalClassMember const hkpMeshMaterialMembers[] =
{
    { "filterInfo", 0, 0, 8, 0, 0, 0, offsetof(hkpMeshMaterial, m_filterInfo), 0 },
};

hkClass const hkpMeshMaterialClass(
    "hkpMeshMaterial", 0, sizeof(hkpMeshMaterial), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMeshMaterialMembers),
    sizeof(hkpMeshMaterialMembers) / sizeof(hkpMeshMaterialMembers[0]), 0, 0, 0, 0);

hkClass const & hkpMeshMaterial::staticClass()
{
    return hkpMeshMaterialClass;
}

void cleanupLoadedObjecthkpMeshMaterial(void * object)
{
    static_cast<hkpMeshMaterial *>(object)->~hkpMeshMaterial();
}

hkTypeInfo const hkpMeshMaterialTypeInfo("hkpMeshMaterial", 0, cleanupLoadedObjecthkpMeshMaterial, 0);
