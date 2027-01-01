#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkbase/hkCustomAttributesClass.h"
#include <stddef.h>

static hkInternalClassMember const hkCustomAttributesAttributeClass_Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkCustomAttributes::Attribute, name), 0 },
    { "value", 0, 0, 28, 0, 0, 0, offsetof(hkCustomAttributes::Attribute, object), 0 }
};

hkClass const hkCustomAttributesAttributeClass(
    "hkCustomAttributesAttribute", 0, sizeof(hkCustomAttributes::Attribute), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkCustomAttributesAttributeClass_Members), 2, 0, 0, 0, 0);

hkClass const & hkCustomAttributes::Attribute::staticClass()
{
    return hkCustomAttributesAttributeClass;
}

void cleanupLoadedObjecthkCustomAttributesAttribute(void * object)
{
    static_cast<hkCustomAttributes::Attribute *>(object)->~Attribute();
}

hkTypeInfo const hkCustomAttributesAttributeTypeInfo("hkCustomAttributesAttribute", 0, cleanupLoadedObjecthkCustomAttributesAttribute, 0);

hkInternalClassMember const hkCustomAttributes::Members[] =
{
    { "attributes", &hkCustomAttributesAttributeClass, 0, 26, 25, 0, 0, offsetof(hkCustomAttributes, m_attributes), 0 }
};

hkClass const hkCustomAttributesClass(
    "hkCustomAttributes", 0, sizeof(hkCustomAttributes), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkCustomAttributes::Members), 1, 0, 0, 0, 0);

hkClass const & hkCustomAttributes::staticClass()
{
    return hkCustomAttributesClass;
}

void cleanupLoadedObjecthkCustomAttributes(void * object)
{
    static_cast<hkCustomAttributes *>(object)->~hkCustomAttributes();
}

hkTypeInfo const hkCustomAttributesTypeInfo("hkCustomAttributes", 0, cleanupLoadedObjecthkCustomAttributes, 0);
