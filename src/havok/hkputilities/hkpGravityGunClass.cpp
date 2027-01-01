#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkputilities/hkpGravityGunClass.h"
#include <stddef.h>

static hkUiAttribute const hkpGravityGun_maxNumObjectsPicked_hkUi = { true, hkUiAttribute::SHOW, "Max. Objects Picked", "", "", false, false, false };
static hkRangeInt32Attribute const hkpGravityGun_maxNumObjectsPicked_hkRangeInt32(0, 1000, 0, 1000);

static hkCustomAttributes::Attribute const maxNumObjectsPickedAttributes[] =
{
    { "hk.Ui", &hkpGravityGun_maxNumObjectsPicked_hkUi, &hkUiAttributeClass },
    { "hk.RangeInt32", &hkpGravityGun_maxNumObjectsPicked_hkRangeInt32, &hkRangeInt32AttributeClass },
};

static hkCustomAttributes const maxNumObjectsPicked = { maxNumObjectsPickedAttributes, 2 };

static hkRangeRealAttribute const hkpGravityGun_maxMassOfObjectPicked_hkRangeReal(0.0f, 1000000.0f, 0.0f, 1000000.0f);
static hkUiAttribute const hkpGravityGun_maxMassOfObjectPicked_hkUi = { true, hkUiAttribute::SHOW, "Max. Object Mass", "", "", false, false, false };

