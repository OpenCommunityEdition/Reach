#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxAttributeGroupClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxAttributeGroupClass_Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxAttributeGroup, m_name), 0 },
    { "attributes", &hkxAttributeClass, 0, 22, 25, 0, 0, offsetof(hkxAttributeGroup, m_attributes), 0 }
};

hkClass const hkxAttributeGroupClass(
    "hkxAttributeGroup", 0, sizeof(hkxAttributeGroup), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxAttributeGroupClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkxAttributeGroup::staticClass()
{
    return hkxAttributeGroupClass;
}

void finishLoadedObjecthkxAttributeGroup(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxAttributeGroup(flag);
}

void cleanupLoadedObjecthkxAttributeGroup(void * object)
{
    static_cast<hkxAttributeGroup *>(object)->~hkxAttributeGroup();
}

hkTypeInfo const hkxAttributeGroupTypeInfo("hkxAttributeGroup", finishLoadedObjecthkxAttributeGroup, cleanupLoadedObjecthkxAttributeGroup, 0);
