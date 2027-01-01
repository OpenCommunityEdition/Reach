#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkbase/hkAttributesClass.h"
#include <stddef.h>

static hkInternalClassMember const hkRangeRealAttributeClass_Members[] =
{
    { "absmin", 0, 0, 11, 0, 0, 0, offsetof(hkRangeRealAttribute, m_absmin), 0 },
    { "absmax", 0, 0, 11, 0, 0, 0, offsetof(hkRangeRealAttribute, m_absmax), 0 },
    { "softmin", 0, 0, 11, 0, 0, 0, offsetof(hkRangeRealAttribute, m_softmin), 0 },
    { "softmax", 0, 0, 11, 0, 0, 0, offsetof(hkRangeRealAttribute, m_softmax), 0 }
};

hkClass const hkRangeRealAttributeClass(
    "hkRangeRealAttribute", 0, sizeof(hkRangeRealAttribute), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkRangeRealAttributeClass_Members), 4, 0, 0, 0, 0);

hkClass const & hkRangeRealAttribute::staticClass()
{
    return hkRangeRealAttributeClass;
}

void cleanupLoadedObjecthkRangeRealAttribute(void * object)
{
    static_cast<hkRangeRealAttribute *>(object)->~hkRangeRealAttribute();
}

hkTypeInfo const hkRangeRealAttributeTypeInfo("hkRangeRealAttribute", 0, cleanupLoadedObjecthkRangeRealAttribute, 0);

static hkInternalClassMember const hkRangeInt32AttributeClass_Members[] =
{
    { "absmin", 0, 0, 7, 0, 0, 0, offsetof(hkRangeInt32Attribute, m_absmin), 0 },
    { "absmax", 0, 0, 7, 0, 0, 0, offsetof(hkRangeInt32Attribute, m_absmax), 0 },
    { "softmin", 0, 0, 7, 0, 0, 0, offsetof(hkRangeInt32Attribute, m_softmin), 0 },
    { "softmax", 0, 0, 7, 0, 0, 0, offsetof(hkRangeInt32Attribute, m_softmax), 0 }
};

hkClass const hkRangeInt32AttributeClass(
    "hkRangeInt32Attribute", 0, sizeof(hkRangeInt32Attribute), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkRangeInt32AttributeClass_Members), 4, 0, 0, 0, 0);

hkClass const & hkRangeInt32Attribute::staticClass()
{
    return hkRangeInt32AttributeClass;
}

void cleanupLoadedObjecthkRangeInt32Attribute(void * object)
{
    static_cast<hkRangeInt32Attribute *>(object)->~hkRangeInt32Attribute();
}

hkTypeInfo const hkRangeInt32AttributeTypeInfo("hkRangeInt32Attribute", 0, cleanupLoadedObjecthkRangeInt32Attribute, 0);

static hkInternalClassEnumItem const hkUiAttributeHideInModelerEnumItems[] =
{
    { hkUiAttribute::NONE, "NONE" },
    { hkUiAttribute::MAX, "MAX" },
    { hkUiAttribute::MAYA, "MAYA" }
};

static hkInternalClassEnum const hkUiAttributeEnums[] =
{
    { "HideInModeler", hkUiAttributeHideInModelerEnumItems, 3, 0, 0 }
};

hkClassEnum const * hkUiAttributeHideInModelerEnum = reinterpret_cast<hkClassEnum const *>(hkUiAttributeEnums);

// The version 2 reflection names differ from the legacy field names at offsets 12 through 18.
static hkInternalClassMember const hkUiAttributeClass_Members[] =
{
    { "visible", 0, 0, 1, 0, 0, 0, offsetof(hkUiAttribute, m_visible), 0 },
    { "hideInModeler", 0, hkUiAttributeHideInModelerEnum, 24, 3, 0, 0, offsetof(hkUiAttribute, m_hideInModeler), 0 },
    { "label", 0, 0, 29, 0, 0, 0, offsetof(hkUiAttribute, m_label), 0 },
    { "group", 0, 0, 29, 0, 0, 0, offsetof(hkUiAttribute, m_group), 0 },
    { "hideBaseClassMembers", 0, 0, 29, 0, 0, 0, offsetof(hkUiAttribute, m_tooltip), 0 },
    { "endGroup", 0, 0, 1, 0, 0, 0, offsetof(hkUiAttribute, m_hideBaseClassMembers), 0 },
    { "endGroup2", 0, 0, 1, 0, 0, 0, offsetof(hkUiAttribute, m_enable), 0 },
    { "advanced", 0, 0, 1, 0, 0, 0, offsetof(hkUiAttribute, m_update), 0 }
};

