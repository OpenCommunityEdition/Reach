/* ---------- headers */

#include "havok\hkbase\hkClassEnumClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkClassEnum::Item::Members[] =
{
    { "value", 0, 0, 7, 0, 0, 0, offsetof(hkClassEnum::Item, m_value), 0 },
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassEnum::Item, m_name), 0 }
};

hkClass const hkClassEnumItemClass(
    "hkClassEnumItem", 0, sizeof(hkClassEnum::Item), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkClassEnum::Item::Members), 2,
    0, 0, 0, 0);

hkClass const & hkClassEnum::Item::staticClass()
{
    return hkClassEnumItemClass;
}

void cleanupLoadedObjecthkClassEnumItem(void * object)
{
    static_cast<hkClassEnum::Item *>(object)->~Item();
}

hkTypeInfo const hkClassEnumItemTypeInfo("hkClassEnumItem", 0, cleanupLoadedObjecthkClassEnumItem, 0);

static hkInternalClassEnumItem const FlagValuesItems[] =
{
    { hkClassEnum::FLAGS_NONE, "FLAGS_NONE" }
};

static hkInternalClassEnum const hkClassEnumEnums[] =
{
    { "FlagValues", FlagValuesItems, 1, 0, 0 }
};

hkClassEnum const * hkClassEnumFlagValuesEnum = reinterpret_cast<hkClassEnum const *>(&hkClassEnumEnums[0]);

hkInternalClassMember const hkClassEnum::Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClassEnum, m_name), 0 },
    { "items", &hkClassEnumItemClass, 0, 26, 25, 0, 0, offsetof(hkClassEnum, m_items), 0 },
    { "attributes", &hkCustomAttributesClass, 0, 20, 25, 0, 1024, offsetof(hkClassEnum, m_attributes), 0 },
    { "flags", 0, hkClassEnumFlagValuesEnum, 31, 8, 0, 0, offsetof(hkClassEnum, m_flags), 0 }
};

hkClass const hkClassEnumClass(
    "hkClassEnum", 0, sizeof(hkClassEnum), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkClassEnumEnums), 1, reinterpret_cast<hkClassMember const *>(hkClassEnum::Members), 4,
    0, 0, 0, 0);

hkClass const & hkClassEnum::staticClass()
{
    return hkClassEnumClass;
}

void cleanupLoadedObjecthkClassEnum(void * object)
{
    static_cast<hkClassEnum *>(object)->~hkClassEnum();
}

hkTypeInfo const hkClassEnumTypeInfo("hkClassEnum", 0, cleanupLoadedObjecthkClassEnum, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkClassEnum::Item::Members; // "?Members@Item@hkClassEnum@@2QBUhkInternalClassMember@@B"
// class hkClassEnum const *const hkClassEnumFlagValuesEnum; // "?hkClassEnumFlagValuesEnum@@3PBVhkClassEnum@@B"
// public: static struct hkInternalClassMember const *const const hkClassEnum::Members; // "?Members@hkClassEnum@@2QBUhkInternalClassMember@@B"
// class hkClass const hkClassEnumItemClass; // "?hkClassEnumItemClass@@3VhkClass@@B"
// class hkTypeInfo const hkClassEnumItemTypeInfo; // "?hkClassEnumItemTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkClassEnumClass; // "?hkClassEnumClass@@3VhkClass@@B"
// class hkTypeInfo const hkClassEnumTypeInfo; // "?hkClassEnumTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkClassEnum::Item::staticClass(void);
// public: static class hkClass const & hkClassEnum::staticClass(void);
// void cleanupLoadedObjecthkClassEnumItem(void *);
// void cleanupLoadedObjecthkClassEnum(void *);

//public: static class hkClass const & hkClassEnum::Item::staticClass(void)
//{
//    mangled_ppc("?staticClass@Item@hkClassEnum@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkClassEnum::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkClassEnum@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkClassEnumItem(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkClassEnumItem@@YAXPAX@Z");
//};

//void cleanupLoadedObjecthkClassEnum(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkClassEnum@@YAXPAX@Z");
//};