static hkCustomAttributes::Attribute const maxMassOfObjectPickedAttributes[] =
{
    { "hk.RangeReal", &hkpGravityGun_maxMassOfObjectPicked_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpGravityGun_maxMassOfObjectPicked_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const maxMassOfObjectPicked = { maxMassOfObjectPickedAttributes, 2 };

static hkRangeRealAttribute const hkpGravityGun_maxDistOfObjectPicked_hkRangeReal(0.0f, 10000.0f, 0.0f, 10000.0f);
static hkUiAttribute const hkpGravityGun_maxDistOfObjectPicked_hkUi = { true, hkUiAttribute::SHOW, "Max. Distance", "", "", false, false, false };
static hkSemanticsAttribute const hkpGravityGun_maxDistOfObjectPicked_hkSemantics = { hkSemanticsAttribute::DISTANCE };

static hkCustomAttributes::Attribute const maxDistOfObjectPickedAttributes[] =
{
    { "hk.RangeReal", &hkpGravityGun_maxDistOfObjectPicked_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpGravityGun_maxDistOfObjectPicked_hkUi, &hkUiAttributeClass },
    { "hk.Semantics", &hkpGravityGun_maxDistOfObjectPicked_hkSemantics, &hkSemanticsAttributeClass },
};

static hkCustomAttributes const maxDistOfObjectPicked = { maxDistOfObjectPickedAttributes, 3 };

static hkRangeRealAttribute const hkpGravityGun_impulseAppliedWhenObjectNotPicked_hkRangeReal(0.0f, 1000.0f, 0.0f, 1000.0f);
static hkUiAttribute const hkpGravityGun_impulseAppliedWhenObjectNotPicked_hkUi = { true, hkUiAttribute::SHOW, "Impulse on Unpicked", "", "", false, false, false };

static hkCustomAttributes::Attribute const impulseAppliedWhenObjectNotPickedAttributes[] =
{
    { "hk.RangeReal", &hkpGravityGun_impulseAppliedWhenObjectNotPicked_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpGravityGun_impulseAppliedWhenObjectNotPicked_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const impulseAppliedWhenObjectNotPicked = { impulseAppliedWhenObjectNotPickedAttributes, 2 };

static hkRangeRealAttribute const hkpGravityGun_throwVelocity_hkRangeReal(0.0f, 1000.0f, 0.0f, 100.0f);
static hkUiAttribute const hkpGravityGun_throwVelocity_hkUi = { true, hkUiAttribute::SHOW, "Throw Velocity", "", "", false, false, false };

static hkCustomAttributes::Attribute const throwVelocityAttributes[] =
{
    { "hk.RangeReal", &hkpGravityGun_throwVelocity_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpGravityGun_throwVelocity_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const throwVelocity = { throwVelocityAttributes, 2 };

static hkRangeRealAttribute const hkpGravityGun_capturedObjectPosition_hkRangeReal(-10000.0f, 100000.0f, -10000.0f, 100000.0f);
static hkUiAttribute const hkpGravityGun_capturedObjectPosition_hkUi = { true, hkUiAttribute::SHOW, "Captured Object's Position", "", "", false, false, true };
static hkSemanticsAttribute const hkpGravityGun_capturedObjectPosition_hkSemantics = { hkSemanticsAttribute::POSITION };

static hkCustomAttributes::Attribute const capturedObjectPositionAttributes[] =
{
    { "hk.RangeReal", &hkpGravityGun_capturedObjectPosition_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpGravityGun_capturedObjectPosition_hkUi, &hkUiAttributeClass },
    { "hk.Semantics", &hkpGravityGun_capturedObjectPosition_hkSemantics, &hkSemanticsAttributeClass },
};

static hkCustomAttributes const capturedObjectPosition = { capturedObjectPositionAttributes, 3 };

static hkRangeRealAttribute const hkpGravityGun_capturedObjectsOffset_hkRangeReal(-10000.0f, 100000.0f, -10000.0f, 100000.0f);
static hkUiAttribute const hkpGravityGun_capturedObjectsOffset_hkUi = { true, hkUiAttribute::SHOW, "Captured Object's Offset", "", "", false, false, true };
static hkSemanticsAttribute const hkpGravityGun_capturedObjectsOffset_hkSemantics = { hkSemanticsAttribute::POSITION };

static hkCustomAttributes::Attribute const capturedObjectsOffsetAttributes[] =
{
    { "hk.RangeReal", &hkpGravityGun_capturedObjectsOffset_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpGravityGun_capturedObjectsOffset_hkUi, &hkUiAttributeClass },
    { "hk.Semantics", &hkpGravityGun_capturedObjectsOffset_hkSemantics, &hkSemanticsAttributeClass },
};

static hkCustomAttributes const capturedObjectsOffset = { capturedObjectsOffsetAttributes, 3 };

static hkInternalClassMember const hkpGravityGunClass_Members[] =
{
    { "grabbedBodies", 0, 0, 22, 20, 0, 1024, offsetof(hkpGravityGun, m_grabbedBodies), 0 },
    { "maxNumObjectsPicked", 0, 0, 7, 0, 0, 0, offsetof(hkpGravityGun, m_maxNumObjectsPicked), &maxNumObjectsPicked },
    { "maxMassOfObjectPicked", 0, 0, 11, 0, 0, 0, offsetof(hkpGravityGun, m_maxMassOfObjectPicked), &maxMassOfObjectPicked },
    { "maxDistOfObjectPicked", 0, 0, 11, 0, 0, 0, offsetof(hkpGravityGun, m_maxDistOfObjectPicked), &maxDistOfObjectPicked },
    { "impulseAppliedWhenObjectNotPicked", 0, 0, 11, 0, 0, 0, offsetof(hkpGravityGun, m_impulseAppliedWhenObjectNotPicked), &impulseAppliedWhenObjectNotPicked },
    { "throwVelocity", 0, 0, 11, 0, 0, 0, offsetof(hkpGravityGun, m_throwVelocity), &throwVelocity },
    { "capturedObjectPosition", 0, 0, 12, 0, 0, 0, offsetof(hkpGravityGun, m_capturedObjectPosition), &capturedObjectPosition },
    { "capturedObjectsOffset", 0, 0, 12, 0, 0, 0, offsetof(hkpGravityGun, m_capturedObjectsOffset), &capturedObjectsOffset },
};

static hkpGravityGunDefaults const defaults =
{
    {
        -1,
        offsetof(hkpGravityGunDefaults, maxNumObjectsPicked),
        offsetof(hkpGravityGunDefaults, maxMassOfObjectPicked),
        offsetof(hkpGravityGunDefaults, maxDistOfObjectPicked),
        offsetof(hkpGravityGunDefaults, impulseAppliedWhenObjectNotPicked),
        offsetof(hkpGravityGunDefaults, throwVelocity),
        offsetof(hkpGravityGunDefaults, capturedObjectPosition),
        offsetof(hkpGravityGunDefaults, capturedObjectsOffset)
    },
    10,
    200.0f,
    50.0f,
    100.0f,
    50.0f,
    { 2.5f, 0.6f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f }
};

hkClass const hkpGravityGunClass(
    "hkpGravityGun", &hkpFirstPersonGunClass, sizeof(hkpGravityGun), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpGravityGunClass_Members), 8, &defaults, 0, 0, 0);

hkClass const & hkpGravityGun::staticClass()
{
    return hkpGravityGunClass;
}

void finishLoadedObjecthkpGravityGun(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpGravityGun(flag);
}

void cleanupLoadedObjecthkpGravityGun(void * object)
{
    static_cast<hkpGravityGun *>(object)->~hkpGravityGun();
}

void const * getVtablehkpGravityGun()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpGravityGun)];
    } storage;
    new (storage.bytes) hkpGravityGun(flag);
    return storage.vtable;
}

hkTypeInfo const hkpGravityGunTypeInfo("hkpGravityGun", finishLoadedObjecthkpGravityGun, cleanupLoadedObjecthkpGravityGun, getVtablehkpGravityGun());
