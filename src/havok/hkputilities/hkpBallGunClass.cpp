#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkputilities/hkpBallGunClass.h"
#include <stddef.h>

static hkRangeRealAttribute const hkpBallGun_bulletRadius_hkRangeReal(0.0f, 100.0f, 0.0f, 1.0f);
static hkUiAttribute const hkpBallGun_bulletRadius_hkUi = { true, hkUiAttribute::SHOW, "Radius", "Bullet", "", false, false, false };
static hkSemanticsAttribute const hkpBallGun_bulletRadius_hkSemantics = { hkSemanticsAttribute::DISTANCE };

static hkCustomAttributes::Attribute const bulletRadiusAttributes[] =
{
    { "hk.RangeReal", &hkpBallGun_bulletRadius_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpBallGun_bulletRadius_hkUi, &hkUiAttributeClass },
    { "hk.Semantics", &hkpBallGun_bulletRadius_hkSemantics, &hkSemanticsAttributeClass },
};

static hkCustomAttributes const bulletRadius = { bulletRadiusAttributes, 3 };

static hkRangeRealAttribute const hkpBallGun_bulletVelocity_hkRangeReal(0.0f, 10000.0f, 0.0f, 100.0f);
static hkUiAttribute const hkpBallGun_bulletVelocity_hkUi = { true, hkUiAttribute::SHOW, "Velocity", "", "", false, false, false };

static hkCustomAttributes::Attribute const bulletVelocityAttributes[] =
{
    { "hk.RangeReal", &hkpBallGun_bulletVelocity_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpBallGun_bulletVelocity_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const bulletVelocity = { bulletVelocityAttributes, 2 };

static hkRangeRealAttribute const hkpBallGun_bulletMass_hkRangeReal(0.0f, 1000000.0f, 0.0f, 100.0f);
static hkUiAttribute const hkpBallGun_bulletMass_hkUi = { true, hkUiAttribute::SHOW, "Mass", "", "", false, false, false };

static hkCustomAttributes::Attribute const bulletMassAttributes[] =
{
    { "hk.RangeReal", &hkpBallGun_bulletMass_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpBallGun_bulletMass_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const bulletMass = { bulletMassAttributes, 2 };

static hkRangeRealAttribute const hkpBallGun_damageMultiplier_hkRangeReal(0.0f, 10000.0f, 0.0f, 10.0f);
static hkUiAttribute const hkpBallGun_damageMultiplier_hkUi = { true, hkUiAttribute::SHOW, "", "", "", true, false, false };

static hkCustomAttributes::Attribute const damageMultiplierAttributes[] =
{
    { "hk.RangeReal", &hkpBallGun_damageMultiplier_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpBallGun_damageMultiplier_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const damageMultiplier = { damageMultiplierAttributes, 2 };

static hkUiAttribute const hkpBallGun_maxBulletsInWorld_hkUi = { true, hkUiAttribute::SHOW, "", "", "", false, false, false };
static hkRangeInt32Attribute const hkpBallGun_maxBulletsInWorld_hkRangeInt32(0, 100, 0, 100);

static hkCustomAttributes::Attribute const maxBulletsInWorldAttributes[] =
{
    { "hk.Ui", &hkpBallGun_maxBulletsInWorld_hkUi, &hkUiAttributeClass },
    { "hk.RangeInt32", &hkpBallGun_maxBulletsInWorld_hkRangeInt32, &hkRangeInt32AttributeClass },
};

static hkCustomAttributes const maxBulletsInWorld = { maxBulletsInWorldAttributes, 2 };

static hkRangeRealAttribute const hkpBallGun_bulletOffsetFromCenter_hkRangeReal(-10000.0f, 100000.0f, -10000.0f, 100000.0f);
static hkUiAttribute const hkpBallGun_bulletOffsetFromCenter_hkUi = { true, hkUiAttribute::SHOW, "Center Offset", "", "", false, false, false };
static hkSemanticsAttribute const hkpBallGun_bulletOffsetFromCenter_hkSemantics = { hkSemanticsAttribute::POSITION };

static hkCustomAttributes::Attribute const bulletOffsetFromCenterAttributes[] =
{
    { "hk.RangeReal", &hkpBallGun_bulletOffsetFromCenter_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpBallGun_bulletOffsetFromCenter_hkUi, &hkUiAttributeClass },
    { "hk.Semantics", &hkpBallGun_bulletOffsetFromCenter_hkSemantics, &hkSemanticsAttributeClass },
};

static hkCustomAttributes const bulletOffsetFromCenter = { bulletOffsetFromCenterAttributes, 3 };

static hkInternalClassMember const hkpBallGunClass_Members[] =
{
    { "bulletRadius", 0, 0, 11, 0, 0, 0, offsetof(hkpBallGun, m_bulletRadius), &bulletRadius },
    { "bulletVelocity", 0, 0, 11, 0, 0, 0, offsetof(hkpBallGun, m_bulletVelocity), &bulletVelocity },
    { "bulletMass", 0, 0, 11, 0, 0, 0, offsetof(hkpBallGun, m_bulletMass), &bulletMass },
    { "damageMultiplier", 0, 0, 11, 0, 0, 0, offsetof(hkpBallGun, m_damageMultiplier), &damageMultiplier },
    { "maxBulletsInWorld", 0, 0, 7, 0, 0, 0, offsetof(hkpBallGun, m_maxBulletsInWorld), &maxBulletsInWorld },
    { "bulletOffsetFromCenter", 0, 0, 12, 0, 0, 0, offsetof(hkpBallGun, m_bulletOffsetFromCenter), &bulletOffsetFromCenter },
    { "addedBodies", 0, 0, 20, 0, 0, 1024, offsetof(hkpBallGun, m_addedBodies), 0 },
};

static hkpBallGunDefaults const defaults =
{
    {
        offsetof(hkpBallGunDefaults, bulletRadius),
        offsetof(hkpBallGunDefaults, bulletVelocity),
        offsetof(hkpBallGunDefaults, bulletMass),
        offsetof(hkpBallGunDefaults, damageMultiplier),
        offsetof(hkpBallGunDefaults, maxBulletsInWorld),
        offsetof(hkpBallGunDefaults, bulletOffsetFromCenter),
        -1
    },
    0.2f,
    40.0f,
    50.0f,
    50.0f,
    100,
    { 0.0f, 0.0f, 0.0f, 0.0f }
};

hkClass const hkpBallGunClass(
    "hkpBallGun", &hkpFirstPersonGunClass, sizeof(hkpBallGun), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBallGunClass_Members), 7, &defaults, 0, 0, 0);

hkClass const & hkpBallGun::staticClass()
{
    return hkpBallGunClass;
}

void finishLoadedObjecthkpBallGun(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBallGun(flag);
}

void cleanupLoadedObjecthkpBallGun(void * object)
{
    static_cast<hkpBallGun *>(object)->~hkpBallGun();
}

void const * getVtablehkpBallGun()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpBallGun)];
    } storage;
    new (storage.bytes) hkpBallGun(flag);
    return storage.vtable;
}

hkTypeInfo const hkpBallGunTypeInfo("hkpBallGun", finishLoadedObjecthkpBallGun, cleanupLoadedObjecthkpBallGun, getVtablehkpBallGun());