hkClass const hkUiAttributeClass(
    "hkUiAttribute", 0, sizeof(hkUiAttribute), 0, 0, reinterpret_cast<hkClassEnum const *>(hkUiAttributeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkUiAttributeClass_Members), 8, 0, 0, 0, 2);

hkClass const & hkUiAttribute::staticClass()
{
    return hkUiAttributeClass;
}

void cleanupLoadedObjecthkUiAttribute(void * object)
{
    static_cast<hkUiAttribute *>(object)->~hkUiAttribute();
}

hkTypeInfo const hkUiAttributeTypeInfo("hkUiAttribute", 0, cleanupLoadedObjecthkUiAttribute, 0);

static hkInternalClassEnumItem const hkGizmoAttributeGizmoTypeEnumItems[] =
{
    { hkGizmoAttribute::POINT, "POINT" },
    { hkGizmoAttribute::SPHERE, "SPHERE" },
    { hkGizmoAttribute::PLANE, "PLANE" },
    { hkGizmoAttribute::ARROW, "ARROW" }
};

static hkInternalClassEnum const hkGizmoAttributeEnums[] =
{
    { "GizmoType", hkGizmoAttributeGizmoTypeEnumItems, 4, 0, 0 }
};

hkClassEnum const * hkGizmoAttributeGizmoTypeEnum = reinterpret_cast<hkClassEnum const *>(hkGizmoAttributeEnums);

static hkInternalClassMember const hkGizmoAttributeClass_Members[] =
{
    { "visible", 0, 0, 1, 0, 0, 0, offsetof(hkGizmoAttribute, m_visible), 0 },
    { "label", 0, 0, 29, 0, 0, 0, offsetof(hkGizmoAttribute, m_label), 0 },
    { "type", 0, hkGizmoAttributeGizmoTypeEnum, 24, 3, 0, 0, offsetof(hkGizmoAttribute, m_type), 0 }
};

