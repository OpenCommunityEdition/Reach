#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkputilities/hkpSpringActionClass.h"
#include <stddef.h>

static hkRangeRealAttribute const hkpSpringAction_positionAinA_hkRangeReal(-1000.0f, 1000.0f, -10.0f, 10.0f);
static hkUiAttribute const hkpSpringAction_positionAinA_hkUi = { true, hkUiAttribute::SHOW, "Pivot", "Pivot", "", false, false, false };
static hkSemanticsAttribute const hkpSpringAction_positionAinA_hkSemantics = { hkSemanticsAttribute::POSITION };

static hkCustomAttributes::Attribute const positionAinAAttributes[] =
{
    { "hk.RangeReal", &hkpSpringAction_positionAinA_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpSpringAction_positionAinA_hkUi, &hkUiAttributeClass },
    { "hk.Semantics", &hkpSpringAction_positionAinA_hkSemantics, &hkSemanticsAttributeClass },
};

static hkCustomAttributes const positionAinA = { positionAinAAttributes, 3 };

static hkRangeRealAttribute const hkpSpringAction_positionBinB_hkRangeReal(-1000.0f, 1000.0f, -10.0f, 10.0f);
static hkUiAttribute const hkpSpringAction_positionBinB_hkUi = { true, hkUiAttribute::SHOW, "Pivot On Other Body", "", "", true, false, false };
static hkSemanticsAttribute const hkpSpringAction_positionBinB_hkSemantics = { hkSemanticsAttribute::POSITION };

static hkCustomAttributes::Attribute const positionBinBAttributes[] =
{
    { "hk.RangeReal", &hkpSpringAction_positionBinB_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpSpringAction_positionBinB_hkUi, &hkUiAttributeClass },
    { "hk.Semantics", &hkpSpringAction_positionBinB_hkSemantics, &hkSemanticsAttributeClass },
};

static hkCustomAttributes const positionBinB = { positionBinBAttributes, 3 };

static hkRangeRealAttribute const hkpSpringAction_restLength_hkRangeReal(0.0f, 1000.0f, 0.1f, 10.0f);
static hkUiAttribute const hkpSpringAction_restLength_hkUi = { true, hkUiAttribute::SHOW, "Resting Length", "Constants", "", false, false, false };
static hkSemanticsAttribute const hkpSpringAction_restLength_hkSemantics = { hkSemanticsAttribute::DISTANCE };

static hkCustomAttributes::Attribute const restLengthAttributes[] =
{
    { "hk.RangeReal", &hkpSpringAction_restLength_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpSpringAction_restLength_hkUi, &hkUiAttributeClass },
    { "hk.Semantics", &hkpSpringAction_restLength_hkSemantics, &hkSemanticsAttributeClass },
};

static hkCustomAttributes const restLength = { restLengthAttributes, 3 };

static hkRangeRealAttribute const hkpSpringAction_strength_hkRangeReal(0.1f, 1000.0f, 0.1f, 1000.0f);
static hkUiAttribute const hkpSpringAction_strength_hkUi = { true, hkUiAttribute::SHOW, "", "", "", false, false, false };

