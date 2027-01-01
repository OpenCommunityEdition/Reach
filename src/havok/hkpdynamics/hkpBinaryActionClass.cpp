#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkbase/hkAttributes.h"
#include "havok/hkpdynamics/hkpBinaryAction.h"
#include <stddef.h>

extern hkClass const hkpEntityClass;
extern hkClass const hkLinkAttributeClass;
extern hkClass const hkUiAttributeClass;

static hkLinkAttribute const hkpBinaryAction_entityA_hkLink = { hkLinkAttribute::PARENT_NAME };
static hkUiAttribute const hkpBinaryAction_entityA_hkUi = { false, hkUiAttribute::SHOW, "", "Attach to", "", false, false, false };

static hkCustomAttributes::Attribute const entityAAttributes[] =
{
    { "hk.Link", &hkpBinaryAction_entityA_hkLink, &hkLinkAttributeClass },
    { "hk.Ui", &hkpBinaryAction_entityA_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const entityA = { entityAAttributes, 2 };

static hkLinkAttribute const hkpBinaryAction_entityB_hkLink = { hkLinkAttribute::MESH };
static hkUiAttribute const hkpBinaryAction_entityB_hkUi = { true, hkUiAttribute::SHOW, "Other Body", "", "", true, false, false };

static hkCustomAttributes::Attribute const entityBAttributes[] =
{
    { "hk.Link", &hkpBinaryAction_entityB_hkLink, &hkLinkAttributeClass },
    { "hk.Ui", &hkpBinaryAction_entityB_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const entityB = { entityBAttributes, 2 };

hkInternalClassMember const hkpBinaryAction::Members[] =
{
    { "entityA", &hkpEntityClass, 0, 20, 25, 0, 0, offsetof(hkpBinaryAction, m_entityA), &entityA },
    { "entityB", &hkpEntityClass, 0, 20, 25, 0, 0, offsetof(hkpBinaryAction, m_entityB), &entityB },
};

hkClass const hkpBinaryActionClass(
    "hkpBinaryAction", &hkpActionClass, sizeof(hkpBinaryAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBinaryAction::Members), 2, 0, 0, 0, 0);