hkClass const hkGizmoAttributeClass(
    "hkGizmoAttribute", 0, sizeof(hkGizmoAttribute), 0, 0, reinterpret_cast<hkClassEnum const *>(hkGizmoAttributeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkGizmoAttributeClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkGizmoAttribute::staticClass()
{
    return hkGizmoAttributeClass;
}

void cleanupLoadedObjecthkGizmoAttribute(void * object)
{
    static_cast<hkGizmoAttribute *>(object)->~hkGizmoAttribute();
}

hkTypeInfo const hkGizmoAttributeTypeInfo("hkGizmoAttribute", 0, cleanupLoadedObjecthkGizmoAttribute, 0);

static hkInternalClassEnumItem const hkModelerNodeTypeAttributeModelerTypeEnumItems[] =
{
    { hkModelerNodeTypeAttribute::DEFAULT, "DEFAULT" },
    { hkModelerNodeTypeAttribute::LOCATOR, "LOCATOR" }
};

static hkInternalClassEnum const hkModelerNodeTypeAttributeEnums[] =
{
    { "ModelerType", hkModelerNodeTypeAttributeModelerTypeEnumItems, 2, 0, 0 }
};

hkClassEnum const * hkModelerNodeTypeAttributeModelerTypeEnum = reinterpret_cast<hkClassEnum const *>(hkModelerNodeTypeAttributeEnums);

static hkInternalClassMember const hkModelerNodeTypeAttributeClass_Members[] =
{
    { "type", 0, hkModelerNodeTypeAttributeModelerTypeEnum, 24, 3, 0, 0, offsetof(hkModelerNodeTypeAttribute, m_type), 0 }
};

hkClass const hkModelerNodeTypeAttributeClass(
    "hkModelerNodeTypeAttribute", 0, sizeof(hkModelerNodeTypeAttribute), 0, 0, reinterpret_cast<hkClassEnum const *>(hkModelerNodeTypeAttributeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkModelerNodeTypeAttributeClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkModelerNodeTypeAttribute::staticClass()
{
    return hkModelerNodeTypeAttributeClass;
}

void cleanupLoadedObjecthkModelerNodeTypeAttribute(void * object)
{
    static_cast<hkModelerNodeTypeAttribute *>(object)->~hkModelerNodeTypeAttribute();
}

hkTypeInfo const hkModelerNodeTypeAttributeTypeInfo("hkModelerNodeTypeAttribute", 0, cleanupLoadedObjecthkModelerNodeTypeAttribute, 0);

static hkInternalClassEnumItem const hkLinkAttributeLinkEnumItems[] =
{
    { hkLinkAttribute::NONE, "NONE" },
    { hkLinkAttribute::DIRECT_LINK, "DIRECT_LINK" },
    { hkLinkAttribute::CHILD, "CHILD" },
    { hkLinkAttribute::MESH, "MESH" },
    { hkLinkAttribute::PARENT_NAME, "PARENT_NAME" }
};

static hkInternalClassEnum const hkLinkAttributeEnums[] =
{
    { "Link", hkLinkAttributeLinkEnumItems, 5, 0, 0 }
};

hkClassEnum const * hkLinkAttributeLinkEnum = reinterpret_cast<hkClassEnum const *>(hkLinkAttributeEnums);

static hkInternalClassMember const hkLinkAttributeClass_Members[] =
{
    { "type", 0, hkLinkAttributeLinkEnum, 24, 3, 0, 0, offsetof(hkLinkAttribute, m_type), 0 }
};

hkClass const hkLinkAttributeClass(
    "hkLinkAttribute", 0, sizeof(hkLinkAttribute), 0, 0, reinterpret_cast<hkClassEnum const *>(hkLinkAttributeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkLinkAttributeClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkLinkAttribute::staticClass()
{
    return hkLinkAttributeClass;
}

void cleanupLoadedObjecthkLinkAttribute(void * object)
{
    static_cast<hkLinkAttribute *>(object)->~hkLinkAttribute();
}

hkTypeInfo const hkLinkAttributeTypeInfo("hkLinkAttribute", 0, cleanupLoadedObjecthkLinkAttribute, 0);

static hkInternalClassEnumItem const hkSemanticsAttributeSemanticsEnumItems[] =
{
    { hkSemanticsAttribute::UNKNOWN, "UNKNOWN" },
    { hkSemanticsAttribute::DISTANCE, "DISTANCE" },
    { hkSemanticsAttribute::ANGLE, "ANGLE" },
    { hkSemanticsAttribute::NORMAL, "NORMAL" },
    { hkSemanticsAttribute::POSITION, "POSITION" }
};

static hkInternalClassEnum const hkSemanticsAttributeEnums[] =
{
    { "Semantics", hkSemanticsAttributeSemanticsEnumItems, 5, 0, 0 }
};

hkClassEnum const * hkSemanticsAttributeSemanticsEnum = reinterpret_cast<hkClassEnum const *>(hkSemanticsAttributeEnums);

static hkInternalClassMember const hkSemanticsAttributeClass_Members[] =
{
    { "type", 0, hkSemanticsAttributeSemanticsEnum, 24, 3, 0, 0, offsetof(hkSemanticsAttribute, m_type), 0 }
};

hkClass const hkSemanticsAttributeClass(
    "hkSemanticsAttribute", 0, sizeof(hkSemanticsAttribute), 0, 0, reinterpret_cast<hkClassEnum const *>(hkSemanticsAttributeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkSemanticsAttributeClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkSemanticsAttribute::staticClass()
{
    return hkSemanticsAttributeClass;
}

void cleanupLoadedObjecthkSemanticsAttribute(void * object)
{
    static_cast<hkSemanticsAttribute *>(object)->~hkSemanticsAttribute();
}

hkTypeInfo const hkSemanticsAttributeTypeInfo("hkSemanticsAttribute", 0, cleanupLoadedObjecthkSemanticsAttribute, 0);

static hkInternalClassMember const hkDescriptionAttributeClass_Members[] =
{
    { "string", 0, 0, 29, 0, 0, 0, offsetof(hkDescriptionAttribute, m_string), 0 }
};

hkClass const hkDescriptionAttributeClass(
    "hkDescriptionAttribute", 0, sizeof(hkDescriptionAttribute), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkDescriptionAttributeClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkDescriptionAttribute::staticClass()
{
    return hkDescriptionAttributeClass;
}

void cleanupLoadedObjecthkDescriptionAttribute(void * object)
{
    static_cast<hkDescriptionAttribute *>(object)->~hkDescriptionAttribute();
}

hkTypeInfo const hkDescriptionAttributeTypeInfo("hkDescriptionAttribute", 0, cleanupLoadedObjecthkDescriptionAttribute, 0);

static hkInternalClassEnumItem const hkArrayTypeAttributeArrayTypeEnumItems[] =
{
    { hkArrayTypeAttribute::NONE, "NONE" },
    { hkArrayTypeAttribute::POINTSOUP, "POINTSOUP" },
    { hkArrayTypeAttribute::ENTITIES, "ENTITIES" }
};

static hkInternalClassEnum const hkArrayTypeAttributeEnums[] =
{
    { "ArrayType", hkArrayTypeAttributeArrayTypeEnumItems, 3, 0, 0 }
};

hkClassEnum const * hkArrayTypeAttributeArrayTypeEnum = reinterpret_cast<hkClassEnum const *>(hkArrayTypeAttributeEnums);

static hkInternalClassMember const hkArrayTypeAttributeClass_Members[] =
{
    { "type", 0, hkArrayTypeAttributeArrayTypeEnum, 24, 3, 0, 0, offsetof(hkArrayTypeAttribute, m_type), 0 }
};

hkClass const hkArrayTypeAttributeClass(
    "hkArrayTypeAttribute", 0, sizeof(hkArrayTypeAttribute), 0, 0, reinterpret_cast<hkClassEnum const *>(hkArrayTypeAttributeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkArrayTypeAttributeClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkArrayTypeAttribute::staticClass()
{
    return hkArrayTypeAttributeClass;
}

void cleanupLoadedObjecthkArrayTypeAttribute(void * object)
{
    static_cast<hkArrayTypeAttribute *>(object)->~hkArrayTypeAttribute();
}

hkTypeInfo const hkArrayTypeAttributeTypeInfo("hkArrayTypeAttribute", 0, cleanupLoadedObjecthkArrayTypeAttribute, 0);

static hkInternalClassMember const hkDataObjectTypeAttributeClass_Members[] =
{
    { "typeName", 0, 0, 29, 0, 0, 0, offsetof(hkDataObjectTypeAttribute, m_typeName), 0 }
};

hkClass const hkDataObjectTypeAttributeClass(
    "hkDataObjectTypeAttribute", 0, sizeof(hkDataObjectTypeAttribute), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkDataObjectTypeAttributeClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkDataObjectTypeAttribute::staticClass()
{
    return hkDataObjectTypeAttributeClass;
}

void cleanupLoadedObjecthkDataObjectTypeAttribute(void * object)
{
    static_cast<hkDataObjectTypeAttribute *>(object)->~hkDataObjectTypeAttribute();
}

hkTypeInfo const hkDataObjectTypeAttributeTypeInfo("hkDataObjectTypeAttribute", 0, cleanupLoadedObjecthkDataObjectTypeAttribute, 0);

static hkInternalClassMember const hkDocumentationAttributeClass_Members[] =
{
    { "docsSectionTag", 0, 0, 29, 0, 0, 0, offsetof(hkDocumentationAttribute, m_docsSectionTag), 0 }
};

hkClass const hkDocumentationAttributeClass(
    "hkDocumentationAttribute", 0, sizeof(hkDocumentationAttribute), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkDocumentationAttributeClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkDocumentationAttribute::staticClass()
{
    return hkDocumentationAttributeClass;
}

void cleanupLoadedObjecthkDocumentationAttribute(void * object)
{
    static_cast<hkDocumentationAttribute *>(object)->~hkDocumentationAttribute();
}

hkTypeInfo const hkDocumentationAttributeTypeInfo("hkDocumentationAttribute", 0, cleanupLoadedObjecthkDocumentationAttribute, 0);