static hkCustomAttributes::Attribute const strengthAttributes[] =
{
    { "hk.RangeReal", &hkpSpringAction_strength_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpSpringAction_strength_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const strength = { strengthAttributes, 2 };

static hkRangeRealAttribute const hkpSpringAction_damping_hkRangeReal(0.1f, 1000.0f, 0.1f, 1000.0f);
static hkUiAttribute const hkpSpringAction_damping_hkUi = { true, hkUiAttribute::SHOW, "", "", "", false, false, false };

static hkCustomAttributes::Attribute const dampingAttributes[] =
{
    { "hk.RangeReal", &hkpSpringAction_damping_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpSpringAction_damping_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const damping = { dampingAttributes, 2 };

static hkUiAttribute const hkpSpringAction_onCompression_hkUi = { true, hkUiAttribute::SHOW, "", "", "", false, false, false };

static hkCustomAttributes::Attribute const onCompressionAttributes[] =
{
    { "hk.Ui", &hkpSpringAction_onCompression_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const onCompression = { onCompressionAttributes, 1 };

static hkUiAttribute const hkpSpringAction_onExtension_hkUi = { true, hkUiAttribute::SHOW, "", "", "", true, false, false };

static hkCustomAttributes::Attribute const onExtensionAttributes[] =
{
    { "hk.Ui", &hkpSpringAction_onExtension_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const onExtension = { onExtensionAttributes, 1 };

static hkInternalClassMember const hkpSpringActionClass_Members[] =
{
    { "lastForce", 0, 0, 12, 0, 0, 0, offsetof(hkpSpringAction, m_lastForce), 0 },
    { "positionAinA", 0, 0, 12, 0, 0, 0, offsetof(hkpSpringAction, m_positionAinA), &positionAinA },
    { "positionBinB", 0, 0, 12, 0, 0, 0, offsetof(hkpSpringAction, m_positionBinB), &positionBinB },
    { "restLength", 0, 0, 11, 0, 0, 0, offsetof(hkpSpringAction, m_restLength), &restLength },
    { "strength", 0, 0, 11, 0, 0, 0, offsetof(hkpSpringAction, m_strength), &strength },
    { "damping", 0, 0, 11, 0, 0, 0, offsetof(hkpSpringAction, m_damping), &damping },
    { "onCompression", 0, 0, 1, 0, 0, 0, offsetof(hkpSpringAction, m_onCompression), &onCompression },
    { "onExtension", 0, 0, 1, 0, 0, 0, offsetof(hkpSpringAction, m_onExtension), &onExtension },
};

static hkpSpringActionDefaults const defaults =
{
    {
        -1, -1, -1,
        offsetof(hkpSpringActionDefaults, restLength),
        offsetof(hkpSpringActionDefaults, strength),
        offsetof(hkpSpringActionDefaults, damping),
        offsetof(hkpSpringActionDefaults, onCompression),
        offsetof(hkpSpringActionDefaults, onExtension)
    },
    1.0f, 1000.0f, 0.1f, true, true
};

hkClass const hkpSpringActionClass(
    "hkpSpringAction", &hkpBinaryActionClass, sizeof(hkpSpringAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSpringActionClass_Members), 8, &defaults, 0, 0, 0);

hkClass const & hkpSpringAction::staticClass()
{
    return hkpSpringActionClass;
}

void finishLoadedObjecthkpSpringAction(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSpringAction(flag);
}

void cleanupLoadedObjecthkpSpringAction(void * object)
{
    static_cast<hkpSpringAction *>(object)->~hkpSpringAction();
}

void const * getVtablehkpSpringAction()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpSpringAction)];
    } storage;
    new (storage.bytes) hkpSpringAction(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSpringActionTypeInfo("hkpSpringAction", finishLoadedObjecthkpSpringAction, cleanupLoadedObjecthkpSpringAction, getVtablehkpSpringAction());

hkRangeRealAttribute::hkRangeRealAttribute(float absmin, float absmax, float softmin, float softmax)
    : m_absmin(absmin), m_absmax(absmax), m_softmin(softmin), m_softmax(softmax)
{
#define HK_FILE "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Reflection/Attributes/hkAttributes.h"
#line 29
    HK_ASSERT2(0x2fd9e4a5, m_absmin <= m_absmax, "Make sure that absmin is less or equal than absmax.");
    HK_ASSERT2(0x2fd9e4a6, m_softmin <= m_softmax, "Make sure that softmin is less or equal than softmax.");
    HK_ASSERT2(0x2fd9e4a7, m_absmin <= m_softmin && m_softmax <= m_absmax, "Make sure that softmin and softmax are within [absmin,absmax] range.");
#undef HK_FILE
}

void * hkpAction::operator new(unsigned int, void * storage)
{
    return storage;
}

hkpSpringAction::hkpSpringAction(hkFinishLoadedObjectFlag flag)
    : hkpBinaryAction(flag)
{
}

void hkpAction::getPhantoms(hkArray<hkpPhantom *> &)
{
    // The retail base action leaves the phantom list unchanged.
}

hkpBinaryAction::hkpBinaryAction(hkFinishLoadedObjectFlag flag)
    : hkpAction(flag)
{
}

hkpAction::hkpAction(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_name(flag)
{
}

void hkpAction::operator delete(void * object)
{
    hkpAction * action = static_cast<hkpAction *>(object);
    hkMemoryRouter::getInstance().heap().blockFree(object, action->m_memSizeAndFlags);
}

hkpAction::~hkpAction()
{
}
