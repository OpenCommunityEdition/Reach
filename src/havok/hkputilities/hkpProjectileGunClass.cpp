#include "havok/hkputilities/hkpProjectileGunClass.h"
#include <stddef.h>

static hkUiAttribute const hkpProjectileGun_maxProjectiles_hkUi = { true, hkUiAttribute::SHOW, "Max Projectiles in World", "", "", false, false, false };
static hkRangeInt32Attribute const hkpProjectileGun_maxProjectiles_hkRangeInt32(0, 1000, 0, 1000);
static hkRangeRealAttribute const hkpProjectileGun_reloadTime_hkRangeReal(0.0f, 100.0f, 0.0f, 100.0f);
static hkUiAttribute const hkpProjectileGun_reloadTime_hkUi = { true, hkUiAttribute::SHOW, "Reload delay", "", "", false, false, false };

static hkCustomAttributes::Attribute const maxProjectilesAttributes[] =
{
    { "hk.Ui", &hkpProjectileGun_maxProjectiles_hkUi, &hkUiAttributeClass },
    { "hk.RangeInt32", &hkpProjectileGun_maxProjectiles_hkRangeInt32, &hkRangeInt32AttributeClass },
};

static hkCustomAttributes const maxProjectiles = { maxProjectilesAttributes, 2 };

static hkCustomAttributes::Attribute const reloadTimeAttributes[] =
{
    { "hk.RangeReal", &hkpProjectileGun_reloadTime_hkRangeReal, &hkRangeRealAttributeClass },
    { "hk.Ui", &hkpProjectileGun_reloadTime_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const reloadTime = { reloadTimeAttributes, 2 };

static hkInternalClassMember const hkpProjectileGunClass_Members[] =
{
    { "maxProjectiles", 0, 0, 7, 0, 0, 0, offsetof(hkpProjectileGun, m_maxProjectiles), &maxProjectiles },
    { "reloadTime", 0, 0, 11, 0, 0, 0, offsetof(hkpProjectileGun, m_reloadTime), &reloadTime },
    { "reload", 0, 0, 11, 0, 0, 1024, offsetof(hkpProjectileGun, m_reload), 0 },
    { "projectiles", 0, 0, 22, 20, 0, 1024, offsetof(hkpProjectileGun, m_projectiles), 0 },
    { "world", 0, 0, 20, 0, 0, 1024, offsetof(hkpProjectileGun, m_world), 0 },
    { "destructionWorld", 0, 0, 20, 0, 0, 1024, offsetof(hkpProjectileGun, m_destructionWorld), 0 },
};

static hkpProjectileGunDefaults const defaults =
{
    { offsetof(hkpProjectileGunDefaults, maxProjectiles), offsetof(hkpProjectileGunDefaults, reloadTime), -1, -1, -1, -1 },
    5, 0.3f
};

hkClass const hkpProjectileGunClass(
    "hkpProjectileGun", &hkpFirstPersonGunClass, sizeof(hkpProjectileGun), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpProjectileGunClass_Members), 6, &defaults, 0, 0, 0);

hkClass const & hkpProjectileGun::staticClass()
{
    return hkpProjectileGunClass;
}

void finishLoadedObjecthkpProjectileGun(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpProjectileGun(flag);
}

void cleanupLoadedObjecthkpProjectileGun(void * object)
{
    static_cast<hkpProjectileGun *>(object)->~hkpProjectileGun();
}

void const * getVtablehkpProjectileGun()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpProjectileGun)];
    } storage;
    new (storage.bytes) hkpProjectileGun(flag);
    return storage.vtable;
}

hkTypeInfo const hkpProjectileGunTypeInfo("hkpProjectileGun", finishLoadedObjecthkpProjectileGun, cleanupLoadedObjecthkpProjectileGun, getVtablehkpProjectileGun());
