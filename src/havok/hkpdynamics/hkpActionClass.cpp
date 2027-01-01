#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkbase/hkAttributes.h"
#include "havok/hkpdynamics/hkpActionClass.h"
#include <stddef.h>

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkModelerNodeTypeAttributeClass;

static hkModelerNodeTypeAttribute const hkpAction_hkModelerNodeType = { hkModelerNodeTypeAttribute::LOCATOR };

static hkCustomAttributes::Attribute const actionAttributes[] =
{
    { "hk.ModelerNodeType", &hkpAction_hkModelerNodeType, &hkModelerNodeTypeAttributeClass }
};

static hkCustomAttributes const attributes = { actionAttributes, 1 };

hkInternalClassMember const hkpAction::Members[] =
{
    { "world", 0, 0, 20, 0, 0, 1024, offsetof(hkpAction, m_world), 0 },
    { "island", 0, 0, 20, 0, 0, 1024, offsetof(hkpAction, m_island), 0 },
    { "userData", 0, 0, 30, 0, 0, 0, offsetof(hkpAction, m_userData), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkpAction, m_name), 0 }
};

hkClass const hkpActionClass(
    "hkpAction", &hkReferencedObjectClass, sizeof(hkpAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpAction::Members), 4, 0, &attributes, 0, 0);
