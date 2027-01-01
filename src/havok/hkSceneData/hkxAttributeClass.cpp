#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxAttributeClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const HintItems[] =
{
    { hkxAttribute::HINT_NONE, "HINT_NONE" },
    { hkxAttribute::HINT_IGNORE, "HINT_IGNORE" },
    { hkxAttribute::HINT_TRANSFORM, "HINT_TRANSFORM" },
    { hkxAttribute::HINT_SCALE, "HINT_SCALE" },
    { hkxAttribute::HINT_TRANSFORM_AND_SCALE, "HINT_TRANSFORM_AND_SCALE" },
    { hkxAttribute::HINT_FLIP, "HINT_FLIP" }
};

static hkInternalClassEnum const hkxAttributeEnums[] =
{
    { "Hint", HintItems, 6, 0, 0 }
};

hkClassEnum const * hkxAttributeHintEnum = reinterpret_cast<hkClassEnum const *>(hkxAttributeEnums);

static hkInternalClassMember const hkxAttributeClass_Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxAttribute, m_name), 0 },
    { "value", &hkReferencedObjectClass, 0, 20, 25, 0, 0, offsetof(hkxAttribute, m_value), 0 }
};

hkClass const hkxAttributeClass(
    "hkxAttribute", 0, sizeof(hkxAttribute), 0, 0, reinterpret_cast<hkClassEnum const *>(hkxAttributeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkxAttributeClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkxAttribute::staticClass()
{
    return hkxAttributeClass;
}

void finishLoadedObjecthkxAttribute(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxAttribute(flag);
}

void cleanupLoadedObjecthkxAttribute(void * object)
{
    static_cast<hkxAttribute *>(object)->~hkxAttribute();
}

hkTypeInfo const hkxAttributeTypeInfo("hkxAttribute", finishLoadedObjecthkxAttribute, cleanupLoadedObjecthkxAttribute, 0);
