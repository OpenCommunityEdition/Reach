#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkputilities/hkpMountedBallGunClass.h"
#include <stddef.h>

static hkRangeRealAttribute const hkpMountedBallGun_position_hkRangeReal(-10000.0f, 100000.0f, -10000.0f, 100000.0f);
static hkUiAttribute const hkpMountedBallGun_position_hkUi = { true, hkUiAttribute::SHOW, "World Position", "", "", false, false, false };
static hkSemanticsAttribute const hkpMountedBallGun_position_hkSemantics = { hkSemanticsAttribute::POSITION };

static hkCustomAttributes::Attribute const positionAttributes[] =
{
    { "hk.RangeReal", &hkpMountedBallGun_position_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpMountedBallGun_position_hkUi, &hkUiAttributeClass },
    { "hk.Semantics", &hkpMountedBallGun_position_hkSemantics, &hkSemanticsAttributeClass },
};

static hkCustomAttributes const position = { positionAttributes, 3 };

static hkInternalClassMember const hkpMountedBallGunClass_Members[] =
{
    { "position", 0, 0, 12, 0, 0, 0, offsetof(hkpMountedBallGun, m_position), &position },
};

static hkpMountedBallGunDefaults const defaults =
{
    {
        offsetof(hkpMountedBallGunDefaults, position)
    },
    { 0.0f, 100.0f, 0.0f, 0.0f }
};

hkClass const hkpMountedBallGunClass(
    "hkpMountedBallGun", &hkpBallGunClass, sizeof(hkpMountedBallGun), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMountedBallGunClass_Members), 1, &defaults, 0, 0, 0);

hkClass const & hkpMountedBallGun::staticClass()
{
    return hkpMountedBallGunClass;
}

void finishLoadedObjecthkpMountedBallGun(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMountedBallGun(flag);
}

void cleanupLoadedObjecthkpMountedBallGun(void * object)
{
    static_cast<hkpMountedBallGun *>(object)->~hkpMountedBallGun();
}

void const * getVtablehkpMountedBallGun()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpMountedBallGun)];
    } storage;
    new (storage.bytes) hkpMountedBallGun(flag);
    return storage.vtable;
}

hkTypeInfo const hkpMountedBallGunTypeInfo("hkpMountedBallGun", finishLoadedObjecthkpMountedBallGun, cleanupLoadedObjecthkpMountedBallGun, getVtablehkpMountedBallGun());
