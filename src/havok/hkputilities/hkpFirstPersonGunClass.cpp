#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkputilities/hkpFirstPersonGunClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const TypeItems[] =
{
    { hkpFirstPersonGun::WEAPON_TYPE_INVALID, "WEAPON_TYPE_INVALID" },
    { hkpFirstPersonGun::WEAPON_TYPE_BALLGUN, "WEAPON_TYPE_BALLGUN" },
    { hkpFirstPersonGun::WEAPON_TYPE_GRENADEGUN, "WEAPON_TYPE_GRENADEGUN" },
    { hkpFirstPersonGun::WEAPON_TYPE_GRAVITYGUN, "WEAPON_TYPE_GRAVITYGUN" },
    { hkpFirstPersonGun::WEAPON_TYPE_MOUNTEDBALLGUN, "WEAPON_TYPE_MOUNTEDBALLGUN" },
    { hkpFirstPersonGun::WEAPON_TYPE_TWEAKERGUN, "WEAPON_TYPE_TWEAKERGUN" },
    { hkpFirstPersonGun::WEAPON_TYPE_MISSILEGUN, "WEAPON_TYPE_MISSILEGUN" },
    { hkpFirstPersonGun::WEAPON_TYPE_RAYCASTGUN, "WEAPON_TYPE_RAYCASTGUN" },
    { hkpFirstPersonGun::WEAPON_TYPE_SPHEREGUN, "WEAPON_TYPE_SPHEREGUN" },
    { hkpFirstPersonGun::WEAPON_TYPE_STICKYGUN, "WEAPON_TYPE_STICKYGUN" },
    { hkpFirstPersonGun::WEAPON_TYPE_NUM_TYPES, "WEAPON_TYPE_NUM_TYPES" },
};

static hkInternalClassEnumItem const KeyboardKeyItems[] =
{
    { hkpFirstPersonGun::KEY_F1, "KEY_F1" },
    { hkpFirstPersonGun::KEY_F2, "KEY_F2" },
    { hkpFirstPersonGun::KEY_F3, "KEY_F3" },
    { hkpFirstPersonGun::KEY_F4, "KEY_F4" },
    { hkpFirstPersonGun::KEY_F5, "KEY_F5" },
    { hkpFirstPersonGun::KEY_F6, "KEY_F6" },
    { hkpFirstPersonGun::KEY_F7, "KEY_F7" },
    { hkpFirstPersonGun::KEY_F8, "KEY_F8" },
    { hkpFirstPersonGun::KEY_F9, "KEY_F9" },
    { hkpFirstPersonGun::KEY_F10, "KEY_F10" },
    { hkpFirstPersonGun::KEY_F11, "KEY_F11" },
    { hkpFirstPersonGun::KEY_F12, "KEY_F12" },
};

static hkInternalClassEnum const hkpFirstPersonGunEnums[] =
{
    { "Type", TypeItems, 11, 0, 0 },
    { "KeyboardKey", KeyboardKeyItems, 12, 0, 0 }
};

hkClassEnum const * hkpFirstPersonGunTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpFirstPersonGunEnums[0]);
hkClassEnum const * hkpFirstPersonGunKeyboardKeyEnum = reinterpret_cast<hkClassEnum const *>(&hkpFirstPersonGunEnums[1]);

static hkUiAttribute const hkpFirstPersonGun_name_hkUi = { false, hkUiAttribute::SHOW, "", "", "", false, false, false };

static hkCustomAttributes::Attribute const nameAttributes[] =
{
    { "hk.Ui", &hkpFirstPersonGun_name_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const name = { nameAttributes, 1 };

static hkUiAttribute const hkpFirstPersonGun_keyboardKey_hkUi = { true, hkUiAttribute::SHOW, "", "", "", false, false, false };

static hkCustomAttributes::Attribute const keyboardKeyAttributes[] =
{
    { "hk.Ui", &hkpFirstPersonGun_keyboardKey_hkUi, &hkUiAttributeClass },
};

static hkCustomAttributes const keyboardKey = { keyboardKeyAttributes, 1 };

static hkInternalClassMember const hkpFirstPersonGunClass_Members[] =
{
    { "type", 0, 0, 24, 4, 0, 1024, offsetof(hkpFirstPersonGun, m_type), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkpFirstPersonGun, m_name), &name },
    { "keyboardKey", 0, hkpFirstPersonGunKeyboardKeyEnum, 24, 4, 0, 0, offsetof(hkpFirstPersonGun, m_keyboardKey), &keyboardKey },
    { "listeners", 0, 0, 22, 20, 0, 1024, offsetof(hkpFirstPersonGun, m_listeners), 0 },
};

static hkpFirstPersonGunDefaults const defaults =
{
    {
        -1,
        offsetof(hkpFirstPersonGunDefaults, name),
        offsetof(hkpFirstPersonGunDefaults, keyboardKey),
        -1
    },
    "",
    hkpFirstPersonGun::KEY_F2
};

hkClass const hkpFirstPersonGunClass(
    "hkpFirstPersonGun", &hkReferencedObjectClass, sizeof(hkpFirstPersonGun), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpFirstPersonGunEnums), 2,
    reinterpret_cast<hkClassMember const *>(hkpFirstPersonGunClass_Members), 4, &defaults, 0, 0, 0);

hkClass const & hkpFirstPersonGun::staticClass()
{
    return hkpFirstPersonGunClass;
}

void finishLoadedObjecthkpFirstPersonGun(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpFirstPersonGun(flag);
}

void cleanupLoadedObjecthkpFirstPersonGun(void * object)
{
    static_cast<hkpFirstPersonGun *>(object)->~hkpFirstPersonGun();
}

void const * getVtablehkpFirstPersonGun()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpFirstPersonGun)];
    } storage;
    new (storage.bytes) hkpFirstPersonGun(flag);
    return storage.vtable;
}

hkTypeInfo const hkpFirstPersonGunTypeInfo("hkpFirstPersonGun", finishLoadedObjecthkpFirstPersonGun, cleanupLoadedObjecthkpFirstPersonGun, getVtablehkpFirstPersonGun());
