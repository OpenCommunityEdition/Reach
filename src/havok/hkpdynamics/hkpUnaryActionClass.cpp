#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkbase/hkAttributes.h"
#include "havok/hkpdynamics/hkpUnaryAction.h"
#include <stddef.h>

extern hkClass const hkpEntityClass;
extern hkClass const hkLinkAttributeClass;

static hkLinkAttribute const hkpUnaryAction_entity_hkLink = { hkLinkAttribute::PARENT_NAME };

static hkCustomAttributes::Attribute const entityAttributes[] =
{
    { "hk.Link", &hkpUnaryAction_entity_hkLink, &hkLinkAttributeClass },
};

static hkCustomAttributes const entity = { entityAttributes, 1 };

hkInternalClassMember const hkpUnaryAction::Members[] =
{
    { "entity", &hkpEntityClass, 0, 20, 25, 0, 0, offsetof(hkpUnaryAction, m_entity), &entity },
};

hkClass const hkpUnaryActionClass(
    "hkpUnaryAction", &hkpActionClass, sizeof(hkpUnaryAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpUnaryAction::Members), 1, 0, 0, 0, 0);
